// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */


#pragma once
#include <memory>
#include <filesystem>
#include <cstdint>
#include "Base.hpp"
#include "AppModels.hpp"
#include "CatalogModel.hpp"
#include "SettingModel.hpp" 

class ApplicationContext {
public:
    ApplicationContext();
    void Initialize(); // Ahora inicializa catálogo Y configuraciones

    // Lógica para manejar archivos de proyecto
    void CreateNewProject(const std::filesystem::path& new_project_path);
    void OpenProject(const std::string& project_path);
    void CloseProject();
    
    // Acceso a los modelos y configuraciones
    CatalogModel& GetCatalogModel();
    AppModels* GetCurrentProjectModels();
    const AppSettings& GetSettings() const; // Obtener config actual
    void UpdateSettings(const AppSettings& new_settings); // Guardar nueva config

private:
    static const uint32_t APP_ID = 0x5341524F; 

    // Tres conexiones a bases de datos distintas
    Base catalog_db_;
    Base setting_db_;
    std::unique_ptr<Base> project_db_;

    // Modelos para cada conexión
    CatalogModel catalog_model_;
    SettingModel setting_model_;
    std::unique_ptr<AppModels> project_models_;

    // Mantenemos las configuraciones actuales en memoria
    AppSettings current_setting_;
};
