// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include "Colors.hpp"
#include "Canva.hpp"
#include "RenderManager.hpp"
#include "SolidRenderer.hpp"
#include "TextRenderer.hpp"
#include "LineRenderer.hpp"

class ResultGraphic : public Canva {

public:
  void Update(float delta_frame);
  void ProcessInput(GLFWwindow* window, float delta_time);
  void Render();
  void ConfigureContext();
  void StartDrag(float x, float y);
  void StopDrag();
  void Drag(float x, float y);
public:
  static void ScrollCallback(double yoffset);
public:
  static ResultGraphic& GetResultGraphic();
  ResultGraphic(const ResultGraphic&) = delete;
  ResultGraphic(ResultGraphic&&) = delete;
  ResultGraphic& operator=(const ResultGraphic&) = delete;
  ResultGraphic& operator=(const ResultGraphic&&) = delete;
protected:
  ResultGraphic() = default;
  ~ResultGraphic() = default;
private:
  void LoadShader();
  void ConfigureShader();
  void LoadTexture();
  void RenderControl();
  void ConfigureGraphic();
  void Draw();
private:
  //void DrawGridLine(const glm::vec2& grid_start, const glm::vec2& grid_end,
    //const glm::vec2& bubble_size, const std::string& text = "");
private:
  SolidRenderer solid_renderer_;
  LineRenderer line_renderer_;
  TextRenderer text_renderer_;
  TextRenderer text_fixed_renderer_;
  RenderManager renderes_;
private:
  glm::mat4 projection_;
  glm::vec3 background_color_;
  //glm::vec3 draw_color, grid_color;
  //glm::vec2 bubble_size;
  //std::string current_frame_;
  //std::unordered_map<std::string, std::array<float, 5>> grids_;
private:
  static ResultGraphic result_graphic_s_;
  //static inline FrameMemory& frame_memory_s_ = FrameMemory::GetFrameMemory();
  //static inline GridMemory& grid_memory_s_ = GridMemory::GetGridMemory();
};
