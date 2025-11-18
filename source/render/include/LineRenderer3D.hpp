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
#include "Render3D.hpp"

class LineRenderer3D : public Render3D {
public:
    LineRenderer3D(Shader active_shader);
    LineRenderer3D() = default;
    ~LineRenderer3D();

    // Métodos para configurar los VAOs una sola vez
    void ConfigureLine();
    void ConfigureSquare();
    void ConfigureCircle();

    // Métodos de dibujado actualizados para 3D
    void DrawLine(const glm::vec3& start, const glm::vec3& end, const glm::vec4& color, 
              bool is_dotted = false, float dash_length = 10.0f, float gap_length = 5.0f);
    void DrawSquare(const glm::vec3& position, const glm::vec2& size, const glm::vec3& rotation_deg, const glm::vec4& color);
    void DrawCircle(const glm::vec3& position, float radius, const glm::vec3& rotation_deg, const glm::vec4& color);

private:
    std::vector<std::vector<float>> GetSquare(float size, float pos_z);
    std::vector<std::vector<float>> GetCircle(float diameter, int total_vertices, float pos_z);

private:
    // Un VBO y VAO para cada tipo de forma
    GLuint square_VAO_, square_VBO_;
    GLuint circle_VAO_, circle_VBO_;
    GLuint line_VAO_, line_VBO_;
};
