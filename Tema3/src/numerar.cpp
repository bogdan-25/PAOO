#include <tema3/numerar.hpp>
#include <iostream>

namespace magazin {

Numerar::Numerar(const std::string& titular, const Pret& sold) : MetodaPlata(titular, sold) {}

Numerar::~Numerar() {
    std::cout << "  [~Numerar] " << titular << '\n';
}

bool Numerar::plateste(const Pret& suma) {
    if (sold < suma) {
        std::cout << "  Numerar " << titular << ": refuzat " << suma << ", are doar " << sold << '\n';
        return false;
    }
    sold -= suma;
    std::cout << "  Numerar " << titular << ": platit " << suma << ", rest " << sold << '\n';
    return true;
}

std::string Numerar::nume() const {
    return "Numerar";
}

}
