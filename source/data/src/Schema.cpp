// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */


#include "Schema.hpp"
#include "Base.hpp" // La implementación sí necesita la definición completa de Base
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <unordered_set>
#include <algorithm>

Schema::Schema(Base& database) : db_(database) {}

std::vector<std::string> Schema::ReadColumn(const std::string& column, const std::string& table, const std::string& order) {
    std::vector<std::string> values_vector;
    std::stringstream statement;
    statement << "SELECT " << column << " FROM " << table;
    if (!order.empty()) {
        statement << " ORDER BY " << order;
    }
    db_.ExecuteStatement(statement.str());
    values_vector.reserve(db_.GetQuery().size());
    for (const auto& row : db_.GetQuery()) {
        values_vector.emplace_back(row.at(column));
    }
    return values_vector;
}

void Schema::ApplySqlFile(const std::filesystem::path& migration_file) {
    if (!std::filesystem::exists(migration_file)) {
        throw std::runtime_error("Migration file not found: " + migration_file.string());
    }
    std::ifstream file(migration_file);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open migration file: " + migration_file.string());
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string sql_content = buffer.str();
    if (sql_content.empty()) {
        std::cout << "Migration file is empty, skipping: " << migration_file.filename().string() << std::endl;
        return;
    }
    db_.ExecuteStatement(sql_content);
}

void Schema::Up(const std::filesystem::path& migrations_path) {
    const std::string create_migrations_table =
        "CREATE TABLE IF NOT EXISTS schema_migrations ("
        " version TEXT PRIMARY KEY NOT NULL"
        ");";
    db_.ExecuteStatement(create_migrations_table);

    std::vector<std::string> applied_versions_vec = ReadColumn("version", "schema_migrations");
    std::unordered_set<std::string> applied_versions(applied_versions_vec.begin(), applied_versions_vec.end());
    std::cout << applied_versions.size() << " migrations already applied." << std::endl;

    if (!std::filesystem::exists(migrations_path) || !std::filesystem::is_directory(migrations_path)) {
        throw std::runtime_error("Migrations directory not found: " + migrations_path.string());
    }

    std::vector<std::filesystem::path> migration_files;
    for (const auto& entry : std::filesystem::directory_iterator(migrations_path)) {
        if (entry.path().extension() == ".sql" && entry.path().string().find(".up.") != std::string::npos) {
            migration_files.push_back(entry.path());
        }
    }
    std::sort(migration_files.begin(), migration_files.end());

    for (const auto& file_path : migration_files) {
        std::string filename = file_path.filename().string();
        if (applied_versions.find(filename) == applied_versions.end()) {
            std::cout << "Applying migration: " << filename << "..." << std::endl;
            try {
                db_.ExecuteStatement("BEGIN TRANSACTION;");
                ApplySqlFile(file_path);
                std::stringstream insert_stmt;
                insert_stmt << "INSERT INTO schema_migrations (version) VALUES ('" << filename << "');";
                db_.ExecuteStatement(insert_stmt.str());
                db_.ExecuteStatement("COMMIT;");
                std::cout << " -> Success." << std::endl;
            }
            catch (const std::runtime_error& e) {
                std::cerr << " -> FAILED to apply migration: " << filename << ". Error: " << e.what() << std::endl;
                db_.ExecuteStatement("ROLLBACK;");
                throw;
            }
        }
    }
    std::cout << "Migrations are up to date." << std::endl;
}

void Schema::Down(const std::filesystem::path& migrations_path, int steps) {
    std::vector<std::string> applied_versions_vec = ReadColumn("version", "schema_migrations", "version DESC");

    if (applied_versions_vec.empty()) {
        std::cout << "No migrations to reverse." << std::endl;
        return;
    }

    int migrations_to_reverse = std::min(steps, static_cast<int>(applied_versions_vec.size()));
    if (migrations_to_reverse <= 0) {
        std::cout << "Please provide a positive number of migrations to reverse." << std::endl;
        return;
    }

    std::cout << "Reversing last " << migrations_to_reverse << " migration(s)..." << std::endl;

    for (int i = 0; i < migrations_to_reverse; ++i) {
        std::string last_migration_up_file = applied_versions_vec[i];
        std::string down_filename = last_migration_up_file;
        size_t pos = down_filename.find(".up.");
        if (pos == std::string::npos) {
            std::cerr << " -> SKIPPING: Invalid migration filename format in DB: " << last_migration_up_file << std::endl;
            continue;
        }
        down_filename.replace(pos, 4, ".down.");
        std::filesystem::path down_file_path = migrations_path / down_filename;

        if (!std::filesystem::exists(down_file_path)) {
            throw std::runtime_error("Down migration file not found: " + down_file_path.string());
        }

        std::cout << "Reversing migration: " << down_filename << "..." << std::endl;

        try {
            db_.ExecuteStatement("BEGIN TRANSACTION;");
            ApplySqlFile(down_file_path);
            std::stringstream delete_stmt;
            delete_stmt << "DELETE FROM schema_migrations WHERE version = '" << last_migration_up_file << "';";
            db_.ExecuteStatement(delete_stmt.str());
            db_.ExecuteStatement("COMMIT;");
            std::cout << " -> Success." << std::endl;
        }
        catch (const std::runtime_error& e) {
            std::cerr << " -> FAILED to reverse migration: " << down_filename << ". Error: " << e.what() << std::endl;
            db_.ExecuteStatement("ROLLBACK;");
            throw;
        }
    }
    std::cout << "Finished reversing migrations." << std::endl;
}
