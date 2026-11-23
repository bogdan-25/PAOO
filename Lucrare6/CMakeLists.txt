cmake_minimum_required(VERSION 3.10)
project(lucrare6)
include_directories(inc)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(COPIERE_IMPLICITA "" OFF)
option(INCEARCA_COPIERE "" OFF)
foreach(opt COPIERE_IMPLICITA INCEARCA_COPIERE)
    if(${opt})
        add_definitions(-D${opt})
    endif()
endforeach()

add_executable(${PROJECT_NAME}
    inc/lucrare6/conexiune.hpp
    inc/lucrare6/sala.hpp
    inc/lucrare6/rezervare.hpp
    inc/lucrare6/rezervare_partajata.hpp
    src/conexiune.cpp
    src/sala.cpp
    src/rezervare.cpp
    src/rezervare_partajata.cpp
    src/main.cpp
)
