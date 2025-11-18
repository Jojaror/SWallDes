// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */


#pragma once
#include <vector>
#include <gl/glew.h>
#include <glm/glm.hpp>

#include "Shader.hpp"
#include "Render3D.hpp"

class SolidRenderer3D : public Render3D {
public:
    void ConfigureCube();
    void DrawCube(const glm::vec3& position, const glm::vec3& size, const glm::vec3& rotation_deg, const glm::vec4& color);
    void ConfigureSquare();
    void DrawSquare(const glm::vec3& position, const glm::vec2& size, const glm::vec3& rotation_deg, const glm::vec4& color);
    void ConfigureSphere(float radius = 1.0f, int sectors = 36, int stacks = 18);
    void DrawSphere(const glm::vec3& position, float scale, const glm::vec4& color);
public:
    SolidRenderer3D(Shader active_shader);
    SolidRenderer3D() = default;
    ~SolidRenderer3D();
private:
    std::vector<std::vector<float>> GetSquare(float size, float pos_z);
private:
    GLuint cube_VAO_;
    GLuint square_VAO_;
    GLuint sphere_VAO_, sphere_VBO_, sphere_EBO_;
    unsigned int sphere_index_count_;
};
