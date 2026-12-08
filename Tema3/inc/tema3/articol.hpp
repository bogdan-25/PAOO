#pragma once
#include <tema3/pret.hpp>
#include <ostream>
#include <string>

namespace magazin {

struct Articol {
    std::string nume;
    Pret pret;
};

bool operator==(const Articol& a, const Articol& b);
std::ostream& operator<<(std::ostream& os, const Articol& a);

}
