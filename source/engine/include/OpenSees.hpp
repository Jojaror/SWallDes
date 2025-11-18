// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */


#include <windows.h> // Necesario para CreateProcess
#include <string>
#include <iostream>
#include <vector>
#include <sstream>
#include <fstream>

class OpenSees {

public:
  bool executeOpenSees(const std::string& ruta_opensees_exe, const std::string& ruta_script_tcl);
  void readResults();
public:
  OpenSees() = default;
  ~OpenSees() = default;
};
