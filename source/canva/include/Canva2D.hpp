// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <gl/glew.h>
#include <GLFW/glfw3.h>
#include "Camera2D.hpp"

struct Canva2D {

  void CreateContext(int width, int height);
  void Clean();
  GLuint GetTexture();
  void RescaleFramebuffer(int width, int height);
  void CreateFramebuffer();
  void BindFramebuffer();
  void UnbindFramebuffer();
  void UpdateFPS(float delta_time);
  GLuint width_, height_;
  GLuint FBO_, RBO_, texture_;
  float aspect_, frame_per_second_, delta_timer_, action_delay_;
  int rat_width_;
  Camera2D camera_;
  bool inside_canva_;
};
