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
#include <iostream>

class Camera2D {

public:
  enum CameraMovement {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    CNEAR,
    CFAR
  };
public:
  glm::mat4 GetProjection();
  void SetPosition(const glm::vec2& position);
  void RescaleCamera(int width, int height);
  void ProcessKeyboard(CameraMovement direction, float delta_frame);
  void ProcessMouseScroll(float yoffset);
  void StartDrag(const glm::vec2& mouse_position);
  void StopDrag();
  void Drag(const glm::vec2& mouse_position);
  void ProcessDepth(CameraMovement direction, float amount);
public:
  bool is_dragging;
public:
  Camera2D(int width, int height, const glm::vec2& position = glm::vec2(0.0f, 0.0f));
  Camera2D() = default;
  ~Camera2D() = default;
private:
  glm::vec2 position_;
  int width_, height_;
  float zoom_, velocity_, speed_;
  glm::mat4 projection_;
  float near_, far_;
  glm::vec2 last_mouse_position_;
};
