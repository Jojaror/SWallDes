// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */


#include "SettingModel.hpp"
#include "Base.hpp"
#include <sstream>

SettingModel::SettingModel(Base& database) : db_(database) {}

AppSettings SettingModel::LoadSettings() {
    AppSettings settings; // Comienza con los valores por defecto.
    std::string statement = "SELECT key, value FROM settings;";
    
    try {
        db_.ExecuteStatement(statement);
        auto results = db_.GetQuery();
        // Creamos un mapa para un acceso más fácil
        std::map<std::string, std::string> settings_map;
        for (const auto& row : results) {
            settings_map[row.at("key")] = row.at("value");
        }

        // Sobrescribimos los valores por defecto si existen en la BD.
        if (settings_map.count("theme")) {
            settings.theme = settings_map.at("theme");
        }
        if (settings_map.count("units")) {
            settings.units = settings_map.at("units");
        }
        // ... aquí buscarías más configuraciones

    } catch (const std::runtime_error& e) {
        std::cerr << "Error en SettingsModel::LoadSettings: " << e.what() << ". Usando configuraciones por defecto." << std::endl;
    }
    return settings;
}

void SettingModel::SaveSettings(const AppSettings& settings) {
    try {
        // Guardamos cada configuración en una transacción para asegurar consistencia.
        db_.ExecuteStatement("BEGIN TRANSACTION;");
        SetValue("theme", settings.theme);
        SetValue("units", settings.units);
        // ... aquí guardarías más configuraciones
        db_.ExecuteStatement("COMMIT;");
    } catch (const std::runtime_error& e) {
        std::cerr << "Error en SettingsModel::SaveSettings: " << e.what() << std::endl;
        db_.ExecuteStatement("ROLLBACK;"); // Revertimos en caso de error
    }
}

void SettingModel::SetValue(const std::string& key, const std::string& value) {
    std::stringstream statement;
    statement << "INSERT OR REPLACE INTO settings (key, value) VALUES ('"
              << Base::Escape(key) << "', '" << Base::Escape(value) << "');";
    db_.ExecuteStatement(statement.str());
}
