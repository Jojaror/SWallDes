// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include "imgui.h"

#include "BasicGraphic.hpp"

class PlanView {

public:
  void Window(bool& show_model);
public:
  PlanView() = default;
  ~PlanView() = default;
private:
  static inline BasicGraphic& basic_graphic_s_ = BasicGraphic::GetBasicGraphic();
};
