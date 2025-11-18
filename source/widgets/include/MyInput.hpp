// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <string>

#include "imgui.h"

class MyInput {

public:
  static void RightInputText(const std::string& title, std::string& project_info, 
    int spacing, int width = 0);
  static void InputText(const std::string& title, std::string& str);
  std::string TrimTrailingZeros(const std::string& str);
public:
  MyInput() = default;
  ~MyInput() = default;
};
