// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <vector>

//#define GLFW_INCLUDE_GLCOREARB
#include <gl/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Texture.hpp"
#include "Shader.hpp"

class SpriteRenderer2D {

public:
  void DrawSprite(Texture2D texture, const glm::vec2& position, float depth_z,
    const glm::vec2& size = glm::vec2(10.0f, 10.0f), float rotate = 0.0f, 
    const glm::vec3& color = glm::vec3(1.0f));
public:
  SpriteRenderer2D(Shader active_shader);
  SpriteRenderer2D() = default;
  ~SpriteRenderer2D();
private:
  Shader shader_;
  GLuint vertex_array_object_;
  void InitRenderData();
};
