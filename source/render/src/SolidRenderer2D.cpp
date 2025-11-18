// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "SolidRenderer2D.hpp"
#include "Camera2D.hpp"

SolidRenderer2D::SolidRenderer2D(Shader active_shader) {

  shader = active_shader;
}

// SQUARE
void SolidRenderer2D::DrawSquare(const glm::vec2& position, float depth,
  const glm::vec2& size, float rotate, const glm::vec3& color) {

  Draw(position, depth, size, rotate, color, square_VAO_);
  glDrawArrays(GL_TRIANGLES, 0, 6); // 6 vert
  glBindVertexArray(0);
}

void SolidRenderer2D::ConfigureSquare() {

  std::vector<std::vector<float>> square = GetSquare(1.0f, 0.0f);
  std::vector<float> vertices = GetVertices(square);
  ConfigureVAO(vertices, square_VAO_);
}

std::vector<std::vector<float>> SolidRenderer2D::GetSquare(float size, float pos_z) {

  float pos_x = 0.0f;
  float pos_y = 0.0f;
  float pos_w = 1.0f;
  std::vector<std::vector<float>> square_positions = {
    {pos_x, size, pos_z, pos_w},
    {size, pos_y, pos_z, pos_w},
    {pos_x, pos_y, pos_z, pos_w},
    {pos_x, size, pos_z, pos_w},
    {size, size, pos_z, pos_w},
    {size, pos_y, pos_z, pos_w}
  };
  return square_positions;
}

// CIRCLE
void SolidRenderer2D::DrawCircle(const glm::vec2& position, float depth,
  const glm::vec2& size, float rotate, const glm::vec3& color) {

  Draw(position, depth, size, rotate, color, circle_VAO_);
  glDrawArrays(GL_TRIANGLE_FAN, 0, 32); // 32 vert
  glBindVertexArray(0);
}

void SolidRenderer2D::ConfigureCircle() {

  std::vector<std::vector<float>> circle = GetCircle(1.0f, 32, 0.0f); // 32 vert
  std::vector<float> vertices = GetVertices(circle);
  ConfigureVAO(vertices, circle_VAO_);
}

std::vector<std::vector<float>> SolidRenderer2D::GetCircle(float diameter,
  int total_vertices, float pos_z) {
  
  const float PI_VALUE = 3.141592653589793f;
  float start_angle = 0.0f;
  float end_angle = 2.0f * PI_VALUE; // 360 grados (2π)
  return GetCircleVertices(diameter, total_vertices, pos_z, start_angle, end_angle);
}

// QUARTER CIRCLE
void SolidRenderer2D::DrawQuarterCircle(const glm::vec2& position, float depth,
  const glm::vec2& size, float rotate, const glm::vec3& color) {

  Draw(position, depth, size, rotate, color, quarter_circle_VAO_);
  glDrawArrays(GL_TRIANGLE_FAN, 0, 8);
  glBindVertexArray(0);
}

void SolidRenderer2D::ConfigureQuarterCircle() {

  std::vector<std::vector<float>> quarter_circle = GetQuarterCircle(1.0f, 8, 0.0f); // 8 vert
  std::vector<float> vertices = GetVertices(quarter_circle);
  ConfigureVAO(vertices, quarter_circle_VAO_);
}

std::vector<std::vector<float>> SolidRenderer2D::GetQuarterCircle(float diameter,
  int total_vertices, float pos_z) {

  const float PI_VALUE = 3.141592653589793f;
  float start_angle = 0.0f;
  float end_angle = PI_VALUE / 2.0f; // 90 grados (π/2)
  return GetCircleVertices(diameter, total_vertices, pos_z, start_angle, end_angle);
}

// TRIANGLE
void SolidRenderer2D::DrawTriangle(const glm::vec2& position, float depth,
  const glm::vec2& size, float rotate, const glm::vec3& color) {

  Draw(position, depth, size, rotate, color, triangle_VAO_);
  glDrawArrays(GL_TRIANGLES, 0, 3);
  glBindVertexArray(0);
}

void SolidRenderer2D::ConfigureTriangle() {

  std::vector<float> vertices = {
    -0.5f, -0.5f, 0.0f,
    0.5f, -0.5f, 0.0f,
    0.0f,  0.5f, 0.0f
  };
  ConfigureVAO(vertices, triangle_VAO_);
}

