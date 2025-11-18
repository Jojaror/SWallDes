// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */


#pragma once
#include <GL/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <vector>

// Valores por defecto
const float YAW         = -90.0f;
const float PITCH       = 0.0f;
const float SPEED       = 500.0f;
const float SENSITIVITY = 0.1f;
const float FOV         = 45.0f;
const float ORTHO_SCALE = 800.0f;

class Camera3D {
public:
    enum CameraMovement {
        FORWARD, BACKWARD, LEFT, RIGHT, UP, DOWN
    };

    enum class ProjectionType {
        PERSPECTIVE,
        ORTHOGRAPHIC
    };

public:
    glm::vec3 position_;
    glm::vec3 front_;
    glm::vec3 up_;
    glm::vec3 right_;
    glm::vec3 world_up_;
    float yaw_;
    float pitch_;
    float movement_speed_;
    float mouse_sensitivity_;
    float pan_sensitivity_ = 0.5f;
    float fov_;
    float near_plane_;
    float far_plane_;
    glm::vec3 target_ = glm::vec3(0.0f);
   

private:
    ProjectionType projection_type_ = ProjectionType::PERSPECTIVE;
    float ortho_scale_ = ORTHO_SCALE;
    int width_, height_;
    
public:
    Camera3D(int width = 0, int height = 0, glm::vec3 position = glm::vec3(0.0f), glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f), float yaw = YAW, float pitch = PITCH);

    glm::mat4 GetViewMatrix();
    glm::mat4 GetProjectionMatrix();

    void ProcessMousePan(float xoffset, float yoffset); 
    void ProcessKeyboard(CameraMovement direction, float delta_time);
    void ProcessMouseMovement(float xoffset, float yoffset, GLboolean constrain_pitch = true);
    void ProcessMouseScroll(float yoffset);
    void SetPosition(const glm::vec3& position);
    void LookAt(const glm::vec3& target);
    void SetProjectionMode(ProjectionType type);
    void RescaleCamera(int width, int height);

private:
    void updateCameraVectors();
};

