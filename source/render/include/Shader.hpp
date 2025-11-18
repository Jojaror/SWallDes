// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <iostream> // std::cout, std::cin, std::endl
#include <fstream> // std::ifstream
#include <vector>
#include <string>
#include <filesystem> // path

#include <GL\glew.h>
#include <glm\glm.hpp>
#include <glm\gtc\type_ptr.hpp> // glm::value_ptr
//#include <glm\gtc\matrix_transform.hpp> // glm::translate, glm::rotate, glm::scale, glm::perspective

class Shader {

public:
  void CreateShaderProgram(
    const std::filesystem::path& vertex, const std::filesystem::path& fragment, 
    const std::filesystem::path& geometry = "");
  void SetFloat (const std::string& name, float value, bool use_shader = false);
  void SetInteger (const std::string& name, int value, bool use_shader = false);
  void SetVector2f (const std::string& name, float x, float y, bool use_shader = false);
  void SetVector2f (const std::string& name, const glm::vec2 &value, bool use_shader = false);
  void SetVector3f (const std::string& name, float x, float y, float z, bool use_shader = false);
  void SetVector3f (const std::string& name, const glm::vec3 &value, bool use_shader = false);
  void SetVector4f (const std::string& name, float x, float y, float z, float w, bool use_shader = false);
  void SetVector4f (const std::string& name, const glm::vec4 &value, bool use_shader = false);
  void SetMatrix4 (const std::string& name, const glm::mat4 &matrix, bool use_shader = false);
  void SetBoolean (const std::string& name, bool value, bool use_shader = false);
public:
  GLuint shader;
  Shader &Use();
  bool CheckOpenGLError();
public:
  Shader() = default;
  ~Shader() = default;
private:
  std::string ReadShaderFile(const std::filesystem::path& file_path);
  GLuint PrepareShader(int shader_type, const std::filesystem::path& shader_path);
  void PrintShaderLog(GLuint shader);
  void PrintProgramLog(int prog);
  int FinalizeShaderProgram(GLuint shader_program);
};
