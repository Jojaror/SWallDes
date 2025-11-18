// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "PlanView.hpp"

void PlanView::Window(bool& show_plan) {
  if (show_plan) {
    ImGui::Begin("Plan", &show_plan,
      ImGuiWindowFlags_HorizontalScrollbar |
      ImGuiWindowFlags_NoCollapse);
    basic_graphic_s_.inside_canva_ = ImGui::IsWindowHovered();
    ImVec2 viewport_panel_size = ImGui::GetContentRegionAvail();
    if (viewport_panel_size.x != basic_graphic_s_.width_ || viewport_panel_size.y != basic_graphic_s_.height_) {
      basic_graphic_s_.RescaleFramebuffer(viewport_panel_size.x, viewport_panel_size.y);
    }
    GLuint texture_id = basic_graphic_s_.GetTexture();
    ImGui::Image(reinterpret_cast<void*>(static_cast<uintptr_t>(texture_id)), viewport_panel_size, ImVec2(0, 1), ImVec2(1, 0));
    ImGui::End();
  }
}
