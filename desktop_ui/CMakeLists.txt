cmake_minimum_required(VERSION 3.14)
project(CompilerUI LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS Widgets)
if(NOT Qt6_FOUND)
  message(FATAL_ERROR "Qt6 Widgets not found. Please install Qt6 and provide its path to CMake, for example: -DQt6_DIR=E:/Qt/6.10.0/msvc2022_64/lib/cmake/Qt6 or set CMAKE_PREFIX_PATH to your Qt installation folder.")
endif()
set(QT_LIBS Qt6::Widgets)

add_executable(compiler_ui WIN32
  main.cpp
  MainWindow.cpp
)

target_link_libraries(compiler_ui PRIVATE ${QT_LIBS})
target_include_directories(compiler_ui PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# After build: create desktop shortcut and launch the GUI
add_custom_command(TARGET compiler_ui POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E echo "Launching GUI..."
  COMMAND powershell -NoProfile -ExecutionPolicy Bypass -Command "$env:PATH='E:/Qt/6.10.0/msvc2022_64/bin;'+$env:PATH; Start-Process -FilePath '$<TARGET_FILE:compiler_ui>'"
  VERBATIM
)
