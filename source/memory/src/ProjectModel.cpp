// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "ProjectModel.hpp"
#include "Base.hpp" // La implementación sí necesita la definición completa de Base
#include <sstream>
#include <stdexcept>

// El constructor inicializa la referencia a la base de datos
ProjectModel::ProjectModel(Base& database) : db_(database) {}

bool ProjectModel::Insert(Project& project) {
    std::stringstream statement;
    statement << "INSERT INTO projects (uid, code, company, client, project, description, professional, supervisor) VALUES ("
              << project.uid << ", '"
              << Base::Escape(project.code) << "', '"
              << Base::Escape(project.company) << "', '"
              << Base::Escape(project.client) << "', '"
              << Base::Escape(project.project) << "', '"
              << Base::Escape(project.description) << "', '"
              << Base::Escape(project.professional) << "', '"
              << Base::Escape(project.supervisor) << "');";

    try {
        // 3. Usamos la referencia 'db_' en lugar de Base::GetBase()
        db_.ExecuteStatement(statement.str());

        // Obtenemos el ID del último registro insertado
        db_.ExecuteStatement("SELECT last_insert_rowid();");
        auto result_id = db_.GetQuery();
        if (result_id.empty() || result_id[0].empty()) {
            return false;
        }
        project.projectid = std::stoll(result_id[0].begin()->second);

        // Volvemos a obtener el proyecto insertado para llenar los campos generados por la BD
        auto inserted_project_opt = Get(project.projectid);
        if(inserted_project_opt) {
            project.created_at = inserted_project_opt->created_at;
            project.version = inserted_project_opt->version;
            return true;
        }
        return false;

    } catch (const std::runtime_error& e) {
        std::cerr << "Error en ProjectModel::Insert: " << e.what() << std::endl;
        return false;
    }
}

std::optional<Project> ProjectModel::Get(long long project_id) {
    std::stringstream statement;
    statement << "SELECT projectid, uid, code, company, client, project, description, professional, supervisor, version, created_at FROM projects WHERE projectid = " << project_id;
    
    try {
        db_.ExecuteStatement(statement.str());
        auto result = db_.GetQuery();

        if (result.empty()) {
            return std::nullopt; 
        }

        const auto& row = result[0];
        Project p = {
            .projectid = std::stoll(row.at("projectid")),
            .uid = std::stoll(row.at("uid")),
            .code = row.at("code"),
            .company = row.at("company"),
            .client = row.at("client"),
            .project = row.at("project"),
            .description = row.at("description"),
            .professional = row.at("professional"),
            .supervisor = row.at("supervisor"),
            .version = std::stoi(row.at("version")),
            .created_at = row.at("created_at")
        };
        return p;

    } catch (const std::runtime_error& e) {
        std::cerr << "Error en ProjectModel::Get: " << e.what() << std::endl;
        return std::nullopt;
    }
}

ProjectList ProjectModel::GetAllForUser(long long user_id) {
    ProjectList projects;
    std::stringstream statement;
    statement << "SELECT projectid, uid, code, company, client, project, description, professional, supervisor, version, created_at FROM projects WHERE uid = " << user_id;
    
    try {
        db_.ExecuteStatement(statement.str());
        auto result = db_.GetQuery();

        projects.reserve(result.size());
        for (const auto& row : result) {
            projects.push_back({
                .projectid = std::stoll(row.at("projectid")),
                .uid = std::stoll(row.at("uid")),
                .code = row.at("code"),
                .company = row.at("company"),
                .client = row.at("client"),
                .project = row.at("project"),
                .description = row.at("description"),
                .professional = row.at("professional"),
                .supervisor = row.at("supervisor"),
                .version = std::stoi(row.at("version")),
                .created_at = row.at("created_at")
            });
        }
    } catch (const std::runtime_error& e) {
        std::cerr << "Error en ProjectModel::GetAllForUser: " << e.what() << std::endl;
    }
    return projects;
}

bool ProjectModel::Update(const Project& project) {
    std::stringstream statement;
    statement << "UPDATE projects SET "
              << "company = '" << Base::Escape(project.company) << "', "
              << "client = '" << Base::Escape(project.client) << "', "
              << "project = '" << Base::Escape(project.project) << "', "
              << "description = '" << Base::Escape(project.description) << "', "
              << "professional = '" << Base::Escape(project.professional) << "', "
              << "supervisor = '" << Base::Escape(project.supervisor) << "', "
              << "version = version + 1 "
              << "WHERE projectid = " << project.projectid << " AND version = " << project.version;

    try {
        db_.ExecuteStatement(statement.str());
        // Se podría añadir una comprobación de las filas afectadas para más robustez
        return true; 
    } catch (const std::runtime_error& e) {
        std::cerr << "Error en ProjectModel::Update: " << e.what() << std::endl;
        return false;
    }
}

bool ProjectModel::Delete(long long project_id) {
    std::stringstream statement;
    statement << "DELETE FROM projects WHERE projectid = " << project_id;
    
    try {
        db_.ExecuteStatement(statement.str());
        return true;
    } catch (const std::runtime_error& e) {
        std::cerr << "Error en ProjectModel::Delete: " << e.what() << std::endl;
        return false;
    }
}
