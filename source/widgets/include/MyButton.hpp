// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <string>

#include "imgui.h"

class MyButton {

public:
  enum class Direction { Up, Down, Left, Right };
public:
  static void DummyIconButton(const std::string& icon, const ImVec2& button_size,
    const std::string& name, const std::string& tip, Direction direction);
public:
  MyButton() = default;
  ~MyButton() = default;
private:
  static void RenderIconAndText(const std::string& icon, const ImVec2& icon_size, const std::string& name,
    const ImVec2& text_size, const ImVec2& button_size, Direction direction);
};
