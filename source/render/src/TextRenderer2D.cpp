// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "TextRenderer2D.hpp"

#include <ft2build.h>
#include FT_FREETYPE_H

TextRenderer2D::TextRenderer2D(Shader shader)
  : text_shader_(shader) {

  glGenVertexArrays(1, &vertex_array_object_);
  glGenBuffers(1, &vertex_buffer_object_);
  glBindVertexArray(vertex_array_object_);
  glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer_object_);
  glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
  glEnableVertexAttribArray(0);
  glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindVertexArray(0);
}

void TextRenderer2D::Load(const std::filesystem::path& font, GLuint font_size) {

  characters.clear();
  FT_Library ft;    
  if (FT_Init_FreeType(&ft))
    std::cout << "ERROR::FREETYPE: Could not init FreeType Library" << std::endl;
  FT_Face face;
  if (FT_New_Face(ft, font.string().c_str(), 0, &face))
    std::cout << "ERROR::FREETYPE: Failed to load font" << std::endl;
  FT_Set_Pixel_Sizes(face, 0, font_size);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 1); 
  for (GLubyte c = 0; c < 128; c++) { // then for the first 128 ASCII characters, 
    if (FT_Load_Char(face, c, FT_LOAD_RENDER)) { // pre-load/compile their characters 
      std::cout << "ERROR::FREETYTPE: Failed to load Glyph" << std::endl; // and store them
      continue;
    }
    GLuint texture;
    glGenTextures(1, &texture);
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RED, face->glyph->bitmap.width,
      face->glyph->bitmap.rows, 0, GL_RED, GL_UNSIGNED_BYTE, face->glyph->bitmap.buffer);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    Character character = { // now store character for later use
      texture,
      glm::ivec2(face->glyph->bitmap.width, face->glyph->bitmap.rows),
      glm::ivec2(face->glyph->bitmap_left, face->glyph->bitmap_top),
      static_cast<GLuint>(face->glyph->advance.x)
    };
    characters.insert(std::pair<char, Character>(c, character));
  }
  glBindTexture(GL_TEXTURE_2D, 0);
  FT_Done_Face(face);
  FT_Done_FreeType(ft);
}

void TextRenderer2D::DrawText(const std::string& text, glm::vec2 pos, float depth,
  float scale, const glm::vec3& color) {

  text_shader_.Use();
  text_shader_.SetVector3f("textColor", color);
  text_shader_.SetFloat("depth", depth);
  glActiveTexture(GL_TEXTURE0);
  glBindVertexArray(vertex_array_object_);
  std::string::const_iterator c;
  for (c = text.begin(); c != text.end(); c++) {
    Character ch = characters[*c];
    float xpos = pos.x + ch.bearing.x * scale;
    float ypos = pos.y + (characters['H'].bearing.y - ch.bearing.y) * scale;
    float w = ch.size.x * scale;
    float h = ch.size.y * scale;
    float vertices[6][4] = { // update VBO for each character
      { xpos,     ypos + h,   0.0f, 1.0f },
      { xpos + w, ypos,       1.0f, 0.0f },
      { xpos,     ypos,       0.0f, 0.0f },
      { xpos,     ypos + h,   0.0f, 1.0f },
      { xpos + w, ypos + h,   1.0f, 1.0f },
      { xpos + w, ypos,       1.0f, 0.0f }
    };
    glBindTexture(GL_TEXTURE_2D, ch.texture_ID);
    glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer_object_);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    pos.x += (ch.advance >> 6) * scale; // bitshift by 6 to get value in pixels (1/64th times 2^6 = 64)
  }
  glBindVertexArray(0);
  glBindTexture(GL_TEXTURE_2D, 0);
}
