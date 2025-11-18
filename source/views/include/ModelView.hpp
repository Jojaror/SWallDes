// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include "imgui.h"

#include "ModelGraphic.hpp"

class ModelView {
public:
    void Window(bool& show_model);
public:
    ModelView() = default;
    ~ModelView() = default;
private:
    static inline ModelGraphic& model_graphic_s_ = ModelGraphic::GetModelGraphic();
};

