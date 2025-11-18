// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "MainView.hpp"

MainView::MainView()
  : line_step_(70), button_width_(70), button_height_(60), report_msg_("") {

  UpdateCurrent();
}

void MainView::UpdateCurrent() {

  //current_ = project_memory_s_.GetCurrentProject();
  //client_ = project_memory_s_.GetCurrentClient();
}

void MainView::Window(bool& show_plan, bool& show_model, bool& show_new) {

  MenuBar();
  File(show_new);
  Main();
  Design();
  Assistance();
  Report();
}

void MainView::MenuBar() {

  if (ImGui::BeginMainMenuBar()) {
    MenuFile();
    ImGui::EndMainMenuBar();
  }
}

void MainView::MenuFile() {

  if (ImGui::BeginMenu("File")) {
    if (ImGui::MenuItem("New")) { }
    if (ImGui::MenuItem("Open")) { }
    ImGui::Separator();
    if (ImGui::MenuItem("Save")) { }
    if (ImGui::MenuItem("Save as..")) { }
    ImGui::Separator();
    if (ImGui::MenuItem("Show Log")) { }
    if (ImGui::MenuItem("Exit")) { }
    ImGui::EndMenu();
  }
}

void MainView::File(bool& show_new) {

  ImGui::Begin("##File", nullptr,
    ImGuiWindowFlags_NoTitleBar |
    ImGuiWindowFlags_NoMove |
    ImGuiWindowFlags_HorizontalScrollbar |
    ImGuiWindowFlags_NoCollapse);
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
      if (ImGui::InvisibleButton("##hidden_new", ImVec2(button_width_, button_height_))) {
        show_new = true;
      }
    ImGui::PopStyleColor();
    ImGui::SameLine(8);
    MyButton::DummyIconButton(ICON_FA_FILE, ImVec2(button_width_, button_height_),
      "New", "Create a new model", MyButton::Direction::Down);
    ImGui::SameLine(line_step_ * 1.2);
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
      if (ImGui::InvisibleButton("##hidden_open", ImVec2(button_width_, button_height_))) {
        // Open has to be an ImGui own window that calls the database for existing projects...
        //show_open = true;
      }
    ImGui::PopStyleColor();
    ImGui::SameLine(line_step_ * 1.2);
    MyButton::DummyIconButton(ICON_FA_EXCLAMATION_CIRCLE, ImVec2(button_width_,
      button_height_),
      "Open", "Open a model file", MyButton::Direction::Down);
  ImGui::End();
}

void MainView::Main() {

  ImGui::Begin("##Main", nullptr,
    ImGuiWindowFlags_NoTitleBar |
    ImGuiWindowFlags_NoMove |
    ImGuiWindowFlags_HorizontalScrollbar |
    ImGuiWindowFlags_NoCollapse);
    MyButton::DummyIconButton(ICON_FA_EXCLAMATION_CIRCLE, ImVec2(button_width_, 
      button_height_), "Steels", "Steel data table", MyButton::Direction::Down);
    ImGui::SameLine(line_step_ * 1.2);
    MyButton::DummyIconButton(ICON_FA_EXCLAMATION_CIRCLE, ImVec2(button_width_, 
      button_height_), "Property", "Data for beam design", MyButton::Direction::Down);
    ImGui::SameLine(line_step_ * 2.2);
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
      if (ImGui::InvisibleButton("##hidden_frame", ImVec2(button_width_, button_height_))) {
        //show_frame = true;
      }
    ImGui::PopStyleColor();
    ImGui::SameLine(line_step_ * 2.2);
    MyButton::DummyIconButton(ICON_FA_TORII_GATE, ImVec2(button_width_, button_height_),
      "Frame", "Add/Remove/Set beams", MyButton::Direction::Down);
    ImGui::SameLine(line_step_ * 3.2);
    MyButton::DummyIconButton(ICON_FA_EXCLAMATION_CIRCLE, ImVec2(button_width_,
      button_height_), "CAD", "Draw all beams", MyButton::Direction::Down);
    ImGui::SameLine(line_step_ * 4.2);
    MyButton::DummyIconButton(ICON_FA_EXCLAMATION_CIRCLE, ImVec2(button_width_, 
      button_height_), "Memory", "Pre-design memory PDF report", MyButton::Direction::Down);
  ImGui::End();
}

