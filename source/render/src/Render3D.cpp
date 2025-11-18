
// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "Render3D.hpp"
#include <ranges>
#include <glm/gtc/matrix_transform.hpp>

void Render3D::Draw(const glm::vec3& position, const glm::vec3& size,
    const glm::vec3& rotation_deg, const glm::vec4& color, GLuint& vertex_array_object) {

    shader.Use();
    glm::mat4 model = glm::mat4(1.0f);
    
    model = glm::translate(model, position);
    model = glm::translate(model, glm::vec3(0.5f * size.x, 0.5f * size.y, 0.5f * size.z));
    model = glm::rotate(model, glm::radians(rotation_deg.y), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, glm::radians(rotation_deg.x), glm::vec3(1.0f, 0.0f, 0.0f));
    model = glm::rotate(model, glm::radians(rotation_deg.z), glm::vec3(0.0f, 0.0f, 1.0f));
    model = glm::translate(model, glm::vec3(-0.5f * size.x, -0.5f * size.y, -0.5f * size.z));

    model = glm::scale(model, size);

    shader.SetMatrix4("model", model);
    shader.SetVector4f("input_color", color);

    glBindVertexArray(vertex_array_object);
}

void Render3D::ConfigureVAO(const std::vector<float>& vertices, GLuint& vertex_array_object) {
    glGenVertexArrays(1, &vertex_array_object);
    glGenBuffers(1, &vertex_buffer_object);
    glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer_object);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(),
        GL_STATIC_DRAW);
    
    num_dimensions = 3;
    glBindVertexArray(vertex_array_object);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, num_dimensions, GL_FLOAT, GL_FALSE,
        num_dimensions * sizeof(float), (void*)0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

std::vector<float> Render3D::GetVertices(const std::vector<std::vector<float>>& object) {
    std::vector<float> vertices;
    for (const auto& vertice : object) {
        vertices.insert(vertices.end(), vertice.begin(), vertice.end());
    }
    return vertices;
}

std::vector<std::vector<float>> Render3D::GetCircleVertices(float diameter,
    int total_vertices, float pos_z, float start_angle, float end_angle) {
    
    pos_x = 0.0f;
    pos_y = 0.0f;
    radius = diameter / 2.0f;
    std::vector<std::vector<float>> circle_positions;
    circle_positions.reserve(total_vertices);
    for (int i : std::views::iota(0, total_vertices)) {
        angle = start_angle + (end_angle - start_angle) * float(i) / float(total_vertices - 1);
        
        std::vector<float> vertice = {
            radius * cos(angle) + pos_x,
            radius * sin(angle) + pos_y,
            pos_z
        };
        circle_positions.emplace_back(vertice);
    }
    return circle_positions;
}