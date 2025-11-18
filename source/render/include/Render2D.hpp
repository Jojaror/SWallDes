// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <vector>
#include <ranges>

#include <gl/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "Shader.hpp"

struct Render2D {

public:
  void Draw(const glm::vec2& position, float depth, const glm::vec2& size, float rotate,
    const glm::vec3& color, GLuint& VAO, bool is_line = false);
  void ConfigureVAO(const std::vector<float>& vertices, GLuint& vertex_array_object);
  std::vector<float> GetVertices(const std::vector<std::vector<float>>& object);
  std::vector<std::vector<float>> GetCircleVertices(float diameter, int total_vertices, float pos_z, float start_angle, float end_angle);
public:
  Shader shader;
  GLuint vertex_buffer_object;
  int num_dimensions;
  float pos_x, pos_y, pos_w, radius, angle;
};
