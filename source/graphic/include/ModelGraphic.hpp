// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <vector>
#include <glm/glm.hpp>
#include "Canva3D.hpp"
#include "RenderManager.hpp"
#include "LineRenderer3D.hpp"
#include "SolidRenderer3D.hpp"

class ModelGraphic : public Canva3D {
public:
    enum class ViewMode {
        PERSPECTIVE, ISOMETRIC, PLAN,
        ELEVATION_FRONT, ELEVATION_BACK, ELEVATION_LEFT, ELEVATION_RIGHT
    };
public:
    void StartPan(float x, float y);
    void ConfigureContext() override;
    void Update(float delta_frame) override;
    void Render() override;
    void ProcessInput(GLFWwindow* window, float delta_time);
    void StartDrag(float x, float y);
    void StopDrag();
    void Drag(float x, float y);
    void SetView(ViewMode mode, float level = 0.0f);
    void FocusOnPoint(float mouse_x, float mouse_y);
public:
    static ModelGraphic& GetModelGraphic();
    static void ScrollCallback(double yoffset);
    bool is_focused_ = false;
private:
    ModelGraphic();
    static ModelGraphic model_graphic_s_;
    void LoadShader();
    void ConfigureShader();
    void RenderControl();
    void ConfigureGraphic();
    void Draw();
    bool RayIntersectsAABB(const glm::vec3& ro, const glm::vec3& rd, const glm::vec3& min, const glm::vec3& max, float& dist);
    bool RayIntersectsSphere(const glm::vec3& ro, const glm::vec3& rd, const glm::vec3& center, float r, float& dist);
    bool RayIntersectsLine(const glm::vec3& ro, const glm::vec3& rd, const glm::vec3& p1, const glm::vec3& p2, float t, float& dist, glm::vec3& hp);
private:
    bool is_panning_ = false;
    ViewMode current_view_ = ViewMode::PERSPECTIVE;
    glm::vec3 focus_point_ = glm::vec3(0.0f);
    bool is_dragging_ = false;
    float last_x_ = 0.0f;
    float last_y_ = 0.0f;
    LineRenderer3D line_renderer_;
    SolidRenderer3D solid_renderer_;
    RenderManager renderes_;
};
