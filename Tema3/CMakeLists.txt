cmake_minimum_required(VERSION 3.10)
project(tema3)
include_directories(inc)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT MSVC)
    add_compile_options(-Wall)
endif()

add_executable(${PROJECT_NAME}
    inc/tema3/pret.hpp
    inc/tema3/monede.hpp
    inc/tema3/iarticol.hpp
    inc/tema3/ireducibil.hpp
    inc/tema3/produs.hpp
    inc/tema3/vrac.hpp
    inc/tema3/pachet.hpp
    src/pret.cpp
    src/monede.cpp
    src/produs.cpp
    src/vrac.cpp
    src/pachet.cpp
    src/main.cpp
)
