// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */


#include "SolidRenderer3D.hpp"

SolidRenderer3D::SolidRenderer3D(Shader active_shader) {
    shader = active_shader;
}

SolidRenderer3D::~SolidRenderer3D() {
    glDeleteVertexArrays(1, &square_VAO_);
    glDeleteVertexArrays(1, &cube_VAO_);
}

// --- CUBO SÓLIDO ---
void SolidRenderer3D::DrawCube(const glm::vec3& position, const glm::vec3& size, const glm::vec3& rotation_deg, const glm::vec4& color) {
    Draw(position, size, rotation_deg, color, cube_VAO_);
    glDrawArrays(GL_TRIANGLES, 0, 36); // 6 caras * 2 triángulos/cara * 3 vértices/triángulo = 36 vértices
    glBindVertexArray(0);
}

void SolidRenderer3D::ConfigureCube() {
    // Un cubo tiene 6 caras, cada cara tiene 2 triángulos, cada triángulo 3 vértices.
    // Total = 36 vértices
    std::vector<float> vertices = {
        // Posiciones
        // Cara Trasera
        -0.5f, -0.5f, -0.5f,
         0.5f, -0.5f, -0.5f,
         0.5f,  0.5f, -0.5f,
         0.5f,  0.5f, -0.5f,
        -0.5f,  0.5f, -0.5f,
        -0.5f, -0.5f, -0.5f,
        // Cara Frontal
        -0.5f, -0.5f,  0.5f,
         0.5f, -0.5f,  0.5f,
         0.5f,  0.5f,  0.5f,
         0.5f,  0.5f,  0.5f,
        -0.5f,  0.5f,  0.5f,
        -0.5f, -0.5f,  0.5f,
        // Cara Izquierda
        -0.5f,  0.5f,  0.5f,
        -0.5f,  0.5f, -0.5f,
        -0.5f, -0.5f, -0.5f,
        -0.5f, -0.5f, -0.5f,
        -0.5f, -0.5f,  0.5f,
        -0.5f,  0.5f,  0.5f,
        // Cara Derecha
         0.5f,  0.5f,  0.5f,
         0.5f,  0.5f, -0.5f,
         0.5f, -0.5f, -0.5f,
         0.5f, -0.5f, -0.5f,
         0.5f, -0.5f,  0.5f,
         0.5f,  0.5f,  0.5f,
        // Cara Inferior
        -0.5f, -0.5f, -0.5f,
         0.5f, -0.5f, -0.5f,
         0.5f, -0.5f,  0.5f,
         0.5f, -0.5f,  0.5f,
        -0.5f, -0.5f,  0.5f,
        -0.5f, -0.5f, -0.5f,
        // Cara Superior
        -0.5f,  0.5f, -0.5f,
         0.5f,  0.5f, -0.5f,
         0.5f,  0.5f,  0.5f,
         0.5f,  0.5f,  0.5f,
        -0.5f,  0.5f,  0.5f,
        -0.5f,  0.5f, -0.5f
    };
    ConfigureVAO(vertices, cube_VAO_);
}

// --- CUADRADO SÓLIDO (PLANO) ---
void SolidRenderer3D::DrawSquare(const glm::vec3& position, const glm::vec2& size, const glm::vec3& rotation_deg, const glm::vec4& color) {
    
    Draw(position, glm::vec3(size.x, size.y, 1.0f), rotation_deg, color, square_VAO_);
    glDrawArrays(GL_TRIANGLES, 0, 6);
    glBindVertexArray(0);
}

void SolidRenderer3D::ConfigureSquare() {
    std::vector<std::vector<float>> square = GetSquare(1.0f, 0.0f);
    std::vector<float> vertices = GetVertices(square);
    ConfigureVAO(vertices, square_VAO_);
}

std::vector<std::vector<float>> SolidRenderer3D::GetSquare(float size, float pos_z) {
    // Un cuadrado sólido se forma con dos triángulos (6 vértices)
    std::vector<std::vector<float>> square_positions = {
        {0.0f, size, pos_z},
        {size, 0.0f, pos_z},
        {0.0f, 0.0f, pos_z},

        {0.0f, size, pos_z},
        {size, size, pos_z},
        {size, 0.0f, pos_z}
    };
    return square_positions;
}

void SolidRenderer3D::DrawSphere(const glm::vec3& position, float scale, const glm::vec4& color) {
    // Para la esfera, la rotación no importa, y el tamaño es una escala uniforme.
    // Creamos una matriz de modelo simple que traslada y escala.
    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, position);
    model = glm::scale(model, glm::vec3(scale));

    // Enviamos los datos al shader
    shader.Use();
    shader.SetMatrix4("model", model);
    shader.SetVector4f("input_color", color);
    
    // Dibujamos la esfera usando sus índices
    glBindVertexArray(sphere_VAO_);
    glDrawElements(GL_TRIANGLES, sphere_index_count_, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void SolidRenderer3D::ConfigureSphere(float radius, int sectors, int stacks) {
    glGenVertexArrays(1, &sphere_VAO_);
    glGenBuffers(1, &sphere_VBO_);
    glGenBuffers(1, &sphere_EBO_);

    std::vector<glm::vec3> vertices;
    std::vector<unsigned int> indices;

    const float PI = 3.1415926535f;
    float x, y, z;

    for (int i = 0; i <= stacks; ++i) {
        float stackAngle = PI / 2 - i * PI / stacks;  // de pi/2 a -pi/2
        float xy = radius * cosf(stackAngle);
        z = radius * sinf(stackAngle);

        for (int j = 0; j <= sectors; ++j) {
            float sectorAngle = j * 2 * PI / sectors; // de 0 a 2pi

            x = xy * cosf(sectorAngle);
            y = xy * sinf(sectorAngle);
            vertices.push_back(glm::vec3(x, y, z));
        }
    }

    int k1, k2;
    for (int i = 0; i < stacks; ++i) {
        k1 = i * (sectors + 1);
        k2 = k1 + sectors + 1;

        for (int j = 0; j < sectors; ++j, ++k1, ++k2) {
            if (i != 0) {
                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(k1 + 1);
            }
            if (i != (stacks - 1)) {
                indices.push_back(k1 + 1);
                indices.push_back(k2);
                indices.push_back(k2 + 1);
            }
        }
    }
    sphere_index_count_ = indices.size();

    glBindVertexArray(sphere_VAO_);
    glBindBuffer(GL_ARRAY_BUFFER, sphere_VBO_);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(glm::vec3), vertices.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, sphere_EBO_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);
    
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0);
}
