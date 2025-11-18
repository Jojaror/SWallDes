// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "SpriteRenderer2D.hpp"
#include "Camera2D.hpp"

SpriteRenderer2D::SpriteRenderer2D(Shader active_shader) {

  shader_ = active_shader;
  InitRenderData();
}

SpriteRenderer2D::~SpriteRenderer2D() {

  glDeleteVertexArrays(1, &vertex_array_object_);
}

void SpriteRenderer2D::DrawSprite(Texture2D texture, const glm::vec2& position, float depth_z,
  const glm::vec2& size, float rotate, const glm::vec3& color) {

  shader_.Use();
  glm::mat4 model = glm::mat4(1.0f);
  model = glm::translate(model, glm::vec3(position, 0.0f)); // first translate 
  model = glm::translate(model, glm::vec3(0.5f * size.x, 0.5f * size.y, 0.0f)); // move origin
  model = glm::rotate(model, glm::radians(rotate), glm::vec3(0.0f, 0.0f, 1.0f)); // then rotate
  model = glm::translate(model, glm::vec3(-0.5f * size.x, -0.5f * size.y, 0.0f)); // move origin back
  model = glm::scale(model, glm::vec3(size, 1.0f)); // last scale
  shader_.SetMatrix4("model", model);
  shader_.SetFloat("depth_z", depth_z);
  shader_.SetVector3f("sprite_color", color);
  glActiveTexture(GL_TEXTURE0);
  texture.Bind();
  glBindVertexArray(vertex_array_object_);
  glDrawArrays(GL_TRIANGLES, 0, 6);
  glBindVertexArray(0);
}

void SpriteRenderer2D::InitRenderData() {

  GLuint vertex_buffer_object;
  float vertices[] = { 
    //x,   y,     z,      w
    0.0f, 1.0f, 0.0f, 1.0f,
    1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 0.0f, 

    0.0f, 1.0f, 0.0f, 1.0f,
    1.0f, 1.0f, 0.0f, 1.0f,
    1.0f, 0.0f, 0.0f, 0.0f
  };
  int num_dimensions = 4; // x, y, z, w : (x/w, y/w, z/w)
  glGenVertexArrays(1, &vertex_array_object_);
  glGenBuffers(1, &vertex_buffer_object);
  glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer_object);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
  glBindVertexArray(vertex_array_object_);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, num_dimensions, GL_FLOAT, GL_FALSE, 
    num_dimensions * sizeof(float), (void*)0);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindVertexArray(0);
}
