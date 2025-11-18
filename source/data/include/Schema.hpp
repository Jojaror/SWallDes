// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <filesystem>
#include <string>

// Forward declaration para evitar incluir Base.hpp en el header
class Base;

class Schema {
public:
    // El constructor recibe una referencia a la clase Base para interactuar con la BD
    explicit Schema(Base& database);

    // Aplica todas las migraciones ".up.sql" pendientes
    void Up(const std::filesystem::path& migrations_path);

    // Revierte un número específico de migraciones ".down.sql"
    void Down(const std::filesystem::path& migrations_path, int steps = 1);

private:
    // Referencia al manejador de la base de datos
    Base& db_; 

    // Métodos privados de ayuda
    void ApplySqlFile(const std::filesystem::path& migration_file);
    std::vector<std::string> ReadColumn(const std::string& column, const std::string& table, const std::string& order = "");
};
