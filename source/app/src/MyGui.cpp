// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "MyGui.hpp"

MyGui::MyGui()
: io_(nullptr), style_(nullptr), dock_separation_(1.0f), 
  main_font_("resource/font/BOOKOS.ttf"),
  icon_font_("resource/font/fa-solid-900.ttf"),
  second_font_("resource/font/SHOWG.ttf"),
  base_font_size_(20.0f), icon_font_size_(30.0f), second_font_size_(20.0f),
  show_plan_(true), show_model_(true), show_new_(false) 
{}

MyGui::~MyGui() {
    basic_graphic_s_.Clean();
    model_graphic_s_.Clean();
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void MyGui::CreateContext(GLFWwindow* window) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    io_ = &ImGui::GetIO();
    style_ = &ImGui::GetStyle();
    ApplyDarkStyle();
    io_->ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io_->ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io_->ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
    if (io_->ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
        style_->WindowRounding = 0.0f;
        style_->Colors[ImGuiCol_WindowBg].w = 1.0f;
    }
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 460");
    InitializeFont();
    ContextGraphic(1000, 600);
}

void MyGui::InitializeFont() {
    const ImWchar iconsRanges[] = { ICON_MIN_FA, ICON_MAX_16_FA, 0 };
    io_->Fonts->AddFontFromFileTTF(main_font_.string().c_str(), base_font_size_);
    icons_config_.MergeMode = true;
    icons_config_.PixelSnapH = true;
    icons_config_.GlyphMinAdvanceX = icon_font_size_;
    io_->Fonts->AddFontFromFileTTF(icon_font_.string().c_str(), icon_font_size_, &icons_config_, iconsRanges);
    io_->Fonts->AddFontFromFileTTF(second_font_.string().c_str(), second_font_size_);
    io_->Fonts->Build();
}

void MyGui::ContextGraphic(int width, int height) {
    basic_graphic_s_.CreateContext(width, height);
    basic_graphic_s_.ConfigureContext();
    model_graphic_s_.CreateBaseContext(width, height);
    model_graphic_s_.ConfigureContext();
}

void MyGui::ScrollCallback(GLFWwindow* window, double xoffset, double yoffset) {
    if (model_graphic_s_.inside_canva_) {
        ModelGraphic::ScrollCallback(yoffset);
    } else if (basic_graphic_s_.inside_canva_) {
        BasicGraphic::ScrollCallback(yoffset);
    }
}

void MyGui::MouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    double x, y;
    glfwGetCursorPos(window, &x, &y);
    if (model_graphic_s_.inside_canva_) {
        if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS && button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
            model_graphic_s_.FocusOnPoint(x, y);
        } 
        else if (button == GLFW_MOUSE_BUTTON_RIGHT && action == GLFW_PRESS) {
            model_graphic_s_.StartDrag(static_cast<float>(x), static_cast<float>(y));
        }
        else if (button == GLFW_MOUSE_BUTTON_MIDDLE && action == GLFW_PRESS) {
            model_graphic_s_.StartPan(static_cast<float>(x), static_cast<float>(y));
        }
        if (action == GLFW_RELEASE && (button == GLFW_MOUSE_BUTTON_RIGHT || button == GLFW_MOUSE_BUTTON_MIDDLE)) {
            model_graphic_s_.StopDrag();
        }
    } else if (basic_graphic_s_.inside_canva_) {
        if (button == GLFW_MOUSE_BUTTON_RIGHT) {
            if (action == GLFW_PRESS) {
                basic_graphic_s_.StartDrag(static_cast<float>(x), static_cast<float>(y));
            } else if (action == GLFW_RELEASE) {
                basic_graphic_s_.StopDrag();
            }
        }
    }
}

void MyGui::MouseMoveCallback(GLFWwindow* window, double xpos, double ypos) {
    if (model_graphic_s_.inside_canva_) {
        model_graphic_s_.Drag(static_cast<float>(xpos), static_cast<float>(ypos));
    } else if (basic_graphic_s_.inside_canva_ && basic_graphic_s_.camera_.is_dragging) {
        basic_graphic_s_.Drag(static_cast<float>(xpos), static_cast<float>(ypos));
    }
}

