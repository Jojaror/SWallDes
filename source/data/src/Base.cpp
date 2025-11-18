// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "Base.hpp"

// El constructor inicializa los miembros a un estado seguro
Base::Base() : database(nullptr), err_msg_(nullptr), retcode_(0) {
    query_.reserve(20);
}

// El destructor se asegura de cerrar la conexión si todavía está abierta
Base::~Base() {
    ConnectClose();
}

std::vector<std::unordered_map<std::string, std::string>> Base::GetQuery() {
    return query_;
}

void Base::ConnectOpen(const std::filesystem::path& database_name) {
    retcode_ = sqlite3_open(database_name.string().c_str(), &database);
    if (retcode_ != SQLITE_OK) {
        std::cerr << "Can't open database: " << sqlite3_errmsg(database) << "\n";
        sqlite3_close(database); // Cierra el manejador en caso de error
        database = nullptr;
        throw std::runtime_error("Failed to open database");
    }
    else {
        ExecuteStatement("PRAGMA FOREIGN_KEYS = ON;");
    }
}

void Base::ConnectClose() {
    if (database) {
        sqlite3_close(database);
        database = nullptr;
    }
}

void Base::ExecuteStatement(const std::string& statement_SQL) {
    query_.clear();
    // 2. Pasamos 'this' (el puntero al objeto actual) como dato al callback
    retcode_ = sqlite3_exec(database, statement_SQL.c_str(), Callback, this, &err_msg_);
    if (retcode_ != SQLITE_OK) {
        std::string error_message = "SQL error: ";
        if (err_msg_) {
            error_message += err_msg_;
            sqlite3_free(err_msg_);
            err_msg_ = nullptr;
        }
        throw std::runtime_error(error_message);
    }
}

// 3. El callback ahora recibe el puntero 'this' y lo convierte para acceder
//    a los miembros no estáticos (query_buffer_, query_)
int Base::Callback(void* callback_data, int argc, char** argv, char** col_name) {
    Base* self = static_cast<Base*>(callback_data);
    
    self->query_buffer_.clear();
    for (int i = 0; i < argc; i++) {
        const char* colName = col_name[i] ? col_name[i] : "";
        const char* colValue = argv[i] ? argv[i] : "NULL";
        self->query_buffer_[colName] = colValue;
    }
    self->query_.emplace_back(std::move(self->query_buffer_));
    return 0;
}


// Función de ayuda para escapar comillas simples en SQL
std::string Base::Escape(const std::string& s) {
    std::string result;
    result.reserve(s.length());
    for (char c : s) {
        if (c == '\'') {
            result += "''"; // En SQL, una comilla simple se escapa duplicándola
        } else {
            result += c;
        }
    }
    return result;
}
