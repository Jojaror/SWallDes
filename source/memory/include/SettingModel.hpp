// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */


#pragma once
#include <string>
#include <map>

class Base;

// Un struct para mantener las configuraciones cargadas en memoria.
struct AppSettings {
    std::string theme = "Dark"; // Valor por defecto
    std::string units = "Metric"; // Valor por defecto
    // ... puedes añadir más configuraciones aquí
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
