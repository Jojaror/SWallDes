// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <string>

#include "IconsFA5.h" // font icons

#include "MyChild.hpp"
#include "MyInput.hpp"
#include "MyButton.hpp"
#include "ApplicationContext.hpp"

class NewView {

public:
  void Window(bool& show_window, ApplicationContext& app_context);
public:
  NewView();
  ~NewView() = default;
private:
  void Initialize();
  void CreateProject(bool& show_window, ApplicationContext& app_context);
  void FillProjectInfo(ApplicationContext& app_context);
  void ShowInsertPopup();
private:
  std::string company_name_, client_name_, project_number_, revision_number_;
  std::string design_code_, engineer_, supervisor_, code_, description_;
  ImU32 color_text_child_;
  bool show_insert_warning_;
};
