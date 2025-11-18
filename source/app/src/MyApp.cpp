// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "MyApp.hpp"

MyApp::MyApp()
: width_(1280), height_(720), title_("SWALLDARE - Shear Wall Design & Report"), window_(nullptr), 
  aspect_((float)width_ / (float)height_), current_frame_(0.0f),
  last_frame_(0.0f), delta_frame_(0.0f) {

  CreateContext();
  log_s_.LogInfo("Started");
}

MyApp::~MyApp() {

  log_s_.LogInfo("Shutdown");
  glfwDestroyWindow(window_);
  glfwTerminate();
}

void MyApp::CreateContext() {

  if (!glfwInit()) { exit(EXIT_FAILURE); }
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
  glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
  glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);
  glfwWindowHint(GLFW_MAXIMIZED, GLFW_TRUE);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  window_ = glfwCreateWindow(width_, height_, title_.c_str(), nullptr, nullptr);
  if (!window_) { glfwTerminate(); exit(EXIT_FAILURE); }
  glfwMakeContextCurrent(window_);
  if (glewInit() != GLEW_OK) { glfwTerminate(); exit(EXIT_FAILURE); }
  glfwSwapInterval(GLFW_TRUE); // V-sync
  Load();
  glfwShowWindow(window_);
}

void MyApp::Load() {

  glfwSetScrollCallback(window_, my_gui_.ScrollCallback);
  glfwSetMouseButtonCallback(window_, my_gui_.MouseButtonCallback);
  glfwSetCursorPosCallback(window_, my_gui_.MouseMoveCallback);
  SetTitlebarColor(Colors::RGB::modern_black);
  SetWindowIcon();
  my_gui_.CreateContext(window_);
  my_gui_.LoadSetting();
}

void MyApp::SetWindowIcon() {

  int icon_width, icon_height, icon_channels;
  unsigned char *icon_data = stbi_load("resource/img/logo.png",
    &icon_width, &icon_height, &icon_channels, 0);
  if (icon_data) {
    GLFWimage image;
    image.width = icon_width;
    image.height = icon_height;
    image.pixels = icon_data;
    glfwSetWindowIcon(window_, 1, &image);
    stbi_image_free(icon_data);
  } else {
    log_s_.LogWarning("Failed to load icon image.");
  }
}

void MyApp::SetTitlebarColor(const std::array<int, 3>& color) {

  HWND hwnd = glfwGetWin32Window(window_);
  DWMWINDOWATTRIBUTE attribute = DWMWA_CAPTION_COLOR;
  COLORREF hue = RGB(color[0], color[1], color[2]);
  DwmSetWindowAttribute(hwnd, attribute, &hue, sizeof(hue));
}

void MyApp::Run(ApplicationContext& app_context) {

  last_frame_ = static_cast<float>(glfwGetTime());
  log_s_.LogInfo("Running");
  while (!glfwWindowShouldClose(window_)) {
    current_frame_ = static_cast<float>(glfwGetTime());
    glfwPollEvents();
    Display(app_context);
    glfwSwapBuffers(window_);
  }
}

void MyApp::Display(ApplicationContext& app_context) {

  delta_frame_ = current_frame_ - last_frame_;
  last_frame_ = current_frame_;
  my_gui_.Display(delta_frame_, window_, app_context);
}