void MainView::Design() {

  ImGui::Begin("##Designer", nullptr,
    ImGuiWindowFlags_NoTitleBar |
    ImGuiWindowFlags_NoMove |
    ImGuiWindowFlags_HorizontalScrollbar |
    ImGuiWindowFlags_NoCollapse);
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
      if (ImGui::InvisibleButton("##hidden_grid", ImVec2(button_width_, button_height_))) {
        //show_grid = true;
      }
    ImGui::PopStyleColor();
    ImGui::SameLine(8);
    MyButton::DummyIconButton(ICON_FA_TABLE, ImVec2(button_width_, button_height_),
      "Grid", "Grid system", MyButton::Direction::Down);
    MyButton::DummyIconButton(ICON_FA_EXCLAMATION_CIRCLE, ImVec2(button_width_, 
      button_height_), "Beam", "Beam geometry", MyButton::Direction::Down);
    MyButton::DummyIconButton(ICON_FA_EXCLAMATION_CIRCLE, ImVec2(button_width_, 
      button_height_), "Column", "Column geometry", MyButton::Direction::Down);
    MyButton::DummyIconButton(ICON_FA_EXCLAMATION_CIRCLE, ImVec2(button_width_,
      button_height_), "Analysis", "Beam geometry & analysis", MyButton::Direction::Down);
    MyButton::DummyIconButton(ICON_FA_EXCLAMATION_CIRCLE, ImVec2(button_width_, 
      button_height_), "Flexural", "Longitudinal reinforcement", MyButton::Direction::Down);
    MyButton::DummyIconButton(ICON_FA_EXCLAMATION_CIRCLE, ImVec2(button_width_, 
      button_height_), "Stirrup", "Transversal reinforcement", MyButton::Direction::Down);
    MyButton::DummyIconButton(ICON_FA_EXCLAMATION_CIRCLE, ImVec2(button_width_, 
      button_height_), "Report", "PDF design", MyButton::Direction::Down);
  ImGui::End();
}

void MainView::Assistance() {

  SetReport();
  ImGui::Begin("##Assistance", nullptr,
    ImGuiWindowFlags_NoTitleBar |
    ImGuiWindowFlags_NoMove |
    ImGuiWindowFlags_HorizontalScrollbar |
    ImGuiWindowFlags_NoCollapse);
    ImGui::Text(current_.c_str()); ImGui::SameLine(250); ImGui::Text(client_.c_str());
    ImGui::Text(report_msg_.c_str());
  ImGui::End();
}

void MainView::Report() {

  ImGui::Begin("##Report", nullptr,
    ImGuiWindowFlags_NoTitleBar |
    ImGuiWindowFlags_NoMove |
    ImGuiWindowFlags_HorizontalScrollbar |
    ImGuiWindowFlags_NoCollapse);
    MyButton::DummyIconButton(ICON_FA_EXCLAMATION_CIRCLE, ImVec2(button_width_,
      button_height_), "Help", "Documentation/Assistance", MyButton::Direction::Down);
    ImGui::SameLine(line_step_);
    MyButton::DummyIconButton(ICON_FA_EXCLAMATION_CIRCLE, ImVec2(button_width_,
      button_height_), "Web", "Web page", MyButton::Direction::Down);
    ImGui::SameLine(line_step_ * 2);
    MyButton::DummyIconButton(ICON_FA_EXCLAMATION_CIRCLE, ImVec2(button_width_,
      button_height_), "About", "Why Beamdare?", MyButton::Direction::Down);
    ImGui::SameLine(line_step_ * 3);
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
      if (ImGui::InvisibleButton("##hidden_setting", ImVec2(button_width_, button_height_))) {
        //show_setting = true;
      }
    ImGui::PopStyleColor();
    ImGui::SameLine(line_step_ * 3);
    MyButton::DummyIconButton(ICON_FA_COGS, ImVec2(button_width_, button_height_),
      "Setting", "Set how beamdaru works", MyButton::Direction::Down);
  ImGui::End();
}

void MainView::SetReport() {

  //report_msg_ = auto_fill_memory_s_.GetErrorMsg();
}
