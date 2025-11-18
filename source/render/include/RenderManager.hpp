// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <iostream>
#include <sstream>
#include <fstream>
#include <map>
#include <string>
#include <filesystem> // path

#include <gl/glew.h>

#include "Texture.hpp"
#include "Shader.hpp"

class RenderManager {

public:
  Shader LoadShader(const std::filesystem::path& vertex_file, const std::filesystem::path& fragment_file,
    const std::string& name, const std::filesystem::path& geometry_file = "");
  Shader GetShader(const std::string& name);
  Texture2D LoadTexture(const std::filesystem::path& file, bool alpha, const std::string& name);
  Texture2D GetTexture(const std::string& name);
public:
  RenderManager() = default;
  ~RenderManager();
private:
  Shader LoadShaderFromFile(const std::filesystem::path& vertex_file, const std::filesystem::path& fragment_file,
    const std::filesystem::path& geometry_file = "");
  Texture2D LoadTextureFromFile(const std::filesystem::path& file, bool alpha);
private:
  std::map<std::string, Shader> shaders;
  std::map<std::string, Texture2D> textures;
};
