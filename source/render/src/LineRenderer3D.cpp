// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */


#include "LineRenderer3D.hpp"
#include <ranges>
#include <glm/gtc/matrix_transform.hpp>

LineRenderer3D::LineRenderer3D(Shader active_shader) {
    shader = active_shader;
}

LineRenderer3D::~LineRenderer3D() {
    glDeleteVertexArrays(1, &square_VAO_);
    glDeleteBuffers(1, &square_VBO_);
    glDeleteVertexArrays(1, &circle_VAO_);
    glDeleteBuffers(1, &circle_VBO_);
    glDeleteVertexArrays(1, &line_VAO_);
    glDeleteBuffers(1, &line_VBO_);
}

void LineRenderer3D::DrawSquare(const glm::vec3& position, const glm::vec2& size,
    const glm::vec3& rotation_deg, const glm::vec4& color) {
    
    Draw(position, glm::vec3(size.x, size.y, 1.0f), rotation_deg, color, square_VAO_);
    glDrawArrays(GL_LINE_LOOP, 0, 4);
    glBindVertexArray(0);
}

void LineRenderer3D::ConfigureSquare() {
    std::vector<std::vector<float>> square = GetSquare(1.0f, 0.0f);
    std::vector<float> vertices = GetVertices(square);
    ConfigureVAO(vertices, square_VAO_);
}

std::vector<std::vector<float>> LineRenderer3D::GetSquare(float size, float pos_z) {
    std::vector<std::vector<float>> square_outline = {
        {0.0f, 0.0f, pos_z}, {size, 0.0f, pos_z}, {size, size, pos_z}, {0.0f, size, pos_z}
    };
    return square_outline;
}


void LineRenderer3D::DrawCircle(const glm::vec3& position, float radius,
    const glm::vec3& rotation_deg, const glm::vec4& color) {
    
    float diameter = radius * 2.0f;
    Draw(position, glm::vec3(diameter, diameter, 1.0f), rotation_deg, color, circle_VAO_);
    glDrawArrays(GL_LINE_LOOP, 0, 32);
    glBindVertexArray(0);
}


void LineRenderer3D::ConfigureCircle() {
    std::vector<std::vector<float>> circle = GetCircle(1.0f, 32, 0.0f);
    std::vector<float> vertices = GetVertices(circle);
    ConfigureVAO(vertices, circle_VAO_);
}

std::vector<std::vector<float>> LineRenderer3D::GetCircle(float diameter, int total_vertices, float pos_z) {
    const float PI_VALUE = 3.141592653589793f;
    return GetCircleVertices(diameter, total_vertices, pos_z, 0.0f, 2.0f * PI_VALUE);
}


void LineRenderer3D::DrawLine(const glm::vec3& start, const glm::vec3& end, const glm::vec4& color, 
                              bool is_dotted, float dash_length, float gap_length) {
    shader.Use();
    shader.SetMatrix4("model", glm::mat4(1.0f));
    shader.SetVector4f("input_color", color);
    shader.SetBoolean("u_is_dotted", is_dotted);
    if (is_dotted) {
        shader.SetVector3f("u_start_pos", start);
        shader.SetFloat("u_dash_length", dash_length);
        shader.SetFloat("u_gap_length", gap_length);
    }
    float vertices[6] = { start.x, start.y, start.z, end.x, end.y, end.z };
    glBindBuffer(GL_ARRAY_BUFFER, line_VBO_);
    glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
    glBindVertexArray(line_VAO_);
    glDrawArrays(GL_LINES, 0, 2);
    glBindVertexArray(0);
}

void LineRenderer3D::ConfigureLine() {
    glGenVertexArrays(1, &line_VAO_);
    glGenBuffers(1, &line_VBO_);
    
    glBindVertexArray(line_VAO_);
    glBindBuffer(GL_ARRAY_BUFFER, line_VBO_);
    glBufferData(GL_ARRAY_BUFFER, 6 * sizeof(float), NULL, GL_DYNAMIC_DRAW);
    
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}
