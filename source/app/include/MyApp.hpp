// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <dwmapi.h> // WINDOWS ATTRIBUTE
#include <iostream> // cout
#include <fstream> // ofstream
#include <string>

#include <GL\glew.h> // glewInit
#include <GLFW/glfw3.h> // WINDOW MANAGEMENT
#define GLFW_EXPOSE_NATIVE_WIN32 // glfw3native
#include <GLFW/glfw3native.h> // glfwGetWin32Window, WinMain
#include <stb_image.h> // stbi_load, stbi_image_free

#include "MyGui.hpp"
#include "Colors.hpp"
#include "Log.hpp"
#include "ApplicationContext.hpp"

class MyApp {

public:
  void Run(ApplicationContext& app_context);
public:
  MyApp();
  ~MyApp();
private:
  void CreateContext();
  void Display(ApplicationContext& app_context);
  void Load();
  void SetTitlebarColor(const std::array<int, 3>& color);
  void SetWindowIcon();
private:
  std::string title_;
  GLuint width_, height_;
  float aspect_;
  GLFWwindow* window_;
  float current_frame_, last_frame_, delta_frame_;
  MyGui my_gui_;
private:
  static inline Log& log_s_ = Log::GetLog();
};
