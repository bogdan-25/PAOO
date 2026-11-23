#pragma once
#include <lucrare6/sala.hpp>

class Rezervare {
private:
    Sala* sala;

public:
    explicit Rezervare(Sala* sala);
    ~Rezervare();

#ifndef COPIERE_IMPLICITA
    Rezervare(const Rezervare&) = delete;
    Rezervare& operator=(const Rezervare&) = delete;
#endif
};
