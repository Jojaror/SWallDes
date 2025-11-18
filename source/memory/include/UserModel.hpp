// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */


#pragma once
#include <string>
#include <optional>
#include "Base.hpp"

class Base; 

struct User {
    long long uid;
    std::string username;
    std::string email;
};

class UserModel {
public:
    explicit UserModel(Base& database);
    std::optional<User> Get(long long user_id);
private:
    Base& db_;
};
