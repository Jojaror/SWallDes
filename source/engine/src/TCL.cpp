// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */



#include "TCL.hpp"

void TCL::crearScriptOpenSees() {
  std::string script_content = R"(
  # --- MI MODELO BÁSICO ---
  # Limpia el modelo anterior
  wipe

  # Crea el modelo
  model basic -ndm 2 -ndf 2

  # Define los nudos (nodeTag, x, y)
  node 1 0.0 0.0
  node 2 144.0 0.0
  node 3 168.0 120.0
  node 4 72.0 120.0

  # Define las restricciones (nodeTag, r1, r2)
  fix 1 1 1
  fix 2 1 1

  # Define los materiales
  uniaxialMaterial Elastic 1 3000

  # Define los elementos
  element truss 1 1 4 10.0 1
  element truss 2 2 3 5.0 1
  element truss 3 3 4 5.0 1

  # Define un patrón de cargas
  pattern Plain 1 "Linear" {
      # Cargas en los nudos (nodeTag, Fx, Fy)
      load 3 100 -50
  }

  # Define un recorder para guardar los desplazamientos en un archivo
  recorder Node -file desplazamientos.out -node 3 4 -dof 1 2 disp

  # Inicia el análisis
  system BandGeneral
  numberer RCM
  constraints Plain
  integrator LoadControl 1.0
  algorithm Linear
  analysis Static

  # Ejecuta un paso de análisis
  analyze 1

  puts "Análisis completado."
  )";

  std::ofstream archivo_script("resource/tcl/basic_model.tcl");
  if (archivo_script.is_open()) {
    archivo_script << script_content;
    archivo_script.close();
    std::cout << "Script 'basic_model.tcl' creado exitosamente." << std::endl;
  } else {
    std::cerr << "Error: No se pudo crear el archivo 'basic_model.tcl'." << std::endl;
  }
}
