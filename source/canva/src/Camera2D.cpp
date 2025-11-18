// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "Camera2D.hpp"

Camera2D::Camera2D(int width, int height, const glm::vec2& position)
: position_(position), width_(width), height_(height), zoom_(1.0f), near_(0.0f),
  far_(1.0f), velocity_(0.0f), speed_(100.0f), is_dragging(false), 
  last_mouse_position_({0.0f, 0.0f}) {}

glm::mat4 Camera2D::GetProjection() { 
  
  float left    = position_.x / zoom_;
  float right   = (float(width_) + position_.x) / zoom_;
  float bottom     = (float(height_) + position_.y) / zoom_;
  float top  = position_.y / zoom_;
  float near    = near_;
  float far     = far_;
  projection_   = glm::ortho(left, right, bottom, top, near, far);
  return projection_;
}

void Camera2D::RescaleCamera(int width, int height) {

  width_ = width;
  height_ = height;
}

void Camera2D::SetPosition(const glm::vec2& position) { position_ = position; }

void Camera2D::ProcessKeyboard(CameraMovement direction, float delta_time) {

  velocity_ = speed_ * delta_time;
  switch (direction) {
    case FORWARD:
      position_.y +=  velocity_;
      break;
    case BACKWARD:
      position_.y -=  velocity_;
      break;
    case LEFT:
      position_.x +=  velocity_;
      break;
    case RIGHT:
      position_.x -=  velocity_;
      break;
    default:
      break;
  }
}

void Camera2D::ProcessDepth(CameraMovement direction, float amount) {

  switch (direction) {
    case CNEAR:
      near_ +=  amount;
      break;
    case CFAR:
      far_ +=  amount;
      break;
    default:
      break;
  }
}

void Camera2D::ProcessMouseScroll(float yoffset) {

  zoom_ -= (float)yoffset * 0.1f;
  if (zoom_ < 0.3f)
      zoom_ = 0.3f;
  if (zoom_ > 4.0f)
      zoom_ = 4.0f;
}

void Camera2D::StartDrag(const glm::vec2& mouse_position) {

  is_dragging = true;
  last_mouse_position_ = mouse_position;
}

void Camera2D::StopDrag() {

  is_dragging = false;
}

void Camera2D::Drag(const glm::vec2& mouse_position) {

  if (is_dragging) {
    glm::vec2 delta = (mouse_position - last_mouse_position_);
    position_ -= delta;
    last_mouse_position_ = mouse_position;
  }
}
