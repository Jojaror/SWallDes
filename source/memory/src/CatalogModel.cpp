// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */


#include "CatalogModel.hpp"
#include <sstream>

CatalogModel::CatalogModel(Base& database) : db_(database) {}

bool CatalogModel::AddOrUpdateProject(const CatalogEntry& entry) {
    std::stringstream statement;
    statement << "INSERT OR REPLACE INTO projects_index (project_name, file_path, last_modified) VALUES ('"
              << Base::Escape(entry.project_name) << "', '"
              << Base::Escape(entry.file_path) << "', "
              << "datetime('now'));";
    try {
        db_.ExecuteStatement(statement.str());
        return true;
    } catch (const std::runtime_error& e) {
        std::cerr << "Error en CatalogModel::AddOrUpdateProject: " << e.what() << std::endl;
        return false;
    }
}

bool CatalogModel::RemoveProject(const std::string& file_path) {
    std::stringstream statement;
    statement << "DELETE FROM projects_index WHERE file_path = '" << Base::Escape(file_path) << "';";
    try {
        db_.ExecuteStatement(statement.str());
        return true;
    } catch (const std::runtime_error& e) {
        std::cerr << "Error en CatalogModel::RemoveProject: " << e.what() << std::endl;
        return false;
    }
}

std::vector<CatalogEntry> CatalogModel::GetAllProjects() {
    std::vector<CatalogEntry> entries;
    std::string statement = "SELECT id, project_name, file_path, last_modified FROM projects_index ORDER BY last_modified DESC;";
    try {
        db_.ExecuteStatement(statement);
        auto results = db_.GetQuery();
        entries.reserve(results.size());
        for (const auto& row : results) {
            entries.push_back({
                .id = std::stoll(row.at("id")),
                .project_name = row.at("project_name"),
                .file_path = row.at("file_path"),
                .last_modified = row.at("last_modified")
            });
        }
    } catch (const std::runtime_error& e) {
        std::cerr << "Error en CatalogModel::GetAllProjects: " << e.what() << std::endl;
    }
    return entries;
}
