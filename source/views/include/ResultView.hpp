// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include "imgui.h"

#include "ResultGraphic.hpp"

class ResultView {

public:
  void Window(bool& show_result);
public:
  ResultView() = default;
  ~ResultView() = default;
private:
  static inline ResultGraphic& result_graphic_s_ = ResultGraphic::GetResultGraphic();
};
