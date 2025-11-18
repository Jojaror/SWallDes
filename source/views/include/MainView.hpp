// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include "imgui.h"
#include "IconsFA5.h" // font icons

#include "MyButton.hpp"
//#include "ProjectMemory.hpp"
//#include "AutoFillMemory.hpp"

class MainView {

public:
  void Window(bool& show_plan, bool& show_model, bool& show_new);
  void UpdateCurrent();
public:
  MainView();
  ~MainView() = default;
private:
  void MenuBar();
  void MenuFile();
  void Report();
  void SetReport();
  void File(bool& show_new);
  void Design();
  void Main();
  void Assistance();
private:
  int button_width_, button_height_, line_step_;
  std::string report_msg_, current_, client_;
private:
  //static inline ProjectMemory& project_memory_s_ = ProjectMemory::GetProjectMemory();
  //static inline AutoFillMemory& auto_fill_memory_s_ = AutoFillMemory::GetAutoFillMemory();
};
