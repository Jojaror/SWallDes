// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <filesystem>
#include <string>
#include <vector>
#include <unordered_map>
#include <stdexcept>
#include <iostream>

#include <sqlite3.h>

class Base {
public:
    // 1. El constructor ahora es público
    Base();
    ~Base(); // Un destructor explícito para cerrar la conexión

    // Métodos públicos
    void ConnectOpen(const std::filesystem::path& database_name);
    void ConnectClose();
    void ExecuteStatement(const std::string& statement_SQL);
    std::vector<std::unordered_map<std::string, std::string>> GetQuery();

    // Variable pública para que el `catch` en `main` pueda verificarla
    sqlite3* database;

    // Prevenimos la copia para evitar problemas con el puntero a la BD
    Base(const Base&) = delete;
    Base& operator=(const Base&) = delete;

    static std::string Escape(const std::string& s);

private:
    char* err_msg_;
    int retcode_;
    std::vector<std::unordered_map<std::string, std::string>> query_;
    std::unordered_map<std::string, std::string> query_buffer_;

    // El callback sigue siendo estático, como lo requiere la API de C de SQLite
    static int Callback(void* callback_data, int argc, char** argv, char** col_name);
};
