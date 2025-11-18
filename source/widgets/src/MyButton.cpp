// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "MyButton.hpp"

void MyButton::DummyIconButton(const std::string& icon, const ImVec2& button_size, 
  const std::string& name, const std::string& tip, Direction direction) {

  ImVec2 icon_size = ImGui::CalcTextSize(icon.c_str());
  ImVec2 text_size = ImGui::CalcTextSize(name.c_str());
  ImGui::BeginGroup();
    ImGui::Dummy(button_size);
    bool is_hovered = ImGui::IsItemHovered();
    if (is_hovered) {
      ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.17f, 0.31f, 0.43f, 1.0f));
    }
    RenderIconAndText(icon, icon_size, name, text_size, button_size, direction);
    if (is_hovered) {
      ImGui::PopStyleColor();
    }
  ImGui::EndGroup();
  if (ImGui::IsItemHovered()) {
    ImGui::BeginTooltip();
    ImGui::TextUnformatted(tip.c_str());
    ImGui::EndTooltip();
  }
}

void MyButton::RenderIconAndText(const std::string& icon, const ImVec2& icon_size, 
  const std::string& name, const ImVec2& text_size, const ImVec2& button_size,
  Direction direction) {

  ImVec2 cursor_pos = ImGui::GetItemRectMin();
  float padding = 5.0f;
  float icon_x = 0.0f, icon_y = 0.0f, text_x = 0.0f, text_y = 0.0f;
  switch (direction) {
    case Direction::Up:
      icon_x = (button_size.x - icon_size.x) / 2.0f;
      text_x = (button_size.x - text_size.x) / 2.0f;
      text_y = (button_size.y - text_size.y - icon_size.y - padding * 2) / 2.0f;
      icon_y = text_y + text_size.y + padding * 2;
      break;
    case Direction::Down:
      icon_x = (button_size.x - icon_size.x) / 2.0f;
      icon_y = (button_size.y - icon_size.y - text_size.y) / 2.0f;
      text_x = (button_size.x - text_size.x) / 2.0f;
      text_y = icon_y + icon_size.y;
      break;
    case Direction::Left:
      text_x = (button_size.x - text_size.x - icon_size.x - padding) / 2.0f;
      text_y = (button_size.y - text_size.y) / 2.0f;
      icon_x = text_x + text_size.x + padding;
      icon_y = (button_size.y - icon_size.y) / 2.0f;
      break;
    case Direction::Right:
      icon_x = (button_size.x - icon_size.x - text_size.x - padding) / 2.0f;
      icon_y = (button_size.y - icon_size.y) / 2.0f;
      text_x = icon_x + icon_size.x + padding;
      text_y = (button_size.y - text_size.y) / 2.0f;
      break;
  }
  ImGui::SetCursorScreenPos(ImVec2(cursor_pos.x + text_x, cursor_pos.y + text_y));
  ImGui::TextUnformatted(name.c_str());
  ImGui::SetCursorScreenPos(ImVec2(cursor_pos.x + icon_x, cursor_pos.y + icon_y));
  ImGui::TextUnformatted(icon.c_str());
}
