// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include "ProjectModel.hpp"
#include "UserModel.hpp"
// #include "GridModel.hpp"

class Base;

// Esta clase contiene una instancia de cada modelo.
// Sirve como un único punto de acceso a toda la capa de datos.
class AppModels {
public:
    explicit AppModels(Base& database);

    // Hacemos los modelos públicos para un acceso sencillo
    ProjectModel projects;
    UserModel users;
    // GridModel grids; //
};
