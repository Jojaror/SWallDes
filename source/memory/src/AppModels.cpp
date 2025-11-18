// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */


#include "AppModels.hpp"
#include "Base.hpp"

// El constructor de AppModels inicializa cada modelo,
// pasándole la conexión a la base de datos.
AppModels::AppModels(Base& database)
    : projects(database)
    , users(database)
    //, grids(database)
{}
