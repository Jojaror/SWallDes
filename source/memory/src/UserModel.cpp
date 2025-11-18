// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */


#include "UserModel.hpp"
#include <sstream>

UserModel::UserModel(Base& database) : db_(database) {}
std::optional<User> UserModel::Get(long long user_id) {
    std::cout << "UserModel::Get(" << user_id << ") llamado. (Implementación de ejemplo)" << std::endl;
    return std::nullopt;
}
