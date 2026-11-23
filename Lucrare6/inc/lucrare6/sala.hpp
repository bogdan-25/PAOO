#pragma once
#include <string>

struct Sala {
    std::string nume;
    bool ocupata = false;
};

void ocupa(Sala* sala);
void elibereaza(Sala* sala);
