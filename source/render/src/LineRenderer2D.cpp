// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "LineRenderer2D.hpp"

LineRenderer2D::LineRenderer2D(Shader active_shader) {

  shader = active_shader;
}

// SQUARE
void LineRenderer2D::DrawSquare(const glm::vec2& position, float depth,
  const glm::vec2& size, float rotate, const glm::vec3& color) {

  Draw(position, depth, size, rotate, color, square_VAO_, true);
  glDrawArrays(GL_LINE_LOOP, 0, 4); // 4 vertices for the outline
  glBindVertexArray(0);
}

void LineRenderer2D::ConfigureSquare() {

  std::vector<std::vector<float>> square = GetSquare(1.0f, 0.0f);
  std::vector<float> vertices = GetVertices(square); // needs a Vector
  ConfigureVAO(vertices, square_VAO_);
}

std::vector<std::vector<float>> LineRenderer2D::GetSquare(float size, float pos_z) {

  float pos_x = 0.0f;
  float pos_y = 0.0f;
  float pos_w = 1.0f;
  std::vector<std::vector<float>> square_outline = {
    {pos_x, pos_y, pos_z, pos_w},       // Bottom-left
    {size, pos_y, pos_z, pos_w},        // Bottom-right
    {size, size, pos_z, pos_w},         // Top-right
    {pos_x, size, pos_z, pos_w}         // Top-left
  };
  return square_outline;
}

// CIRCLE
void LineRenderer2D::DrawCircle(const glm::vec2& position, float depth,
  const glm::vec2& size, float rotate, const glm::vec3& color) {

  Draw(position, depth, size, rotate, color, circle_VAO_, true);
  glDrawArrays(GL_LINE_LOOP, 0, 32); // 32 vertices for the outline
  glBindVertexArray(0);
}

void LineRenderer2D::ConfigureCircle() {
    
  std::vector<std::vector<float>> circle = GetCircle(1.0f, 32, 0.0f);
  std::vector<float> vertices = GetVertices(circle);
  ConfigureVAO(vertices, circle_VAO_);
}

std::vector<std::vector<float>> LineRenderer2D::GetCircle(float diameter,
  int total_vertices, float pos_z) {

  const float PI_VALUE = 3.141592653589793f;
  float start_angle = 0.0f;
  float end_angle = 2.0f * PI_VALUE; // 360 grados (2π)
  return GetCircleVertices(diameter, total_vertices, pos_z, start_angle, end_angle);
}

// LINE
void LineRenderer2D::DrawLine(const glm::vec2& start, const glm::vec2& end,
  float depth, const glm::vec3& color, bool dotted, float dash_length, float gap_length) {
    
  float angle = atan2(end.y - start.y, end.x - start.x);
  float distance = glm::distance(start, end);
  shader.Use();
  glm::mat4 model = glm::mat4(1.0f);
  model = glm::translate(model, glm::vec3(start, 0.0f));
  model = glm::rotate(model, angle, glm::vec3(0.0f, 0.0f, 1.0f));
  model = glm::scale(model, glm::vec3(distance, 1.0f, 1.0f)); 
  shader.SetMatrix4("model", model);
  shader.SetVector3f("input_color", color);
  shader.SetFloat("depth", depth);
  shader.SetBoolean("is_dotted", dotted);
  if (dotted) {
    shader.SetFloat("dash_length", dash_length);
    shader.SetFloat("gap_length", gap_length);
    shader.SetVector2f("start_pos", start);
    shader.SetVector2f("end_pos", end);
  }
  glBindVertexArray(line_VAO_);
  glDrawArrays(GL_LINES, 0, 2); // 2 vertices for a line
  glBindVertexArray(0);
}

void LineRenderer2D::ConfigureLine() {

  glm::vec2 start = glm::vec2(0.0f, 0.0f);
  glm::vec2 end = glm::vec2(1.0f, 0.0f);
  std::vector<float> vertices = {
    start.x, start.y, 0.0f, 1.0f,
    end.x, end.y, 0.0f, 1.0f
  };
  ConfigureVAO(vertices, line_VAO_);
}
