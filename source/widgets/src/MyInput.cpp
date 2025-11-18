// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "MyInput.hpp"

void MyInput::RightInputText(const std::string& title, std::string& project_info,
  int spacing, int width) {

  ImGui::Text(title.c_str());
  ImGui::SameLine(spacing);
  std::string object_title = "##" + title;
  char buffer[256];
  strncpy(buffer, project_info.c_str(), sizeof(buffer));
  if (width != 0) ImGui::SetNextItemWidth(width);
  if (ImGui::InputText(object_title.c_str(), buffer, sizeof(buffer))) {
    project_info = buffer;
  }
}

void MyInput::InputText(const std::string& title, std::string& str) {

  std::string object_title = "##" + title;
  char buffer[256];
  strncpy(buffer, str.c_str(), sizeof(buffer));
  if (ImGui::InputText(object_title.c_str(), buffer, sizeof(buffer))) {
    str = buffer;
  }
}

std::string MyInput::TrimTrailingZeros(const std::string& str) {
  
  std::string result = str; 
  size_t decimalPos = str.find('.');
  if (decimalPos != std::string::npos) {
    result.erase(result.find_last_not_of('0') + 1, std::string::npos);
    if (result.back() == '.') { result.pop_back(); }
  } 
  if (result.empty()) { return "0"; }
  return result;
}
