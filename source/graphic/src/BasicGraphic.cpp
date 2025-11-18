// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "BasicGraphic.hpp"

BasicGraphic BasicGraphic::basic_graphic_s_;

BasicGraphic::BasicGraphic()
  : current_frame_("") {}

BasicGraphic& BasicGraphic::GetBasicGraphic() { return basic_graphic_s_; }

void BasicGraphic::ScrollCallback(double yoffset) {

  basic_graphic_s_.camera_.ProcessMouseScroll(static_cast<float>(yoffset));
}

void BasicGraphic::ProcessInput(GLFWwindow* window, float delta_time) {

  if ((glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) && inside_canva_)
    camera_.ProcessKeyboard(camera_.FORWARD, delta_time);
  if ((glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) && inside_canva_)
    camera_.ProcessKeyboard(camera_.BACKWARD, delta_time);
  if ((glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) && inside_canva_)
    camera_.ProcessKeyboard(camera_.LEFT, delta_time);
  if ((glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) && inside_canva_)
    camera_.ProcessKeyboard(camera_.RIGHT, delta_time);
}

void BasicGraphic::ProcessDepth(GLFWwindow* window, float delta_time) {

  if ((glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) && inside_canva_) {
    camera_.ProcessDepth(camera_.CNEAR, delta_time);
    camera_.ProcessDepth(camera_.CFAR, delta_time);
  }
  if ((glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) && inside_canva_) {
    camera_.ProcessDepth(camera_.CNEAR, -delta_time);
    camera_.ProcessDepth(camera_.CFAR, -delta_time);
  }
}

void BasicGraphic::ConfigureContext() {

  LoadShader();
  ConfigureShader();
  LoadTexture();
  RenderControl();
  ConfigureGraphic();
}

void BasicGraphic::StartDrag(float x, float y) {

  camera_.StartDrag({x, y});
}

void BasicGraphic::StopDrag() {

  camera_.StopDrag();
}

void BasicGraphic::Drag(float x, float y) {

  camera_.Drag({x, y});
}

void BasicGraphic::LoadShader() {

  renderes_.LoadShader("resource/shader/vertex/solid.glsl", 
    "resource/shader/fragment/solid.glsl", "solid");
  renderes_.LoadShader("resource/shader/vertex/text.glsl",
    "resource/shader/fragment/text.glsl", "text");
  renderes_.LoadShader("resource/shader/vertex/line.glsl", 
    "resource/shader/fragment/line.glsl", "line");
  renderes_.LoadShader("resource/shader/vertex/text.glsl",
    "resource/shader/fragment/text.glsl", "text_fixed");
}

void BasicGraphic::ConfigureShader() {

  camera_.SetPosition({-300, -400});
  projection_ = camera_.GetProjection();
  renderes_.GetShader("solid").Use().SetInteger("solid", 0);
  renderes_.GetShader("solid").Use().SetMatrix4("projection", projection_);
  renderes_.GetShader("text").Use().SetInteger("text", 0);
  renderes_.GetShader("text").Use().SetMatrix4("projection", projection_);
  renderes_.GetShader("line").Use().SetInteger("line", 0);
  renderes_.GetShader("line").Use().SetMatrix4("projection", projection_);
  renderes_.GetShader("text_fixed").Use().SetInteger("text_fixed", 0);
  renderes_.GetShader("text_fixed").Use().SetMatrix4("projection", projection_);
}

void BasicGraphic::LoadTexture() {

  //
}

void BasicGraphic::RenderControl() {

  solid_renderer_ = SolidRenderer2D(renderes_.GetShader("solid"));
  line_renderer_ = LineRenderer2D(renderes_.GetShader("line"));
  text_renderer_ = TextRenderer2D(renderes_.GetShader("text"));
  text_fixed_renderer_ = TextRenderer2D(renderes_.GetShader("text_fixed"));
}

void BasicGraphic::ConfigureGraphic() {

  text_renderer_.Load("resource/font/BOOKOS.TTF", 24);
  text_fixed_renderer_.Load("resource/font/BOOKOS.TTF", 24);
  line_renderer_.ConfigureSquare();
  line_renderer_.ConfigureCircle();
  line_renderer_.ConfigureLine();
  solid_renderer_.ConfigureQuarterCircle();
  solid_renderer_.ConfigureTriangle();
}

void BasicGraphic::Update(float delta_frame) {

  projection_ = camera_.GetProjection();
  renderes_.GetShader("solid").Use().SetMatrix4("projection", projection_);
  renderes_.GetShader("text").Use().SetMatrix4("projection", projection_);
  renderes_.GetShader("line").Use().SetMatrix4("projection", projection_);
  UpdateFPS(delta_frame);
  //current_frame_ = frame_memory_s_.GetCurrentFrame();
  //grids_ = grid_memory_s_.GetGrids();
}

