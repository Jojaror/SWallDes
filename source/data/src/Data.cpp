// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include "Data.hpp"
#include <iostream>

// El constructor inicializa la referencia a Base, que se le pasa desde main.
Data::Data(Base& database) : base_s_(database) {}

void Data::CreateTable(const std::string& table, const std::string& id,
    const std::string& columns) {

    std::stringstream statement;
    statement << "CREATE TABLE " << table << "(" << id << columns << ");";
    base_s_.ExecuteStatement(statement.str());
}

void Data::InsertValues(const std::string& table, const std::string& columns_id,
    const std::vector<std::string>& row_values) {

    std::stringstream statement;
    for (const auto& value : row_values) {
        statement << "INSERT INTO " << table << columns_id << " VALUES " << value << ";";
    }
    base_s_.ExecuteStatement(statement.str());
}

void Data::UpdateValue(const std::string& table, const std::string& column,
    const std::string& value, const std::string& code, const std::string& id) {

    std::stringstream statement;
    statement << "UPDATE " << table << " SET " << column << " = '" << value << "' WHERE " << code << " = '" << id << "';";
    base_s_.ExecuteStatement(statement.str());
}

void Data::DeleteId(const std::string& table, const std::string& code,
    const std::string& id) {

    std::stringstream statement;
    statement << "DELETE FROM " << table << " WHERE " << code << " = '" << id << "';";
    base_s_.ExecuteStatement(statement.str());
}

std::vector<std::unordered_map<std::string, std::string>> Data::ReadTable(
    const std::string& table) {

    std::stringstream statement;
    statement << "SELECT * FROM " << table;
    base_s_.ExecuteStatement(statement.str());
    return base_s_.GetQuery();
}

std::vector<std::string> Data::ReadColumn(const std::string& column,
    const std::string& table, const std::string& order) {

    std::vector<std::string> values_vector;
    std::stringstream statement;
    statement << "SELECT " << column << " FROM " << table;
    if (!order.empty()) { statement << " ORDER BY " << order; }
    base_s_.ExecuteStatement(statement.str());
    values_vector.reserve(base_s_.GetQuery().size());
    for (const auto& row : base_s_.GetQuery()) {
        values_vector.emplace_back(row.at(column));
    }
    return values_vector;
}

std::vector<std::string> Data::ReadFilteredColumn(const std::string& column,
    const std::string& table, const std::string& filter, const std::string& seeking,
    const std::string& order) {

    std::vector<std::string> values_vector;
    std::stringstream statement;
    statement << "SELECT " << column << " FROM " << table;
    if (!filter.empty() && !seeking.empty()) {
        statement << " WHERE " << filter << " = '" << seeking << "'";
    }
    if (!order.empty()) {
        statement << " ORDER BY " << order << ";";
    }
    else {
        statement << ";";
    }
    base_s_.ExecuteStatement(statement.str());
    values_vector.reserve(base_s_.GetQuery().size());
    for (const auto& row : base_s_.GetQuery()) {
        if (row.find(column) != row.end()) {
            values_vector.emplace_back(row.at(column));
        }
        else {
            throw std::runtime_error("Query error: Column doesn't exist.");
        }
    }
    return values_vector;
}

std::vector<std::string> Data::ReadFilteredValue(const std::string& column,
    const std::string& table, const std::string& filter, const std::string& seeking,
    const std::string& second_filter, const std::string& second_seeking) {

    std::vector<std::string> values_vector;
    std::stringstream statement;
    statement << "SELECT " << column << " FROM " << table;
    if (!filter.empty() && !seeking.empty()) {
        statement << " WHERE " << filter << " = '" << seeking << "'";
        if (!second_filter.empty() && !second_seeking.empty()) {
            statement << " AND " << second_filter << " = '" << second_seeking << "'";
        }
    }
    base_s_.ExecuteStatement(statement.str());
    values_vector.reserve(base_s_.GetQuery().size());
    for (const auto& row : base_s_.GetQuery()) {
        if (row.find(column) != row.end()) {
            values_vector.emplace_back(row.at(column));
        }
        else {
            throw std::runtime_error("Query error: Column doesn't exist.");
        }
    }
    return values_vector;
}

std::vector<std::string> Data::ReadValues(const std::string& column_id,
    const std::string& column, const std::string& table, const std::string& looking) {

    std::vector<std::string> value_item;
    std::stringstream statement;
    statement << "SELECT " << column << " FROM " << table << " WHERE " << looking << " = '" << column_id << "';";
    base_s_.ExecuteStatement(statement.str());
    const auto query_result = base_s_.GetQuery();
    value_item.reserve(query_result.size());
    for (const auto& row : query_result) {
        if (row.find(column) != row.end()) {
            value_item.emplace_back(row.at(column));
        }
        else {
            throw std::runtime_error("Query error: Column doesn't exist.");
        }
    }
    return value_item;
}

int Data::CountValue(const std::string& value, const std::string& column,
    const std::string& table, const std::string& looking) {

    std::stringstream statement;
    statement << "SELECT COUNT(" << column << ") AS COUNT FROM " << table << " WHERE " << looking << " = '" << value << "';";
    base_s_.ExecuteStatement(statement.str());
    return std::stoi(base_s_.GetQuery().at(0)["COUNT"]);
}
