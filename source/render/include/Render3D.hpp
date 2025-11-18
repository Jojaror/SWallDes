// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <vector>
#include "Shader.hpp"
#include <glm/glm.hpp>

class Render3D {
public:
    Render3D() = default;
    ~Render3D() = default;
    
protected:
    void Draw(const glm::vec3& position, const glm::vec3& size,
        const glm::vec3& rotation_deg, const glm::vec4& color, GLuint& vertex_array_object);
    void ConfigureVAO(const std::vector<float>& vertices, GLuint& vertex_array_object);
    std::vector<float> GetVertices(const std::vector<std::vector<float>>& object);
    std::vector<std::vector<float>> GetCircleVertices(float diameter,
        int total_vertices, float pos_z, float start_angle, float end_angle);

protected:
    Shader shader;
    GLuint vertex_buffer_object;
    int num_dimensions;
    float pos_x, pos_y, pos_w, radius, angle;
};
