// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "MyChild.hpp"

ImVec2 NamedChild::Begin(const std::string& title, ImVec2 child_size) {

  ImVec2 title_size = ImGui::CalcTextSize(title.c_str());
  ImVec2 cursor_pos = ImGui::GetCursorScreenPos();
  ImVec2 title_pos = ImVec2(cursor_pos.x + 10, cursor_pos.y - title_size.y / 2);
  ImGui::BeginChild(title.c_str(), child_size, true);
  return title_pos;
}

void NamedChild::End(ImVec2 title_pos, const std::string& title, ImU32 color) {

  ImGui::EndChild();
  ImGui::GetWindowDrawList()->AddText(title_pos, color, title.c_str());
}
