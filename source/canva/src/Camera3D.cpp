// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */


#include "Camera3D.hpp"
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>

Camera3D::Camera3D(int width, int height, glm::vec3 position, glm::vec3 up, float yaw, float pitch)
    : width_(width), height_(height),
      position_(position), world_up_(up), yaw_(yaw), pitch_(pitch),
      front_(glm::vec3(0.0f, 0.0f, -1.0f)),
      movement_speed_(SPEED), mouse_sensitivity_(SENSITIVITY), fov_(FOV),
      near_plane_(0.1f), far_plane_(5000.0f), target_(0.0f, 0.0f, 0.0f) {
    updateCameraVectors();
}

void Camera3D::SetPosition(const glm::vec3& position) {
    position_ = position;
}

void Camera3D::LookAt(const glm::vec3& target) {
    target_ = target;
    front_ = glm::normalize(target - position_);
    
    if (std::abs(front_.x) < 0.0001f && std::abs(front_.z) < 0.0001f) {
        pitch_ = front_.y > 0 ? 90.0f : -90.0f;
        yaw_ = yaw_; // Mantenemos el yaw anterior para evitar giros bruscos
    } else {
        pitch_ = glm::degrees(asin(front_.y));
        yaw_ = glm::degrees(atan2(front_.z, front_.x));
    }
    
    updateCameraVectors();
}

void Camera3D::SetProjectionMode(ProjectionType type) {
    projection_type_ = type;
}

glm::mat4 Camera3D::GetViewMatrix() {
    return glm::lookAt(position_, position_ + front_, up_);
}

glm::mat4 Camera3D::GetProjectionMatrix() {
    if (projection_type_ == ProjectionType::PERSPECTIVE) {
        return glm::perspective(glm::radians(fov_), (float)width_ / (float)height_, near_plane_, far_plane_);
    } else {
        float aspect_ratio = (float)width_ / (float)height_;
        float left = -ortho_scale_ * aspect_ratio;
        float right = ortho_scale_ * aspect_ratio;
        float bottom = -ortho_scale_;
        float top = ortho_scale_;
        return glm::ortho(left, right, bottom, top, near_plane_, far_plane_);
    }
}

void Camera3D::RescaleCamera(int width, int height) {
    width_ = width;
    height_ = height;
}

void Camera3D::ProcessKeyboard(CameraMovement direction, float delta_time) {
    float velocity = movement_speed_ * delta_time;
    switch (direction) {
        case FORWARD:
            if (projection_type_ == ProjectionType::PERSPECTIVE) position_ += front_ * velocity;
            else { ortho_scale_ -= velocity; if (ortho_scale_ < 1.0f) ortho_scale_ = 1.0f; }
            break;
        case BACKWARD:
            if (projection_type_ == ProjectionType::PERSPECTIVE) position_ -= front_ * velocity;
            else ortho_scale_ += velocity;
            break;
        case LEFT:  position_ -= right_ * velocity; break;
        case RIGHT: position_ += right_ * velocity; break;
        case UP:    position_ += world_up_ * velocity; break;
        case DOWN:  position_ -= world_up_ * velocity; break;
    }
}

void Camera3D::ProcessMouseMovement(float xoffset, float yoffset, GLboolean constrain_pitch) {
    xoffset *= mouse_sensitivity_;
    yoffset *= mouse_sensitivity_;

    yaw_ += xoffset;
    pitch_ += yoffset;

    if (constrain_pitch) {
        if (pitch_ > 89.0f) pitch_ = 89.0f;
        if (pitch_ < -89.0f) pitch_ = -89.0f;
    }
    updateCameraVectors();
}

void Camera3D::ProcessMousePan(float xoffset, float yoffset) {
    position_ -= right_ * xoffset * pan_sensitivity_;
    position_ += up_ * yoffset * pan_sensitivity_;
}

void Camera3D::ProcessMouseScroll(float yoffset) {
    if (projection_type_ == ProjectionType::PERSPECTIVE) {
        fov_ -= yoffset;
        if (fov_ < 1.0f) fov_ = 1.0f;
        if (fov_ > 60.0f) fov_ = 60.0f;
    } else {
        ortho_scale_ -= yoffset * 50.0f;
        if (ortho_scale_ < 1.0f) ortho_scale_ = 1.0f;
    }
}

void Camera3D::updateCameraVectors() {
    glm::vec3 front;
    front.x = cos(glm::radians(yaw_)) * cos(glm::radians(pitch_));
    front.y = sin(glm::radians(pitch_));
    front.z = sin(glm::radians(yaw_)) * cos(glm::radians(pitch_));
    front_ = glm::normalize(front);
    
    right_ = glm::normalize(glm::cross(front_, world_up_));
    up_ = glm::normalize(glm::cross(right_, front_));
}

