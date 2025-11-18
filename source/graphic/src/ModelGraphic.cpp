// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */



#include "ModelGraphic.hpp"
#include <limits>

ModelGraphic ModelGraphic::model_graphic_s_;

ModelGraphic::ModelGraphic() {}

ModelGraphic& ModelGraphic::GetModelGraphic() { return model_graphic_s_; }

void ModelGraphic::ScrollCallback(double yoffset) {
    model_graphic_s_.camera_.ProcessMouseScroll(static_cast<float>(yoffset));
}

void ModelGraphic::ProcessInput(GLFWwindow* window, float delta_time) {
    if (!inside_canva_) return;
    static bool f_key_last_state = false;
    bool f_key_current_state = glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS;
    if (f_key_current_state && !f_key_last_state) {
        is_focused_ = !is_focused_;
        if (is_focused_) {
            focus_point_ = {400.0f, 150.0f, 400.0f};
            camera_.LookAt(focus_point_);
        }
    }
    f_key_last_state = f_key_current_state;
    if (is_focused_) {
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
            camera_.position_ += camera_.front_ * camera_.movement_speed_ * delta_time;
        }
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
            camera_.position_ -= camera_.front_ * camera_.movement_speed_ * delta_time;
        }
    } else {
        if (glfwGetKey(window, GLFW_KEY_O) == GLFW_PRESS) SetView(ViewMode::PERSPECTIVE);
        if (glfwGetKey(window, GLFW_KEY_I) == GLFW_PRESS) SetView(ViewMode::ISOMETRIC);
        if (glfwGetKey(window, GLFW_KEY_P) == GLFW_PRESS) {
            if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) SetView(ViewMode::PLAN, 0.0f);
            if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) SetView(ViewMode::PLAN, 300.0f);
        }
        if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS) {
            if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) SetView(ViewMode::ELEVATION_FRONT);
            if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) SetView(ViewMode::ELEVATION_BACK);
            if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) SetView(ViewMode::ELEVATION_RIGHT);
            if (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS) SetView(ViewMode::ELEVATION_LEFT);
        }
        bool isElevationView = (current_view_ == ViewMode::ELEVATION_FRONT || current_view_ == ViewMode::ELEVATION_BACK || 
                                current_view_ == ViewMode::ELEVATION_LEFT  || current_view_ == ViewMode::ELEVATION_RIGHT);
        if (current_view_ == ViewMode::PERSPECTIVE) {
            if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::FORWARD, delta_time);
            if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::BACKWARD, delta_time);
            if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::LEFT, delta_time);
            if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::RIGHT, delta_time);
            if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::UP, delta_time);
            if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::DOWN, delta_time);
        } else if (isElevationView) {
            if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::UP, delta_time);
            if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::DOWN, delta_time);
            if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::LEFT, delta_time);
            if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::RIGHT, delta_time);
            if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::FORWARD, delta_time);
            if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::BACKWARD, delta_time);
        } else if (current_view_ == ViewMode::PLAN) {
            if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::UP, delta_time);
            if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::DOWN, delta_time);
            if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::LEFT, delta_time);
            if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::RIGHT, delta_time);
            if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::FORWARD, delta_time);
            if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::BACKWARD, delta_time);
        } else { // Isometric
            if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::FORWARD, delta_time);
            if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::BACKWARD, delta_time);
            if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::LEFT, delta_time);
            if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::RIGHT, delta_time);
            if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::UP, delta_time);
            if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) camera_.ProcessKeyboard(Camera3D::DOWN, delta_time);
        }
    }
}

void ModelGraphic::ConfigureContext() {
    CreateBaseContext(1000, 600);
    LoadShader();
    ConfigureShader();
    RenderControl();
    ConfigureGraphic();
}

void ModelGraphic::StartDrag(float x, float y) {
    is_dragging_ = true;
    last_x_ = x;
    last_y_ = y;
}

void ModelGraphic::StopDrag() {
    is_dragging_ = false;
    is_panning_ = false;
}

void ModelGraphic::StartPan(float x, float y) {
    is_panning_ = true;
    last_x_ = x;
    last_y_ = y;
}

