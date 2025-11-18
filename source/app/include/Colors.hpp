// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <array>

#include <imgui.h> // ImVec4

namespace Colors {

  inline ImVec4 modern_black = ImVec4(0.11f, 0.11f, 0.12f, 1.0f);
  inline ImVec4 dark_gray = ImVec4(0.18f, 0.18f, 0.19f, 1.0f);
  inline ImVec4 arquitectonic_blue = ImVec4(0.24f, 0.39f, 0.51f, 1.0f); 
  inline ImVec4 dark_blue = ImVec4(0.17f, 0.31f, 0.43f, 1.0f);
  inline ImVec4 light_gray = ImVec4(0.63f, 0.63f, 0.71f, 1.0f);
  inline ImVec4 gray_blue = ImVec4(0.38f, 0.49f, 0.55f, 1.0f);
  inline ImVec4 gray_carbon = ImVec4(0.16f, 0.17f, 0.20f, 1.0f);

  namespace RGB {
    inline std::array<int, 3> modern_black = {28, 28, 30};
    inline std::array<int, 3> dark_gray = {46, 46, 58};
    inline std::array<int, 3> arquitectonic_blue = {60, 99, 130};
    inline std::array<int, 3> dark_blue = {43, 79, 109};
    inline std::array<int, 3> light_gray = {161, 161, 181};
    inline std::array<int, 3> gray_blue = {96, 125, 139};
    inline std::array<int, 3> gray_carbon = {41, 43, 51};
  }
};
