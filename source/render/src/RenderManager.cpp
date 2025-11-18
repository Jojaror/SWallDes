// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "RenderManager.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

RenderManager::~RenderManager() {

  for (auto iter : shaders) glDeleteProgram(iter.second.shader);
  for (auto iter : textures) glDeleteTextures(1, &iter.second.texture);
}

Shader RenderManager::GetShader(const std::string& name) { return shaders[name]; }

Texture2D RenderManager::GetTexture(const std::string& name) { return textures[name]; }

Shader RenderManager::LoadShader(const std::filesystem::path& vertex_file,
  const std::filesystem::path& fragment_file, const std::string& name,
  const std::filesystem::path& geometry_file) {

  shaders[name] = LoadShaderFromFile(vertex_file, fragment_file, geometry_file);
  return shaders[name];
}

Texture2D RenderManager::LoadTexture(const std::filesystem::path& file,
  bool alpha, const std::string& name) {

  textures[name] = LoadTextureFromFile(file, alpha);
  return textures[name];
}

Shader RenderManager::LoadShaderFromFile(const std::filesystem::path& vertex_file,
  const std::filesystem::path& fragment_file, const std::filesystem::path& geometry_file) {

  Shader shader;
  shader.CreateShaderProgram(vertex_file, fragment_file, geometry_file);
  return shader;
}

Texture2D RenderManager::LoadTextureFromFile(const std::filesystem::path& file, bool alpha) {

  Texture2D texture;
  if (alpha) {
    texture.internal_format = GL_RGBA;
    texture.image_format = GL_RGBA;
  }
  int width, height, nr_channels;
  unsigned char* data = stbi_load(file.string().c_str(), &width, &height, &nr_channels, 0);
  texture.Generate(width, height, data);
  stbi_image_free(data);
  return texture;
}
