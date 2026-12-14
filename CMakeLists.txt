cmake_minimum_required(VERSION 3.16)
project(SpielStein LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(cmake/CPM.cmake)

CPMAddPackage(
  NAME drogon
  VERSION 1.9.13
  GITHUB_REPOSITORY drogonframework/drogon
  GIT_TAG v1.9.13
)

find_package(Drogon CONFIG REQUIRED)

add_library(task_core STATIC
    backend/src/services/TaskService.cpp
)
target_include_directories(task_core PUBLIC backend/src)

# HTTP server.
add_executable(spielstein
    backend/src/main.cpp
    backend/src/controllers/TaskController.cpp
)
target_link_libraries(spielstein PRIVATE task_core Drogon::Drogon)
