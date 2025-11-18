// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */


#include "ApplicationContext.hpp"
#include "Schema.hpp"
#include <sstream>

ApplicationContext::ApplicationContext() 
    : catalog_model_(catalog_db_),
      setting_model_(setting_db_) 
{}

void ApplicationContext::Initialize() {
    // 1. Inicializar y migrar la base de datos de configuraciones
    setting_db_.ConnectOpen("./resource/data/setting.db");
    Schema settings_schema(setting_db_);
    settings_schema.Up("./resource/migration/setting");

    // 2. Cargar las configuraciones en memoria
    current_setting_ = setting_model_.LoadSettings();
    std::cout << "Configuraciones cargadas (Tema: " << current_setting_.theme 
              << ", Unidades: " << current_setting_.units << ")\n";

    // 3. Inicializar y migrar la base de datos del catálogo
    catalog_db_.ConnectOpen("./resource/data/catalog.db");
    Schema catalog_schema(catalog_db_);
    catalog_schema.Up("./resource/migration/catalog");
}

void ApplicationContext::CreateNewProject(const std::filesystem::path& new_project_path) {
    std::cout << "\n--- Creando nuevo proyecto en: " << new_project_path << " ---\n";
    CloseProject();
    
    Base new_db;
    new_db.ConnectOpen(new_project_path);

    std::stringstream pragma_stmt;
    pragma_stmt << "PRAGMA application_id = " << APP_ID << ";";
    new_db.ExecuteStatement(pragma_stmt.str());
    
    Schema project_schema(new_db);
    project_schema.Up("./resource/migration/project");

    CatalogEntry new_entry;
    new_entry.project_name = new_project_path.stem().string();
    new_entry.file_path = new_project_path.string();
    catalog_model_.AddOrUpdateProject(new_entry);
    
    std::cout << "Proyecto '" << new_entry.project_name << "' creado y añadido al catálogo.\n";
    OpenProject(new_project_path.string());
}

void ApplicationContext::OpenProject(const std::string& project_path) {
    std::cout << "\n--- Abriendo proyecto: " << project_path << " ---\n";
    CloseProject();

    project_db_ = std::make_unique<Base>();
    project_db_->ConnectOpen(project_path);

    try {
        project_db_->ExecuteStatement("PRAGMA application_id;");
        auto result = project_db_->GetQuery();
        uint32_t file_app_id = 0;
        if (!result.empty()) {
            file_app_id = std::stoul(result[0].at("application_id"));
        }
        if (file_app_id != APP_ID) {
            throw std::runtime_error("El archivo no es un proyecto válido o está corrupto.");
        }
    } catch (...) {
        CloseProject();
        throw;
    }

    project_models_ = std::make_unique<AppModels>(*project_db_);

    auto entry_list = catalog_model_.GetAllProjects();
    for(const auto& entry : entry_list) {
        if (entry.file_path == project_path) {
            catalog_model_.AddOrUpdateProject(entry);
            break;
        }
    }
    std::cout << "Proyecto '" << project_path << "' abierto. Modelos listos para usar.\n";
}

void ApplicationContext::CloseProject() {
    if (project_db_) {
        std::cout << "\n--- Cerrando proyecto actual ---\n";
        project_models_.reset();
        project_db_.reset();
    }
}

CatalogModel& ApplicationContext::GetCatalogModel() {
    return catalog_model_;
}

AppModels* ApplicationContext::GetCurrentProjectModels() {
    return project_models_.get();
}

const AppSettings& ApplicationContext::GetSettings() const {
    return current_setting_;
}

void ApplicationContext::UpdateSettings(const AppSettings& new_settings) {
    setting_model_.SaveSettings(new_settings);
    current_setting_ = new_settings; // Actualizamos la copia en memoria
    std::cout << "Configuraciones guardadas (Tema: " << current_setting_.theme 
              << ", Unidades: " << current_setting_.units << ")\n";
}