void ModelGraphic::Drag(float x, float y) {
    float xoffset = x - last_x_;
    float yoffset = last_y_ - y;
    last_x_ = x;
    last_y_ = y;

    if (is_dragging_) {
        if (is_focused_) {
        } else if (current_view_ == ViewMode::PERSPECTIVE || current_view_ == ViewMode::ISOMETRIC) {
            camera_.ProcessMouseMovement(xoffset, yoffset);
        }
    } 
    else if (is_panning_) {
        if (current_view_ == ViewMode::PERSPECTIVE || current_view_ == ViewMode::ISOMETRIC) {
             camera_.ProcessMousePan(xoffset, yoffset);
        }
    }
}

void ModelGraphic::LoadShader() {
    renderes_.LoadShader("resource/shader/vertex/line3D.glsl", "resource/shader/fragment/line3D.glsl", "line");
    renderes_.LoadShader("resource/shader/vertex/solid_vertex3D.glsl", "resource/shader/fragment/solid_fragment3D.glsl", "solid");
}

void ModelGraphic::ConfigureShader() {
    SetView(ViewMode::PERSPECTIVE); 
}

void ModelGraphic::RenderControl() {
    line_renderer_ = LineRenderer3D(renderes_.GetShader("line"));
    solid_renderer_ = SolidRenderer3D(renderes_.GetShader("solid"));
}

void ModelGraphic::ConfigureGraphic() {
    line_renderer_.ConfigureLine();
    solid_renderer_.ConfigureCube();
    solid_renderer_.ConfigureSphere();
}

void ModelGraphic::SetView(ViewMode mode, float level) {
    current_view_ = mode;
    glm::vec3 scene_center = {400.0f, 150.0f, 400.0f};

    switch (mode) {
        case ViewMode::PERSPECTIVE:
        case ViewMode::ISOMETRIC:
            camera_.near_plane_ = 0.1f;
            camera_.far_plane_ = 5000.0f;
            if (mode == ViewMode::PERSPECTIVE) {
                camera_.SetProjectionMode(Camera3D::ProjectionType::PERSPECTIVE);
            } else {
                camera_.SetProjectionMode(Camera3D::ProjectionType::ORTHOGRAPHIC);
            }
            camera_.SetPosition({-600.0f, 600.0f, 1500.0f});
            camera_.LookAt(scene_center);
            break;
        case ViewMode::PLAN: { 
            camera_.SetProjectionMode(Camera3D::ProjectionType::ORTHOGRAPHIC);
            glm::vec3 camera_pos = {scene_center.x, level + 2000.0f, scene_center.z};
            camera_.SetPosition(camera_pos);
            camera_.LookAt({scene_center.x, level, scene_center.z});
            float slice_thickness = 10.0f;
            float dist_to_level = camera_pos.y - level;
            camera_.near_plane_ = dist_to_level - slice_thickness / 2.0f;
            camera_.far_plane_  = dist_to_level + slice_thickness / 2.0f;
            break;
        }
        case ViewMode::ELEVATION_FRONT:
        case ViewMode::ELEVATION_BACK:
        case ViewMode::ELEVATION_RIGHT:
        case ViewMode::ELEVATION_LEFT:
            camera_.SetProjectionMode(Camera3D::ProjectionType::ORTHOGRAPHIC);
            camera_.near_plane_ = 0.1f;
            camera_.far_plane_ = 5000.0f;
            if (mode == ViewMode::ELEVATION_FRONT) camera_.SetPosition(scene_center + glm::vec3(0, 0, 2000));
            if (mode == ViewMode::ELEVATION_BACK)  camera_.SetPosition(scene_center - glm::vec3(0, 0, 2000));
            if (mode == ViewMode::ELEVATION_RIGHT) camera_.SetPosition(scene_center + glm::vec3(2000, 0, 0));
            if (mode == ViewMode::ELEVATION_LEFT)  camera_.SetPosition(scene_center - glm::vec3(2000, 0, 0));
            camera_.LookAt(scene_center);
            break;
    }
}

void ModelGraphic::Update(float delta_frame) {
    glm::mat4 projection = camera_.GetProjectionMatrix();
    glm::mat4 view = camera_.GetViewMatrix();
    Shader line_shader = renderes_.GetShader("line");
    line_shader.Use();
    line_shader.SetMatrix4("projection", projection);
    line_shader.SetMatrix4("view", view);
    Shader solid_shader = renderes_.GetShader("solid");
    solid_shader.Use();
    solid_shader.SetMatrix4("projection", projection);
    solid_shader.SetMatrix4("view", view);
    UpdateFPS(delta_frame);
}

