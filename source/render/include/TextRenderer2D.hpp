// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <iostream>
#include <map>
#include <filesystem> // path

#include <gl/glew.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

//#include "RenderManager.hpp"
//#include "Texture.hpp"
#include "Shader.hpp"

class TextRenderer2D {

public:
  struct Character {
    GLuint texture_ID; 
    glm::ivec2 size;
    glm::ivec2 bearing;
    GLuint advance;
  };
public:
  void Load(const std::filesystem::path& font, GLuint font_size);
  void DrawText(const std::string& text, glm::vec2 pos, float depth, float scale, const glm::vec3& color = glm::vec3(1.0f));
public:
  std::map<char, Character> characters;
public:
  TextRenderer2D(Shader shader);
  TextRenderer2D() = default;
  ~TextRenderer2D() = default;
private:
  GLuint vertex_array_object_, vertex_buffer_object_;
  Shader text_shader_;
};
