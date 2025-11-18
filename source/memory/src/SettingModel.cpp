// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */


#include "SettingModel.hpp"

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
        // Definir valores por defecto centralizados y mapear setters para evitar múltiples ifs.
        std::unordered_map<std::string, std::string> defaults = {
            {"theme", "Dark"},
            {"units", "SI"},
            {"company", "SWALLDARE"},
            {"client", "N/A"},
            {"number", "P0012601"},
            {"revision", "1"},
            {"engineer", "SWALLDARE"},
            {"supervisor", "SWALLDARE"},
            {"code", "NSR-10"},
            {"description", "N/A"}
        };

        std::unordered_map<std::string, std::function<void(const std::string&)>> setters = {
            {"theme",    [&](const std::string& v){ settings.theme = v; }},
            {"units",    [&](const std::string& v){ settings.units = v; }},
            {"company",  [&](const std::string& v){ settings.company = v; }},
            {"client",   [&](const std::string& v){ settings.client = v; }},
            {"number",   [&](const std::string& v){ settings.number = v; }},
            {"revision", [&](const std::string& v){ settings.revision = v; }},
            {"engineer", [&](const std::string& v){ settings.engineer = v; }},
            {"supervisor",[&](const std::string& v){ settings.supervisor = v; }},
            {"code",     [&](const std::string& v){ settings.code = v; }},
            {"description", [&](const std::string& v){ settings.description = v; }}
        };

        for (const auto& kv : defaults) {
            const std::string& key = kv.first;
            const std::string value = settings_map.count(key) ? settings_map.at(key) : kv.second;
            auto it = setters.find(key);
            if (it != setters.end()) it->second(value);
        }
        // ...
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
        SetValue("company", settings.company);
        SetValue("client", settings.client);
        SetValue("number", settings.number);
        SetValue("revision", settings.revision);
        SetValue("engineer", settings.engineer);
        SetValue("supervisor", settings.supervisor);
        SetValue("code", settings.code);
        SetValue("description", settings.description);
        // ...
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
