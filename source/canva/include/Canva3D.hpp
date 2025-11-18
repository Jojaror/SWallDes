// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <gl/glew.h>
#include <GLFW/glfw3.h>
#include "Camera3D.hpp" // <-- Cambio aquí

struct Canva3D {

    virtual void ConfigureContext() = 0;
    virtual void Update(float delta_frame) = 0;
    virtual void Render() = 0;

    void CreateBaseContext(int width, int height);
    void Clean();
    GLuint GetTexture();
    void RescaleFramebuffer(int width, int height);
    void CreateFramebuffer();
    void BindFramebuffer();
    void UnbindFramebuffer();
    void UpdateFPS(float delta_time);

    int width_, height_;
    GLuint FBO_, RBO_, texture_;
    float aspect_;
    int rat_width_;
    Camera3D camera_; // <-- Cambio aquí
    bool inside_canva_;

    float frame_per_second_ = 0.0f;
    float delta_timer_ = 0.0f;
    float action_delay_ = 0.5f;
};
