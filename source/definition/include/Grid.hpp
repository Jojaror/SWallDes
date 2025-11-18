// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include "imgui.h" // ImVec4
#include <string>
#include <vector>

class Grid {

public:
  std::string GetId();
  std::string GetType();
  std::string GetBubblePos();
  float GetOrdinate();
  bool GetVisible();
public:
  Grid(const std::string& id, const std::string& type, const std::string& bubble_pos,
    float ordinate, bool visible, const ImVec4& color);
  Grid() = default;
  ~Grid() = default;
public:
  ImVec4 color_;
private:
  std::string id_, type_, bubble_pos_;
  float ordinate_;
  bool visible_;
};

class GridSet {

public:
  void AddGrid(Grid* grid);
  std::string GetOrientation();
  std::vector<Grid*> GetSet();
public:
  GridSet(const std::string& orientation);
  GridSet() = default;
  ~GridSet() = default;
private:
  std::string orientation_;
  std::vector<Grid*> set_;
};
