// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "Grid.hpp"

Grid::Grid(const std::string& id, const std::string& type, const std::string& bubble_pos,
  float ordinate, bool visible, const ImVec4& color)
  : id_(id), type_(type), bubble_pos_(bubble_pos), ordinate_(ordinate),
  visible_(visible), color_(color) {}

std::string Grid::GetId() { return id_; }

std::string Grid::GetType() { return type_; }

std::string Grid::GetBubblePos() { return bubble_pos_; }

float Grid::GetOrdinate() { return ordinate_; }

bool Grid::GetVisible() { return visible_; }

// GRIDSET
GridSet::GridSet(const std::string& orientation) : orientation_(orientation) {}

void GridSet::AddGrid(Grid* grid) { set_.push_back(grid); }

std::string GridSet::GetOrientation() { return orientation_; }

std::vector<Grid*> GridSet::GetSet() { return set_; }
