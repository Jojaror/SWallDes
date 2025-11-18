# SWALLDARE software - Copyright (c) 2025 John J. Arroyo O. - MIT License.
# cmake -B build -S . -A x64
# cmake --build build

cmake_minimum_required(VERSION 3.21)

project(SWALLDARE CXX)

# SETTING
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# CONTENT
# GLFW 3.4
FetchContent_Declare(glfw
  GIT_REPOSITORY https://github.com/glfw/glfw.git
  GIT_TAG 3.4)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)

# GLEW 2.2.0
FetchContent_Declare(glew
  GIT_REPOSITORY https://github.com/Perlmint/glew-cmake.git
  GIT_TAG glew-cmake-2.2.0)
set(glew-cmake_BUILD_SHARED OFF CACHE BOOL "" FORCE)

# GLM 1.0.1
FetchContent_Declare(glm
  GIT_REPOSITORY https://github.com/g-truc/glm.git
  GIT_TAG 1.0.1)

# ImGui 1.92.3
FetchContent_Declare(imgui
  GIT_REPOSITORY https://github.com/ocornut/imgui.git
  GIT_TAG v1.92.3-docking)

# ImPlot 0.16
#FetchContent_Declare(implot
  #GIT_REPOSITORY https://github.com/epezent/implot.git
  #GIT_TAG v0.16)

# SQLite 3.46.1
set(SQLITE_SOURCES
  ${CMAKE_SOURCE_DIR}/vendor/sqlite/sqlite3.c
  #${CMAKE_SOURCE_DIR}/vendor/sqlite/shell.c
  )
add_library(sqlite3 STATIC ${SQLITE_SOURCES})
target_include_directories(sqlite3 PUBLIC ${CMAKE_SOURCE_DIR}/vendor/sqlite)

# FreeType 2.13.3
set(FREETYPE_INCLUDE_DIR "${CMAKE_SOURCE_DIR}/vendor/freetype/include")
set(FREETYPE_LIBRARY_DIR "${CMAKE_SOURCE_DIR}/vendor/freetype/lib")
include_directories(${FREETYPE_INCLUDE_DIR})
link_directories(${FREETYPE_LIBRARY_DIR})

# DOWNLOAD
FetchContent_MakeAvailable(glfw glew glm imgui) #implot

# SETUP
# ImGui setup
set(IMGUI_SOURCES
  ${imgui_SOURCE_DIR}/imgui.cpp
  ${imgui_SOURCE_DIR}/imgui_demo.cpp
  ${imgui_SOURCE_DIR}/imgui_draw.cpp
  ${imgui_SOURCE_DIR}/imgui_tables.cpp
  ${imgui_SOURCE_DIR}/imgui_widgets.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_glfw.cpp
  ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp)
add_library(imgui STATIC ${IMGUI_SOURCES})
target_include_directories(imgui PUBLIC 
  ${imgui_SOURCE_DIR} 
  ${imgui_SOURCE_DIR}/backends)
target_link_libraries(imgui PUBLIC glfw libglew_static)
target_compile_definitions(imgui PUBLIC IMGUI_IMPL_OPENGL_LOADER_GLEW)
target_compile_definitions(imgui PUBLIC IMGUI_ENABLE_DOCKING)

# ImPlot setup
#set(IMPLOT_SOURCES
  #${implot_SOURCE_DIR}/implot.cpp
  #${implot_SOURCE_DIR}/implot_items.cpp)
#add_library(implot STATIC ${IMPLOT_SOURCES})
#target_include_directories(implot PUBLIC 
  #${implot_SOURCE_DIR} 
  #${imgui_SOURCE_DIR})
#target_link_libraries(implot PUBLIC imgui)
#target_compile_definitions(implot PUBLIC IMGUI_DEFINE_MATH_OPERATORS)

# Inter-Procedural Optimization
include(CheckIPOSupported)
check_ipo_supported(RESULT ipo_supported OUTPUT output)
if(ipo_supported)
  set(CMAKE_INTERPROCEDURAL_OPTIMIZATION ON)
  set_target_properties(sqlite3 PROPERTIES INTERPROCEDURAL_OPTIMIZATION TRUE)
endif()

# SOURCES
set(APP_SOURCES
  source/app/src/MyApp.cpp
  source/app/src/MyGui.cpp
  source/app/src/Log.cpp
  )

