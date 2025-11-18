// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */


#pragma once
#include <string>
#include <map>
#include <unordered_map>
#include <functional>
#include "Base.hpp"
#include <sstream>

class Base;

// Un struct para mantener las configuraciones cargadas en memoria.
// Valores por defecto
struct AppSettings {
    std::string theme = "";
    std::string units = "";
    std::string company = "";
    std::string client = "";
    std::string number = "";
    std::string revision = "";
    std::string engineer = "";
    std::string supervisor = "";
    std::string code = "";
    std::string description = "";
    // ...
};

class SettingModel {
public:
    explicit SettingModel(Base& database);

    // Carga todas las configuraciones de la BD a un struct AppSettings.
    AppSettings LoadSettings();
    // Guarda todas las configuraciones de un struct AppSettings a la BD.
    void SaveSettings(const AppSettings& settings);

private:
    Base& db_;
    // Función auxiliar para guardar un par clave-valor.
    void SetValue(const std::string& key, const std::string& value);
};