void ModelGraphic::FocusOnPoint(float mouse_x, float mouse_y) {
    if (current_view_ == ViewMode::PLAN || current_view_ == ViewMode::ELEVATION_FRONT ||
        current_view_ == ViewMode::ELEVATION_BACK || current_view_ == ViewMode::ELEVATION_LEFT ||
        current_view_ == ViewMode::ELEVATION_RIGHT) {
        return; 
    }
    float x = (2.0f * mouse_x) / width_ - 1.0f;
    float y = 1.0f - (2.0f * mouse_y) / height_;
    glm::mat4 inv_projection = glm::inverse(camera_.GetProjectionMatrix());
    glm::vec4 ray_eye = inv_projection * glm::vec4(x, y, -1.0, 1.0);
    ray_eye = glm::vec4(ray_eye.x, ray_eye.y, -1.0, 0.0);
    glm::mat4 inv_view = glm::inverse(camera_.GetViewMatrix());
    glm::vec3 ray_dir = glm::normalize(glm::vec3(inv_view * ray_eye));
    glm::vec3 ray_origin = camera_.position_;
    float closest_distance = std::numeric_limits<float>::max();
    bool hit_found = false;
    glm::vec3 hit_point_candidate;
    float altura_columna = 300.0f;
    float espaciado = 400.0f;
    int num_columnas_por_lado = 3;
    float radio_nodo = 5.0f;
    for (int i = 0; i < num_columnas_por_lado; ++i) {
        for (int j = 0; j < num_columnas_por_lado; ++j) {
            glm::vec3 tope_columna = { i * espaciado, altura_columna, j * espaciado };
            glm::vec3 base_columna = { i * espaciado, 0.0f, j * espaciado };
            float distance;
            if (RayIntersectsSphere(ray_origin, ray_dir, tope_columna, radio_nodo, distance) && distance < closest_distance) {
                closest_distance = distance;
                hit_point_candidate = ray_origin + ray_dir * distance;
                hit_found = true;
            }
            if (RayIntersectsSphere(ray_origin, ray_dir, base_columna, radio_nodo, distance) && distance < closest_distance) {
                closest_distance = distance;
                hit_point_candidate = ray_origin + ray_dir * distance;
                hit_found = true;
            }
        }
    }
    if (hit_found) {
        is_focused_ = true;
        focus_point_ = hit_point_candidate;
        camera_.LookAt(focus_point_);
    }
}

void ModelGraphic::Render() {
    BindFramebuffer();
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    glViewport(0, 0, width_, height_);
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    Draw();
    glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
    UnbindFramebuffer();
}

void ModelGraphic::Draw() {
    glm::vec4 color_elementos = glm::vec4(0.8f, 0.8f, 0.85f, 0.4f);
    glm::vec4 color_losa = glm::vec4(0.7f, 0.65f, 0.6f, 0.5f);
    glm::vec4 color_esqueleto = glm::vec4(1.0f, 1.0f, 0.0f, 1.0f);
    glm::vec4 color_nodos = glm::vec4(1.0f, 0.0f, 0.0f, 1.0f);
    { // Portico
        float altura_columna = 300.0f;
        float ancho_elemento = 30.0f;
        float espaciado = 400.0f;
        int num_columnas_por_lado = 3;
        glLineWidth(3.0f);
        for (int i = 0; i < num_columnas_por_lado; ++i) {
            for (int j = 0; j < num_columnas_por_lado; ++j) {
                float x = i * espaciado;
                float z = j * espaciado;
                glm::vec3 base_columna = glm::vec3(x, 0.0f, z);
                glm::vec3 tope_columna = glm::vec3(x, altura_columna, z);
                float radio_nodo = 5.0f;
                solid_renderer_.DrawSphere(tope_columna, radio_nodo, color_nodos);
                solid_renderer_.DrawSphere(base_columna, radio_nodo, color_nodos);
                line_renderer_.DrawLine({x, 0.0f, z}, {x, altura_columna, z}, color_esqueleto);
                solid_renderer_.DrawCube({x, altura_columna / 2.0f, z}, {ancho_elemento, altura_columna, ancho_elemento}, glm::vec3(0.0f), color_elementos);
                if (i < num_columnas_por_lado - 1) {
                    line_renderer_.DrawLine({x, altura_columna, z}, {x + espaciado, altura_columna, z}, color_esqueleto, true, 20.0f, 15.0f);
                    solid_renderer_.DrawCube({x + espaciado / 2.0f, altura_columna, z}, {espaciado, ancho_elemento, ancho_elemento}, glm::vec3(0.0f), color_elementos);
                }
                if (j < num_columnas_por_lado - 1) {
                    line_renderer_.DrawLine({x, altura_columna, z}, {x, altura_columna, z + espaciado}, color_esqueleto, true, 20.0f, 15.0f);
                    solid_renderer_.DrawCube({x, altura_columna, z + espaciado / 2.0f}, {ancho_elemento, ancho_elemento, espaciado}, glm::vec3(0.0f), color_elementos);
                }
            }
        }
        glLineWidth(1.0f);
    }
    { // Losa
        float ancho_losa = 400.0f * 2.0f;
        float altura_losa = 5.0f;
        glm::vec3 pos_losa = glm::vec3(400.0f, 300.0f + altura_losa / 2.0f, 400.0f);
        glm::vec3 tam_losa = glm::vec3(ancho_losa, altura_losa, ancho_losa);
        solid_renderer_.DrawCube(pos_losa, tam_losa, glm::vec3(0.0f), color_losa);
    }
}

