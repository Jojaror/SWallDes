// -*- lsst-c++ -*-
/*
 * This file is part of SWALLDES software
 * Copyright (c) 2025 John J. Arroyo O. 
 * MIT License.
 */

#include <iostream>
#include <string>

#include "ApplicationContext.hpp"
#include "MyApp.hpp"
#include "Log.hpp"

static inline Log& log_s_ = Log::GetLog();

/* int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, 
    LPSTR lpCmdLine, int nCmdShow) {
    ...
} */

int main(int argc, char* argv[]) {
    
    ApplicationContext app_context;
    MyApp swalldare;
    try {
        app_context.Initialize();
    } catch (const std::exception& e) {
        log_s_.LogError("Application context couldn't initialize: " + std::string(e.what()));
        exit(EXIT_FAILURE);
    }
    swalldare.Run(app_context);
    log_s_.LogInfo("Application shutting down.");
    exit(EXIT_SUCCESS);
}
