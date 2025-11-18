// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */


#include "Canva3D.hpp"

void Canva3D::Clean() { 
    glDeleteFramebuffers(1, &FBO_);
    glDeleteTextures(1, &texture_);
    glDeleteRenderbuffers(1, &RBO_);
}

void Canva3D::CreateBaseContext(int width, int height) {
    width_ = width;
    height_ = height;
    FBO_ = 0; RBO_ = 0; texture_ = 0;
    frame_per_second_ = 0; delta_timer_ = 0;
    action_delay_ = 0.5f;

    if (height != 0) { aspect_ = (float)width / (float)height; }
    rat_width_ = height * aspect_;

    frame_per_second_ = 0.0f;
    delta_timer_ = 0.0f;

    // Se inicializa la nueva cámara 3D
    camera_ = Camera3D(width_, height_);
    
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    CreateFramebuffer();
    BindFramebuffer();
    glViewport(0, 0, width_, height_);
    UnbindFramebuffer();
    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
}

void Canva3D::CreateFramebuffer() {
    glGenFramebuffers(1, &FBO_);
    glBindFramebuffer(GL_FRAMEBUFFER, FBO_);
    glGenTextures(1, &texture_);
    glBindTexture(GL_TEXTURE_2D, texture_);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width_, height_, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture_, 0);
    glGenRenderbuffers(1, &RBO_);
    glBindRenderbuffer(GL_RENDERBUFFER, RBO_);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width_, height_);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, RBO_);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
       //std::cout << "ERROR::FRAMEBUFFER:: Framebuffer is not complete!\n";
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    glBindTexture(GL_TEXTURE_2D, 0);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);
}

void Canva3D::RescaleFramebuffer(int width, int height) {
    width_ = width;
    height_ = height;
    
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    BindFramebuffer();
    glBindTexture(GL_TEXTURE_2D, texture_);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width_, height_, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture_, 0);
    glBindRenderbuffer(GL_RENDERBUFFER, RBO_);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, width_, height_);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, RBO_);
    
    if (height_ != 0) { aspect_ = (float)width_ / (float)height_; }
    rat_width_ = height_ * aspect_;
    camera_.RescaleCamera(width_, height_);
    
    glViewport(0, 0, width_, height_);
    UnbindFramebuffer();
    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
}

void Canva3D::BindFramebuffer() { glBindFramebuffer(GL_FRAMEBUFFER, FBO_); }
void Canva3D::UnbindFramebuffer() { glBindFramebuffer(GL_FRAMEBUFFER, 0); }
GLuint Canva3D::GetTexture() { return texture_; }

void Canva3D::UpdateFPS(float delta_frame) {
    delta_timer_ += delta_frame;
    if (delta_timer_ > action_delay_) {
        if (delta_frame > 0.0f) {
            frame_per_second_ = 1.0f / delta_frame;
        }
        delta_timer_ = 0.0f;
    }
}
