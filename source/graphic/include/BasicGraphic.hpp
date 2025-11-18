// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include "Colors.hpp"
#include "Canva2D.hpp"
#include "RenderManager.hpp"
#include "SolidRenderer2D.hpp"
#include "TextRenderer2D.hpp"
#include "LineRenderer2D.hpp"

class BasicGraphic : public Canva2D {

public:
  void Update(float delta_frame);
  void ProcessInput(GLFWwindow* window, float delta_time);
  void ProcessDepth(GLFWwindow* window, float amount);
  void Render();
  void ConfigureContext();
  void StartDrag(float x, float y);
  void StopDrag();
  void Drag(float x, float y);
public:
  static void ScrollCallback(double yoffset);
public:
  static BasicGraphic& GetBasicGraphic();
  BasicGraphic(const BasicGraphic&) = delete;
  BasicGraphic(BasicGraphic&&) = delete;
  BasicGraphic& operator=(const BasicGraphic&) = delete;
  BasicGraphic& operator=(const BasicGraphic&&) = delete;
protected:
  BasicGraphic();
  ~BasicGraphic() = default;
private:
  void LoadShader();
  void ConfigureShader();
  void LoadTexture();
  void RenderControl();
  void ConfigureGraphic();
  void Draw();
private:
  void DrawGridLine(const glm::vec2& grid_start, const glm::vec2& grid_end,
    const glm::vec2& bubble_size, const std::string& text = "");
private:
  SolidRenderer2D solid_renderer_;
  LineRenderer2D line_renderer_;
  TextRenderer2D text_renderer_;
  TextRenderer2D text_fixed_renderer_;
  RenderManager renderes_;
private:
  glm::mat4 projection_;
  glm::vec3 draw_color, grid_color;
  glm::vec2 bubble_size;
  std::string current_frame_;
private:
  static BasicGraphic basic_graphic_s_;
};
