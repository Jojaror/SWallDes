// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "NewView.hpp"


NewView::NewView()
  : color_text_child_(IM_COL32(128, 128, 255, 255)),
  show_insert_warning_(false) {

    Initialize();
  }


void NewView::Initialize() {

  company_name_.clear();
  client_name_.clear();
  project_number_.clear();
  revision_number_.clear();
  engineer_.clear();
  supervisor_.clear();
  code_.clear();
  description_.clear();
}

void NewView::Window(bool& show_window, ApplicationContext& app_context) {

  ImVec2 button_size = ImVec2(90, 60);
  if (show_window) {
  ImGui::Begin("New Project", &show_window,
    ImGuiWindowFlags_HorizontalScrollbar |
    ImGuiWindowFlags_NoResize |
    ImGuiWindowFlags_NoDocking |
    ImGuiWindowFlags_NoCollapse);
    std::string group_title = "Project information";
    ImGui::Dummy(ImVec2(0.0f, 10.0f));
    ImVec2 title_pos = NamedChild::Begin(group_title, ImVec2(0, 400));
      ImGui::Dummy(ImVec2(0.0f, 10.0f));
      MyInput::RightInputText("Company Name", company_name_, 200);
      MyInput::RightInputText("Client Name", client_name_, 200);
      MyInput::RightInputText("Project Number", project_number_, 200);
      MyInput::RightInputText("Revision Number", revision_number_, 200);
      MyInput::RightInputText("Engineer", engineer_, 200);
      MyInput::RightInputText("Supervisor", supervisor_, 200);
      MyInput::RightInputText("Code", code_, 200);
      MyInput::RightInputText("Description", description_, 200);
      ImGui::Dummy(ImVec2(0.0f, 10.0f));
      ImGui::Dummy(ImVec2(0.0f, 10.0f)); ImGui::SameLine(500);
      if (ImGui::InvisibleButton("##hidden_fill_project_info", ImVec2(100, 30))) {
        FillProjectInfo(app_context);
      }
      bool is_hovered = ImGui::IsItemHovered();
      ImGui::SameLine(500);
      if (is_hovered) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.24f, 0.39f, 0.71f, 1.0f));
      } else {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.17f, 0.31f, 0.33f, 1.0f));
      }
      ImGui::Text("Auto Fill");
      ImGui::PopStyleColor();
    NamedChild::End(title_pos, group_title, color_text_child_);
    ImGui::Dummy(ImVec2(0.0f, 10.0f));
    ImGui::Dummy(ImVec2(0.0f, 10.0f)); ImGui::SameLine(265);
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
      if (ImGui::InvisibleButton("##hidden_build", button_size)) {
        CreateProject(show_window, app_context);
      }
    ImGui::PopStyleColor();
    ImGui::SameLine(265);
    MyButton::DummyIconButton(ICON_FA_HARD_HAT, button_size,
      "Build", "Create the project model", MyButton::Direction::Right);
  ImGui::End();
  }
  ShowInsertPopup();
}

void NewView::CreateProject(bool& show_window, ApplicationContext& app_context) {

  //
}

void NewView::ShowInsertPopup() {

  if (show_insert_warning_) {
    ImGui::OpenPopup("Project insert");
    show_insert_warning_ = false;
  }
  if (ImGui::BeginPopupModal("Project insert", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
    ImGui::Dummy(ImVec2(0.0f, 10.0f));
    ImGui::Text("ERROR: IDs must be unique per project.");
    ImGui::Dummy(ImVec2(0.0f, 20.0f));
    if (ImGui::Button("Close", ImVec2(120, 0))) {
        ImGui::CloseCurrentPopup();
    }
    ImGui::EndPopup();
  }
}

void NewView::FillProjectInfo(ApplicationContext& app_context) {

  company_name_ = app_context.current_setting.company;
  client_name_ = app_context.current_setting.client;
  project_number_ = app_context.current_setting.number;
  revision_number_ = app_context.current_setting.revision;
  engineer_ = app_context.current_setting.engineer;
  supervisor_ = app_context.current_setting.supervisor;
  code_ = app_context.current_setting.code;
  description_ = app_context.current_setting.description;
  std::cout << "Project info auto-filled from settings.\n";
}
