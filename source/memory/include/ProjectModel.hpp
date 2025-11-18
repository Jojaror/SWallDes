// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <string>
#include <vector>
#include <optional>

// Forward declaration para no incluir Base.hpp aquí
class Base; 

// Estructura de datos para un proyecto
struct Project {
    long long projectid;
    long long uid;
    std::string code;
    std::string company;
    std::string client;
    std::string project;
    std::string description;
    std::string professional;
    std::string supervisor;
    int version;
    std::string created_at;
};

// Un alias para una lista de proyectos
using ProjectList = std::vector<Project>;

// El "Modelo" que actúa como API para la tabla 'projects'
class ProjectModel {
public:
    // 1. El constructor ahora recibe una referencia a Base
    explicit ProjectModel(Base& database);

    bool Insert(Project& project);
    std::optional<Project> Get(long long project_id);
    ProjectList GetAllForUser(long long user_id);
    bool Update(const Project& project);
    bool Delete(long long project_id);

private:
    // 2. Almacena una referencia al objeto Base, no a Data
    Base& db_; 
};

