#include <tema3/vrac.hpp>
#include <iostream>

namespace magazin {

ProdusVrac::ProdusVrac(const std::string& eticheta, const Pret& pretPeKg, int grame)
    : Produs(eticheta), pretPeKg(pretPeKg), grame(grame) {}

ProdusVrac::~ProdusVrac() {
    std::cout << "  [~ProdusVrac] '" << eticheta << "'\n";
}

Pret ProdusVrac::pret() const {
    return Pret(0, pretPeKg.totalBani() * grame / 1000);
}

std::string ProdusVrac::nume() const {
    return "Produs vrac";
}

void ProdusVrac::aplicaReducere(int procent) {
    pretPeKg = Pret(0, pretPeKg.totalBani() * (100 - procent) / 100);
}

void ProdusVrac::afiseaza() const {
    Produs::afiseaza();
    std::cout << "  [ProdusVrac::afiseaza] " << grame << " g x " << pretPeKg << "/kg\n";
}

}
