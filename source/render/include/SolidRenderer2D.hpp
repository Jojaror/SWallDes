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

class SolidRenderer2D: public Render2D {

public:
  void ConfigureSquare();
  void DrawSquare(const glm::vec2& position, float depth, const glm::vec2& size, 
    float rotate, const glm::vec3& color);
  void ConfigureCircle();
  void DrawCircle(const glm::vec2& position, float depth, const glm::vec2& size, 
    float rotate, const glm::vec3& color);
  void ConfigureQuarterCircle();
  void DrawQuarterCircle(const glm::vec2& position, float depth, const glm::vec2& size,
    float rotate, const glm::vec3& color);
  void ConfigureTriangle();
  void DrawTriangle(const glm::vec2& position, float depth, const glm::vec2& size, float rotate,
  const glm::vec3& color);
public:
  SolidRenderer2D(Shader active_shader);
  SolidRenderer2D() = default;
  ~SolidRenderer2D() = default;
private:
  std::vector<std::vector<float>> GetSquare(float size, float pos_z);
  std::vector<std::vector<float>> GetCircle(float size, int total_vertices, float pos_z);
  std::vector<std::vector<float>> GetQuarterCircle(float diameter, int total_vertices, float pos_z);
private:
  GLuint square_VAO_; // Vertex Array Object
  GLuint circle_VAO_;
  GLuint quarter_circle_VAO_;
  GLuint triangle_VAO_;
};
