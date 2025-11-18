// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "ResultGraphic.hpp"

ResultGraphic ResultGraphic::result_graphic_s_;

ResultGraphic& ResultGraphic::GetResultGraphic() { return result_graphic_s_; }

void ResultGraphic::ScrollCallback(double yoffset) {

  result_graphic_s_.camera_.ProcessMouseScroll(static_cast<float>(yoffset));
}

void ResultGraphic::ProcessInput(GLFWwindow* window, float delta_time) {

  if ((glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) && inside_canva_)
    camera_.ProcessKeyboard(camera_.FORWARD, delta_time);
  if ((glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) && inside_canva_)
      camera_.ProcessKeyboard(camera_.BACKWARD, delta_time);
  if ((glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) && inside_canva_)
      camera_.ProcessKeyboard(camera_.LEFT, delta_time);
  if ((glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) && inside_canva_)
      camera_.ProcessKeyboard(camera_.RIGHT, delta_time);
}

void ResultGraphic::StartDrag(float x, float y) {

  camera_.StartDrag({x, y});
}

void ResultGraphic::StopDrag() {

  camera_.StopDrag();
}

void ResultGraphic::Drag(float x, float y) {

  camera_.Drag({x, y});
}

void ResultGraphic::ConfigureContext() {

  LoadShader();
  ConfigureShader();
  LoadTexture();
  RenderControl();
  ConfigureGraphic();
}


void ResultGraphic::LoadShader() {

  renderes_.LoadShader("resource/shader/vertex/solid.glsl", 
    "resource/shader/fragment/solid.glsl", "solid");
  renderes_.LoadShader("resource/shader/vertex/text.glsl",
    "resource/shader/fragment/text.glsl", "text");
  renderes_.LoadShader("resource/shader/vertex/line.glsl", 
    "resource/shader/fragment/line.glsl", "line");
  renderes_.LoadShader("resource/shader/vertex/text.glsl",
    "resource/shader/fragment/text.glsl", "text_fixed");
}

void ResultGraphic::ConfigureShader() {

  camera_.SetPosition({-100, -100});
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

void ResultGraphic::LoadTexture() {

  //
}

void ResultGraphic::RenderControl() {

  solid_renderer_ = SolidRenderer(renderes_.GetShader("solid"));
  line_renderer_ = LineRenderer(renderes_.GetShader("line"));
  text_renderer_ = TextRenderer(renderes_.GetShader("text"));
  text_fixed_renderer_ = TextRenderer(renderes_.GetShader("text_fixed"));
}

void ResultGraphic::ConfigureGraphic() {

  text_renderer_.Load("resource/font/BOOKOS.TTF", 24);
  text_fixed_renderer_.Load("resource/font/BOOKOS.TTF", 24);
  line_renderer_.ConfigureSquare();
  line_renderer_.ConfigureCircle();
  line_renderer_.ConfigureLine();
  solid_renderer_.ConfigureQuarterCircle();
  solid_renderer_.ConfigureTriangle();
}

void ResultGraphic::Update(float delta_frame) {

  projection_ = camera_.GetProjection();
  renderes_.GetShader("solid").Use().SetMatrix4("projection", projection_);
  renderes_.GetShader("text").Use().SetMatrix4("projection", projection_);
  renderes_.GetShader("line").Use().SetMatrix4("projection", projection_);
  UpdateFPS(delta_frame);
}

void ResultGraphic::Render() {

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

void ResultGraphic::Draw() {

  int x = 100;
  int y = 100;
  int beam_rigid_zone = 150;
  int beam_height = 50;
  int beam_lenght = 500;
  glm::vec3 draw_color = glm::vec3(1.0f);
  line_renderer_.DrawSquare({x, y}, -0.5, {beam_rigid_zone, beam_height}, 0, draw_color);
  line_renderer_.DrawSquare({beam_lenght + x, y}, -0.5, {beam_rigid_zone, beam_height}, 0, draw_color);
  line_renderer_.DrawSquare({x, y}, 0.5, {beam_lenght, beam_height}, 0, draw_color);
}
