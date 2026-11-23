cmake_minimum_required(VERSION 3.10)
project(lucrare5)
include_directories(inc)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(RETURNEAZA_COPIE "" OFF)
option(ATRIBUIRE_NAIVA "" OFF)
option(UITA_BAZA "" OFF)
foreach(opt RETURNEAZA_COPIE ATRIBUIRE_NAIVA UITA_BAZA)
    if(${opt})
        add_definitions(-D${opt})
    endif()
endforeach()

add_executable(${PROJECT_NAME}
    inc/lucrare5/pagina.hpp
    inc/lucrare5/document.hpp
    inc/lucrare5/fisier.hpp
    src/pagina.cpp
    src/document.cpp
    src/fisier.cpp
    src/main.cpp
)