void MyGui::Display(float delta_frame, GLFWwindow* window, ApplicationContext& app_context) {
    basic_graphic_s_.ProcessInput(window, delta_frame);
    model_graphic_s_.ProcessInput(window, delta_frame);
    basic_graphic_s_.Update(delta_frame);
    model_graphic_s_.Update(delta_frame);
    basic_graphic_s_.Render();
    model_graphic_s_.Render();
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
    ImGui::DockSpaceOverViewport();
    UpdateGuiData();
    DrawGui(app_context);
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    if (io_->ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
        GLFWwindow* backup_window = glfwGetCurrentContext();
        ImGui::UpdatePlatformWindows();
        ImGui::RenderPlatformWindowsDefault();
        glfwMakeContextCurrent(backup_window);
    }
}

void MyGui::DrawGui(ApplicationContext& app_context) {
    main_.Window(show_plan_, show_model_, show_new_);
    plan_.Window(show_plan_);
    model_.Window(show_model_);
    new_.Window(show_new_, app_context);
}

void MyGui::LoadSetting() {
    // Lógica para cargar configuraciones
}

void MyGui::UpdateGuiData() {
    // Lógica para actualizar datos de la UI
}

void MyGui::ApplyDarkStyle() {
    ImGuiStyle& style = *style_;
    ImVec4* colors = style.Colors;
    style.FrameBorderSize = 1.0f;
    style.FrameRounding = 8.0f;
    style.GrabRounding = 8.0f;
    style.ScrollbarRounding = 8.0f;
    style.WindowRounding = 8.0f;
    style.TabRounding = 8.0f;
    style.PopupRounding = 8.0f;
    style.FramePadding = ImVec2(10, 6);
    style.ItemSpacing = ImVec2(10, 6);
    style.ScrollbarSize = 15.0f;
    colors[ImGuiCol_Text] = Colors::light_gray;
    colors[ImGuiCol_TextDisabled] = Colors::dark_blue;
    colors[ImGuiCol_TitleBg] = Colors::gray_carbon;
    colors[ImGuiCol_TitleBgActive] = Colors::gray_carbon;
    colors[ImGuiCol_TitleBgCollapsed] = Colors::gray_carbon;
    colors[ImGuiCol_DockingPreview] = Colors::gray_carbon;
    colors[ImGuiCol_DockingEmptyBg] = Colors::gray_carbon;
    colors[ImGuiCol_WindowBg] = Colors::modern_black;
    colors[ImGuiCol_ChildBg] = Colors::modern_black;
    colors[ImGuiCol_PopupBg] = Colors::modern_black;
    colors[ImGuiCol_MenuBarBg] = Colors::modern_black;
    colors[ImGuiCol_Button] = Colors::modern_black;
    colors[ImGuiCol_ButtonHovered] = Colors::modern_black;
    colors[ImGuiCol_ButtonActive] = Colors::modern_black;
    colors[ImGuiCol_FrameBg] = Colors::modern_black;
    colors[ImGuiCol_FrameBgHovered] = Colors::modern_black;
    colors[ImGuiCol_FrameBgActive] = Colors::modern_black;
    colors[ImGuiCol_Header] = Colors::gray_carbon;
    colors[ImGuiCol_HeaderHovered] = Colors::dark_blue;
    colors[ImGuiCol_HeaderActive] = Colors::gray_carbon;
    colors[ImGuiCol_SliderGrab] = Colors::dark_blue;
    colors[ImGuiCol_SliderGrabActive] = Colors::dark_blue;
    colors[ImGuiCol_CheckMark] = Colors::dark_blue;
    colors[ImGuiCol_Tab] = Colors::gray_carbon;
    colors[ImGuiCol_TabHovered] = Colors::gray_carbon;
    colors[ImGuiCol_TabActive] = Colors::gray_carbon;
    colors[ImGuiCol_TabUnfocused] = Colors::gray_carbon;
    colors[ImGuiCol_TabUnfocusedActive] = Colors::gray_carbon;
    colors[ImGuiCol_ScrollbarBg] = Colors::gray_carbon;
    colors[ImGuiCol_ScrollbarGrab] = Colors::dark_blue;
    colors[ImGuiCol_ScrollbarGrabHovered] = Colors::dark_blue;
    colors[ImGuiCol_ScrollbarGrabActive] = Colors::dark_blue;
    colors[ImGuiCol_Border] = Colors::gray_carbon;
    colors[ImGuiCol_BorderShadow] = Colors::dark_gray;
    colors[ImGuiCol_Separator] = Colors::dark_gray;
    colors[ImGuiCol_ResizeGrip] = Colors::gray_carbon;
    colors[ImGuiCol_ResizeGripHovered] = Colors::gray_carbon;
    colors[ImGuiCol_ResizeGripActive] = Colors::gray_carbon;
}
