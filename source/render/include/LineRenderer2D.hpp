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
#include "Render2D.hpp"

class LineRenderer2D: public Render2D {

public:
  void ConfigureLine();
  void DrawLine(const glm::vec2& start, const glm::vec2& end, float depth,
    const glm::vec3& color, bool dotted = false, float dash_length = 10.0f, float gap_length = 5.0f);
  void ConfigureSquare();
  void DrawSquare(const glm::vec2& position, float depth, const glm::vec2& size, 
    float rotate, const glm::vec3& color);
  void ConfigureCircle();
  void DrawCircle(const glm::vec2& position, float depth, const glm::vec2& size,
    float rotate, const glm::vec3& color);
public:
  LineRenderer2D(Shader active_shader);
  LineRenderer2D() = default;
  ~LineRenderer2D() = default;
private:
  std::vector<std::vector<float>> GetSquare(float size, float pos_z);
  std::vector<std::vector<float>> GetCircle(float diameter, int total_vertices, float pos_z);
private: // Vertex Array Object
  GLuint square_VAO_; 
  GLuint circle_VAO_;
  GLuint line_VAO_;
};
