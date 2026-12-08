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
    inc/tema3/articol.hpp
    inc/tema3/cos.hpp
    inc/tema3/iplata.hpp
    inc/tema3/irambursabil.hpp
    inc/tema3/metoda_plata.hpp
    inc/tema3/card.hpp
    inc/tema3/numerar.hpp
    inc/tema3/monede.hpp
    src/pret.cpp
    src/articol.cpp
    src/cos.cpp
    src/metoda_plata.cpp
    src/card.cpp
    src/numerar.cpp
    src/monede.cpp
    src/main.cpp
)
