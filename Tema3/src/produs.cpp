#include <tema3/produs.hpp>
#include <tema3/monede.hpp>
#include <iostream>

namespace magazin {

Produs::Produs(const std::string& eticheta) : eticheta(eticheta) {}

void Produs::afiseaza() const {
    std::cout << "  [Produs::afiseaza] " << nume() << " '" << eticheta << "': "
              << ro::formateaza(pret()) << " / " << eu::formateaza(pret()) << '\n';
}

}
