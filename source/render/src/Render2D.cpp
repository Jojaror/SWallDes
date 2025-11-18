// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "Render2D.hpp"

void Render2D::Draw(const glm::vec2& position, float depth, const glm::vec2& size,
  float rotate, const glm::vec3& color, GLuint& vertex_array_object, bool is_line) {

  shader.Use();
  glm::mat4 model = glm::mat4(1.0f);
  model = glm::translate(model, glm::vec3(position, 0.0f)); // first translate 
  model = glm::translate(model, glm::vec3(0.5f * size.x, 0.5f * size.y, 0.0f)); // move origin
  model = glm::rotate(model, glm::radians(rotate), glm::vec3(0.0f, 0.0f, 1.0f)); // then rotate
  model = glm::translate(model, glm::vec3(-0.5f * size.x, -0.5f * size.y, 0.0f)); // move origin back
  model = glm::scale(model, glm::vec3(size, 1.0f)); // last scale
  shader.SetMatrix4("model", model);
  shader.SetVector3f("input_color", color);
  shader.SetFloat("depth", depth);
  if (is_line) shader.SetBoolean("is_dotted", false);
  glBindVertexArray(vertex_array_object);
}

void Render2D::ConfigureVAO(const std::vector<float>& vertices, GLuint& vertex_array_object) {

  glGenVertexArrays(1, &vertex_array_object);
  glGenBuffers(1, &vertex_buffer_object);
  glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer_object);
  glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(),
    GL_STATIC_DRAW);
  num_dimensions = 4; // x, y, z, w : (x/w, y/w, z/w)
  glBindVertexArray(vertex_array_object);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, num_dimensions, GL_FLOAT, GL_FALSE,
    num_dimensions * sizeof(float), (void*)0);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindVertexArray(0);
}

std::vector<float> Render2D::GetVertices(const std::vector<std::vector<float>>& object) {

  std::vector<float> vertices;
  for (const auto& vertice : object) {
    vertices.insert(vertices.end(), vertice.begin(), vertice.end());
  }
  return vertices;
}

std::vector<std::vector<float>> Render2D::GetCircleVertices(float diameter,
  int total_vertices, float pos_z, float start_angle, float end_angle) {

  pos_x = 0.0f;
  pos_y = 0.0f;
  pos_w = 1.0f;
  radius = diameter / 2.0f;
  std::vector<std::vector<float>> circle_positions;
  circle_positions.reserve(total_vertices);
  for (int i : std::views::iota(0, total_vertices)) {
    angle = start_angle + (end_angle - start_angle) * float(i) / float(total_vertices - 1);
    std::vector<float> vertice = { 
      radius * cos(angle) + pos_x, radius * sin(angle) + pos_y, pos_z, pos_w };
    circle_positions.emplace_back(vertice);
  }
  return circle_positions;
}
