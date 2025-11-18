// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#pragma once
#include <sstream> 
#include <unordered_map> 
#include <stdexcept> 
#include <filesystem>
#include <vector>
#include <string>

#include "Base.hpp"

// La clase Data ahora solo se encarga de las operaciones CRUD de los datos
class Data {
public:
    // El constructor ahora recibe una referencia a Base
    explicit Data(Base& database);
    ~Data() = default;

public:
    void CreateTable(const std::string& table, const std::string& id,
        const std::string& columns);
    std::vector<std::unordered_map<std::string, std::string>> ReadTable(
        const std::string& table);
    std::vector<std::string> ReadColumn(const std::string& column, const std::string& table,
        const std::string& order = "");
    std::vector<std::string> ReadFilteredColumn(const std::string& column,
        const std::string& table, const std::string& filter = "", const std::string& seeking = "", const std::string& order = "");
    std::vector<std::string> ReadFilteredValue(const std::string& column,
        const std::string& table, const std::string& filter, const std::string& seeking, const std::string& second_filter, const std::string& second_seeking);
    std::vector<std::string> ReadValues(const std::string& column_id,
        const std::string& column, const std::string& table, const std::string& looking);
    void UpdateValue(const std::string& table, const std::string& column,
        const std::string& value, const std::string& code, const std::string& id);
    void DeleteId(const std::string& table, const std::string& code, const std::string& id);
    void InsertValues(const std::string& table, const std::string& columns_id,
        const std::vector<std::string>& row_values);
    int CountValue(const std::string& value, const std::string& column,
        const std::string& table, const std::string& looking);
        
private:
    // Ya no es estática, es una referencia al objeto Base creado en main
    Base& base_s_;
};
