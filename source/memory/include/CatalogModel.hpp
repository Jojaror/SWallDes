// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */


#pragma once
#include <string>
#include <vector>
#include <filesystem>
#include "Base.hpp"

// Representa una entrada en la base de datos del catálogo.
struct CatalogEntry {
    long long id;
    std::string project_name;
    std::string file_path;
    std::string last_modified;
};

class CatalogModel {
public:
    explicit CatalogModel(Base& database);
    bool AddOrUpdateProject(const CatalogEntry& entry);
    bool RemoveProject(const std::string& file_path);
    std::vector<CatalogEntry> GetAllProjects();
private:
    Base& db_;
};

