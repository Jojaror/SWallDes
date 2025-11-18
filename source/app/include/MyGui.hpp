// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <filesystem> // path

#include "imgui.h" // USER INTERFACE
#include "imgui_impl_glfw.h" // BACKEND WINDOW
#include "imgui_impl_opengl3.h" // BACKEND OPENGL
#include <GLFW/glfw3.h> // WINDOW CONTEXT
#include "IconsFA5.h" // FONT ICONS
//#include <implot.h> // PLOT CONTEXT

#include "Colors.hpp"
#include "BasicGraphic.hpp"
#include "ModelGraphic.hpp"
#include "ApplicationContext.hpp"
#include "MainView.hpp"
#include "ModelView.hpp"
#include "PlanView.hpp"
#include "NewView.hpp"


class MyGui {

public:
  void CreateContext(GLFWwindow* window);
  void Display(float delta_frame, GLFWwindow* window, ApplicationContext& app_context);
  void LoadSetting();
public:
  static void ScrollCallback(GLFWwindow* window, double xoffset, double yoffset);
  static void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods);
  static void MouseMoveCallback(GLFWwindow* window, double xpos, double ypos);
public:
  MyGui();
  ~MyGui();
private:
  void UpdateGuiData();
  void DrawGui(ApplicationContext& app_context);
  void InitializeFont();
  void ApplyDarkStyle();
  void ContextGraphic(int width, int height);
private:
  ImGuiIO* io_;
  ImGuiStyle* style_;
  float base_font_size_, icon_font_size_, second_font_size_, dock_separation_;
  ImFontConfig icons_config_;
  std::filesystem::path main_font_, icon_font_, second_font_;
private:
  PlanView plan_;
  ModelView model_;
  MainView main_;
  NewView new_;
  bool show_plan_, show_model_, show_new_;
private:
  static inline BasicGraphic& basic_graphic_s_ = BasicGraphic::GetBasicGraphic();
  static inline ModelGraphic& model_graphic_s_ = ModelGraphic::GetModelGraphic();
};
