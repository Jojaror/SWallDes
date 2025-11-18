// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */



#include "OpenSees.hpp"

bool OpenSees::executeOpenSees(const std::string& ruta_opensees_exe, const std::string& ruta_script_tcl) {
  STARTUPINFOA si;
  PROCESS_INFORMATION pi;
  ZeroMemory(&si, sizeof(si));
  si.cb = sizeof(si);
  ZeroMemory(&pi, sizeof(pi));
  // Construye la línea de comandos: "C:\path\to\OpenSees.exe mi_script.tcl"
  // Es MUY importante que la ruta al ejecutable esté entre comillas si contiene espacios.
  std::string command_line = "\"" + ruta_opensees_exe + "\" " + ruta_script_tcl;
  char* cmd_line_cstr = &command_line[0];
  if (!CreateProcessA(NULL,       // Nombre de la aplicación (usamos la línea de comandos)
                      cmd_line_cstr, // Línea de comandos completa
                      NULL,       // Atributos de seguridad del proceso
                      NULL,       // Atributos de seguridad del hilo
                      FALSE,      // Herencia de handles
                      0,          // Banderas de creación (0 para default)
                      NULL,       // Usar el entorno del padre
                      NULL,       // Usar el directorio actual del padre
                      &si,        // Puntero a la estructura STARTUPINFO
                      &pi))       // Puntero a la estructura PROCESS_INFORMATION
  {
    std::cerr << "Error en CreateProcess(): " << GetLastError() << std::endl;
    return false;
  }
  WaitForSingleObject(pi.hProcess, INFINITE);
  CloseHandle(pi.hProcess);
  CloseHandle(pi.hThread);
  std::cout << "El proceso de OpenSees ha terminado." << std::endl;
  return true;
}

void OpenSees::readResults() {
  std::ifstream archivo_resultados("desplazamientos.out");
  if (!archivo_resultados.is_open()) {
    std::cerr << "Error: No se pudo abrir el archivo de resultados 'desplazamientos.out'." << std::endl;
    return;
  }
  std::cout << "Leyendo resultados..." << std::endl;
  std::string linea;
  // Lee el archivo línea por línea
  while (std::getline(archivo_resultados, linea)) {
    // En una app real, aquí harías un parsing más robusto
    std::cout << "Linea leida: " << linea << std::endl;
  }
  archivo_resultados.close();
}