bool ModelGraphic::RayIntersectsAABB(const glm::vec3& ray_origin, const glm::vec3& ray_dir, const glm::vec3& aabb_min, const glm::vec3& aabb_max, float& intersection_distance) {
    glm::vec3 inv_dir = 1.0f / ray_dir;
    glm::vec3 tMin = (aabb_min - ray_origin) * inv_dir;
    glm::vec3 tMax = (aabb_max - ray_origin) * inv_dir;
    glm::vec3 t1 = glm::min(tMin, tMax);
    glm::vec3 t2 = glm::max(tMin, tMax);
    float tNear = glm::max(glm::max(t1.x, t1.y), t1.z);
    float tFar = glm::min(glm::min(t2.x, t2.y), t2.z);
    if (tNear > tFar || tFar < 0.0f) {
        return false;
    }
    intersection_distance = tNear > 0.0f ? tNear : tFar;
    return true;
}

bool ModelGraphic::RayIntersectsSphere(const glm::vec3& ray_origin, const glm::vec3& ray_dir, const glm::vec3& sphere_center, float sphere_radius, float& intersection_distance) {
    glm::vec3 oc = ray_origin - sphere_center;
    float a = glm::dot(ray_dir, ray_dir);
    float b = 2.0f * glm::dot(oc, ray_dir);
    float c = glm::dot(oc, oc) - sphere_radius * sphere_radius;
    float discriminant = b * b - 4 * a * c;
    if (discriminant < 0) {
        return false;
    } else {
        float t0 = (-b - sqrt(discriminant)) / (2.0f * a);
        if (t0 > 0.0f) {
            intersection_distance = t0;
            return true;
        }
        float t1 = (-b + sqrt(discriminant)) / (2.0f * a);
        if (t1 > 0.0f) {
            intersection_distance = t1;
            return true;
        }
    }
    return false;
}

bool ModelGraphic::RayIntersectsLine(const glm::vec3& ray_origin, const glm::vec3& ray_dir, 
                                       const glm::vec3& p1, const glm::vec3& p2, float threshold, 
                                       float& intersection_distance, glm::vec3& hit_pos) 
{
    glm::vec3 u = ray_dir;
    glm::vec3 v = p2 - p1;
    glm::vec3 w = ray_origin - p1;
    float a = glm::dot(u, u);
    float b = glm::dot(u, v);
    float c = glm::dot(v, v);
    float d = glm::dot(u, w);
    float e = glm::dot(v, w);
    float denom = a * c - b * b;
    if (std::abs(denom) < 0.0001f) {
        return false;
    }
    float t_ray = (b * e - c * d) / denom;
    float t_line = (a * e - b * d) / denom;
    if (t_line >= 0.0f && t_line <= 1.0f) {
        glm::vec3 closest_point_on_ray = ray_origin + t_ray * ray_dir;
        glm::vec3 closest_point_on_line = p1 + t_line * v;
        float distance = glm::distance(closest_point_on_ray, closest_point_on_line);

        if (distance < threshold) {
            intersection_distance = glm::distance(ray_origin, closest_point_on_ray);
            hit_pos = closest_point_on_line;
            return true;
        }
    }
    return false;
}