set(DATA_SOURCES
  source/data/src/Data.cpp
  source/data/src/Base.cpp
  source/data/src/Schema.cpp
  )

set(MEMORY_SOURCES
  source/memory/src/ApplicationContext.cpp
  source/memory/src/SettingModel.cpp
  source/memory/src/CatalogModel.cpp
  source/memory/src/AppModels.cpp
  source/memory/src/UserModel.cpp
  source/memory/src/ProjectModel.cpp
  )

set(DEFINITION_SOURCES
  )

set(CANVA_SOURCES
  source/canva/src/Canva2D.cpp
  source/canva/src/Camera2D.cpp
  source/canva/src/Canva3D.cpp
  source/canva/src/Camera3D.cpp
  )

set(GRAPHIC_SOURCES
  source/graphic/src/BasicGraphic.cpp
  source/graphic/src/ModelGraphic.cpp
  )

set(RENDER_SOURCES
  source/render/src/Render2D.cpp
  source/render/src/Render3D.cpp
  source/render/src/Shader.cpp
  source/render/src/Texture.cpp
  source/render/src/RenderManager.cpp
  source/render/src/LineRenderer2D.cpp
  source/render/src/LineRenderer3D.cpp
  source/render/src/SolidRenderer2D.cpp
  source/render/src/SolidRenderer3D.cpp
  source/render/src/TextRenderer2D.cpp
  source/render/src/TextRenderer3D.cpp
  source/render/src/SpriteRenderer2D.cpp
  )

set(VIEWS_SOURCES
  source/views/src/MainView.cpp
  source/views/src/PlanView.cpp
  source/views/src/ModelView.cpp
  source/views/src/NewView.cpp
  )

set(WIDGETS_SOURCES
  source/widgets/src/MyButton.cpp
  source/widgets/src/MyChild.cpp
  source/widgets/src/MyTable.cpp
  source/widgets/src/MyInput.cpp
  )

set(COMMON_INCLUDE_DIRS
  ${CMAKE_SOURCE_DIR}/vendor/fa
  ${CMAKE_SOURCE_DIR}/vendor/stb
  ${glm_SOURCE_DIR}
  ${CMAKE_SOURCE_DIR}/source/app/include
  ${CMAKE_SOURCE_DIR}/source/data/include
  ${CMAKE_SOURCE_DIR}/source/memory/include
  ${CMAKE_SOURCE_DIR}/source/definition/include
  ${CMAKE_SOURCE_DIR}/source/canva/include
  ${CMAKE_SOURCE_DIR}/source/graphic/include
  ${CMAKE_SOURCE_DIR}/source/render/include
  ${CMAKE_SOURCE_DIR}/source/views/include
  ${CMAKE_SOURCE_DIR}/source/widgets/include
  )

set(EXECUTABLE_SOURCES
  Main.cpp
  ${APP_SOURCES}
  ${DATA_SOURCES}
  ${MEMORY_SOURCES}
  ${DEFINITION_SOURCES}
  ${CANVA_SOURCES}
  ${GRAPHIC_SOURCES}
  ${RENDER_SOURCES}
  ${VIEWS_SOURCES}
  ${WIDGETS_SOURCES}
  )

# EXECUTE
add_link_options(/NODEFAULTLIB:MSVCRT /NODEFAULTLIB:LIBCMT)
add_executable(${CMAKE_PROJECT_NAME} ${EXECUTABLE_SOURCES})
target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE ${COMMON_INCLUDE_DIRS})
target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE
  glfw libglew_static imgui sqlite3 ${FREETYPE_LIBRARY_DIR}/freetype.lib dwmapi) #implot
target_compile_definitions(${CMAKE_PROJECT_NAME} PRIVATE
  GLFW_INCLUDE_NONE GLEW_STATIC) #IMPLOT_ENABLE
target_compile_definitions(sqlite3 PUBLIC 
  SQLITE_THREADSAFE=1 SQLITE_OMIT_LOAD_EXTENSION=1 SQLITE_ENABLE_MATH_FUNCTIONS=1)
# Ignore PDB FreeType Warning
target_link_options(${CMAKE_PROJECT_NAME} PRIVATE /IGNORE:4099) 
