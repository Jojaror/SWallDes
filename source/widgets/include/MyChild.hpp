// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <string>

#include "imgui.h"

class NamedChild {

public:
  static ImVec2 Begin(const std::string& title, ImVec2 child_size);
  static void End(ImVec2 title_pos, const std::string& title, ImU32 color);
public:
  NamedChild() = default;
  ~NamedChild() = default;
};
