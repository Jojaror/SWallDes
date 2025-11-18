// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "Shader.hpp"

Shader& Shader::Use() {

  glUseProgram(shader);
  return *this;
}

std::string Shader::ReadShaderFile(const std::filesystem::path& file_path) {

  std::string content;
  std::ifstream file_stream(file_path, std::ios::in);
  std::string line = "";
  while (!file_stream.eof()) {
    getline(file_stream, line);
    content.append(line + "\n");
  }
  file_stream.close();
  return content;
}

bool Shader::CheckOpenGLError() {
  bool found_error = false;
  int gl_err = glGetError();
  while (gl_err != GL_NO_ERROR) {
    std::cout << "glError: " << gl_err << "\n";
    found_error = true;
    gl_err = glGetError();
  }
  return found_error;
}

void Shader::PrintShaderLog(GLuint shader) {

  int len = 0;
  int ch_writtn = 0;
  char *log;
  glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &len);
  if (len > 0) {
    log = (char *)malloc(len);
    glGetShaderInfoLog(shader, len, &ch_writtn, log);
    std::cout << "Shader Info Log: " << log << "\n";
    free(log);
  }
}

GLuint Shader::PrepareShader(int shader_type, const std::filesystem::path& shader_path) {

  GLint shader_compiled;
  std::string shader_str = ReadShaderFile(shader_path);
  const char *shader_src = shader_str.c_str();
  GLuint shader_ref = glCreateShader(shader_type);
  glShaderSource(shader_ref, 1, &shader_src, NULL);
  glCompileShader(shader_ref);
  CheckOpenGLError();
  glGetShaderiv(shader_ref, GL_COMPILE_STATUS, &shader_compiled);
  if (shader_compiled != 1) {
    if (shader_type == 35633) std::cout << "Vertex ";
    if (shader_type == 35632) std::cout << "Fragment ";
    if (shader_type == 36313) std::cout << "Geometry ";
    if (shader_type == 36488) std::cout << "Tess Control ";
    if (shader_type == 36487) std::cout << "Tess Eval ";
    std::cout << "shader compilation error." << "\n";
    PrintShaderLog(shader_ref);
  }
  return shader_ref;
}

void Shader::PrintProgramLog(int prog) {

  int len = 0;
  int ch_writtn = 0;
  char *log;
  glGetProgramiv(prog, GL_INFO_LOG_LENGTH, &len);
  if (len > 0) {
    log = (char *)malloc(len);
    glGetProgramInfoLog(prog, len, &ch_writtn, log);
    std::cout << "Program Info Log: " << log << "\n";
    free(log);
  }
}

int Shader::FinalizeShaderProgram(GLuint shader_program) {

  GLint linked;
  glLinkProgram(shader_program);
  CheckOpenGLError();
  glGetProgramiv(shader_program, GL_LINK_STATUS, &linked);
  if (linked != 1) {
    std::cout << "linking failed" << "\n";
    PrintProgramLog(shader_program);
  }
  return shader_program;
}

void Shader::CreateShaderProgram(
  const std::filesystem::path& vertex, const std::filesystem::path& fragment,
  const std::filesystem::path& geometry) {

  GLuint vertex_shader, fragment_shader, geometry_shader;
  vertex_shader = PrepareShader(GL_VERTEX_SHADER, vertex);
  fragment_shader = PrepareShader(GL_FRAGMENT_SHADER, fragment);
  if (geometry != "") geometry_shader = PrepareShader(GL_GEOMETRY_SHADER, geometry);
  GLuint shader_program = glCreateProgram();
  glAttachShader(shader_program, vertex_shader);
  glAttachShader(shader_program, fragment_shader);
  if (geometry != "") glAttachShader(shader_program, geometry_shader);
  FinalizeShaderProgram(shader_program);
  glDeleteShader(vertex_shader);
  glDeleteShader(fragment_shader);
  if (geometry != "") glDeleteShader(geometry_shader);
  shader = shader_program;
}

void Shader::SetFloat(const std::string& name, float value, bool use_shader) {

  if (use_shader) Use();
  glUniform1f(glGetUniformLocation(shader, name.c_str()), value);
}

void Shader::SetInteger(const std::string& name, int value, bool use_shader) {

  if (use_shader) Use();
  glUniform1i(glGetUniformLocation(shader, name.c_str()), value);
}

void Shader::SetVector2f(const std::string& name, float x, float y, bool use_shader) {

  if (use_shader) Use();
  glUniform2f(glGetUniformLocation(shader, name.c_str()), x, y);
}

void Shader::SetVector2f(const std::string& name, const glm::vec2 &value, bool use_shader) {

  if (use_shader) Use();
  glUniform2f(glGetUniformLocation(shader, name.c_str()), value.x, value.y);
}

void Shader::SetVector3f(const std::string& name, float x, float y,
  float z, bool use_shader) {

  if (use_shader) Use();
  glUniform3f(glGetUniformLocation(shader, name.c_str()), x, y, z);
}

void Shader::SetVector3f(const std::string& name, const glm::vec3 &value, bool use_shader) {

  if (use_shader) Use();
  glUniform3f(glGetUniformLocation(shader, name.c_str()), value.x, value.y, value.z);
}

void Shader::SetVector4f(const std::string& name, float x, float y, float z, float w, 
  bool use_shader) {

  if (use_shader) Use();
  glUniform4f(glGetUniformLocation(shader, name.c_str()), x, y, z, w);
}

void Shader::SetVector4f(const std::string& name, const glm::vec4 &value, bool use_shader) {

  if (use_shader) Use();
  glUniform4f(glGetUniformLocation(shader, name.c_str()), value.x, value.y, value.z,
    value.w);
}

void Shader::SetMatrix4(const std::string& name, const glm::mat4 &matrix, bool use_shader) {

  if (use_shader) Use();
  glUniformMatrix4fv(glGetUniformLocation(shader, name.c_str()), 1, GL_FALSE,
    glm::value_ptr(matrix));
}

void Shader::SetBoolean(const std::string& name, bool value, bool use_shader) {

  if (use_shader) Use();
  glUniform1i(glGetUniformLocation(shader, name.c_str()), (int)value);
}
