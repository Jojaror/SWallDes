// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "ResultView.hpp"

void ResultView::Window(bool& show_result) {

  if (show_result) {
  ImGui::Begin("Result", &show_result,
    ImGuiWindowFlags_HorizontalScrollbar |
    ImGuiWindowFlags_NoCollapse);
    result_graphic_s_.inside_canva_ = ImGui::IsWindowHovered();
    int width = ImGui::GetContentRegionAvail().x; 
    int height = ImGui::GetContentRegionAvail().y;
    result_graphic_s_.RescaleFramebuffer(width, height);
    ImVec2 pos = ImGui::GetCursorScreenPos();
    ImGui::GetWindowDrawList()->AddImage(
      reinterpret_cast<void*>(static_cast<uintptr_t>(result_graphic_s_.GetTexture())),
      ImVec2(pos.x, pos.y),
      ImVec2(pos.x + width, pos.y + height),
      ImVec2(0, 1),
      ImVec2(1, 0)
    );
  ImGui::End();
  }
}