void BasicGraphic::Render() {

  BindFramebuffer();
  GLint viewport[4];
  glGetIntegerv(GL_VIEWPORT, viewport);
  glViewport(0, 0, width_, height_);
  glClearColor(0.24f, 0.39f, 0.51f, 1.0f); // background
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  Draw();
  glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
  UnbindFramebuffer();
}

void BasicGraphic::Draw() {

  draw_color = glm::vec3(1.0f);
  /* if (!current_frame_.empty()) {
    text_fixed_renderer_.DrawText(current_frame_, 
      {-280, -370}, 1, 1, glm::vec3(0.11, 0.11, 0.12));
    if (!grids_.empty()) {
      for (const auto& grid : grids_) {
        if (grid.first != "NULL") {
          DrawGridLine({grid.second[0], grid.second[1] + grid.second[2]/2}, 
            {grid.second[0], grid.second[1] - grid.second[2]/2}, 
            {grid.second[3], grid.second[4]}, grid.first);
        } else {
          DrawGridLine({grid.second[0], grid.second[1]}, 
            {grid.second[2] + grid.second[0], grid.second[1]}, 
            {grid.second[3], grid.second[4]});
        }
      }
    }
  } */
  int x = 100;
  int y = 100;
  int beam_rigid_zone = 150;
  int beam_height = 50;
  int beam_lenght = 500;
  line_renderer_.DrawSquare({x, y}, -0.5, {beam_rigid_zone, beam_height}, 0, draw_color);
  line_renderer_.DrawSquare({beam_lenght + x, y}, -0.5, {beam_rigid_zone, beam_height}, 0, draw_color);
  line_renderer_.DrawSquare({x, y}, 0.5, {beam_lenght, beam_height}, 0, draw_color);
  line_renderer_.DrawSquare({x, y}, -0.9, {beam_rigid_zone*2, beam_height*2}, 0, draw_color);
}

void BasicGraphic::DrawGridLine(const glm::vec2& grid_start, const glm::vec2& grid_end,
  const glm::vec2& bubble_size, const std::string& text) {

  grid_color = glm::vec3(0.63f, 0.63f, 0.71f);
  if (text.empty()) {
    line_renderer_.DrawCircle({grid_start.x - bubble_size.x/2, grid_start.y}, 0,
      bubble_size, 0, grid_color);
    solid_renderer_.DrawQuarterCircle({grid_start.x - bubble_size.x/2, grid_start.y}, 0,
      bubble_size, 0, grid_color);
    solid_renderer_.DrawTriangle({grid_start.x - bubble_size.x - bubble_size.x/2,
      grid_start.y + bubble_size.y/2}, 0, bubble_size, 90, grid_color);
    solid_renderer_.DrawQuarterCircle({grid_start.x - bubble_size.x - bubble_size.x/2,
      grid_start.y - bubble_size.y}, 0, bubble_size, 180, grid_color);
    solid_renderer_.DrawTriangle({grid_start.x - bubble_size.x/2, grid_start.y -
      bubble_size.y - bubble_size.y/2}, 0, bubble_size, 270, grid_color);
    line_renderer_.DrawLine({grid_start.x, grid_start.y}, {grid_end.x, grid_end.y}, 0,
      grid_color, true);
    line_renderer_.DrawCircle({grid_end.x + bubble_size.x/2, grid_end.y}, 0, bubble_size,
      0, grid_color);
    solid_renderer_.DrawQuarterCircle({grid_end.x + bubble_size.x/2, grid_end.y}, 0,
      bubble_size, 0, grid_color);
    solid_renderer_.DrawTriangle({grid_end.x - bubble_size.x/2, grid_end.y +
      bubble_size.y/2}, 0, bubble_size, 90, grid_color);
    solid_renderer_.DrawQuarterCircle({grid_end.x - bubble_size.x/2, grid_end.y -
      bubble_size.y}, 0, bubble_size, 180, grid_color);
    solid_renderer_.DrawTriangle({grid_end.x + bubble_size.x/2, grid_end.y - bubble_size.y -
      bubble_size.y/2}, 0, bubble_size, 270, grid_color);
  } else {
    line_renderer_.DrawCircle({grid_start.x, grid_start.y + bubble_size.y/2}, 0,
      bubble_size, 0, grid_color);
    line_renderer_.DrawLine({grid_start.x, grid_start.y}, {grid_end.x, grid_end.y}, 0,
      grid_color, true);
    line_renderer_.DrawCircle({grid_end.x, grid_end.y - bubble_size.y/2}, 0, bubble_size,
      0, grid_color);
    text_renderer_.DrawText(text, {grid_start.x - bubble_size.x/4.5, grid_start.y +
      bubble_size.y/4.5}, 1, 1, grid_color);
    text_renderer_.DrawText(text, {grid_end.x - bubble_size.x/4.5, grid_end.y -
      bubble_size.y/1.5}, 1, 1, grid_color);
  }
}
