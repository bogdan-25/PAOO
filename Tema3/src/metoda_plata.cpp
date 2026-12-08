#include <tema3/metoda_plata.hpp>
#include <iostream>

namespace magazin {

MetodaPlata::MetodaPlata(const std::string& titular, const Pret& sold)
    : titular(titular), sold(sold) {}

MetodaPlata::~MetodaPlata() {
    std::cout << "  [~MetodaPlata] " << titular << '\n';
}

void MetodaPlata::ramburseaza(const Pret& suma) {
    sold += suma;
    std::cout << "  " << nume() << " " << titular << ": rambursat " << suma << ", sold " << sold << '\n';
}

void MetodaPlata::afiseaza() const {
    std::cout << "  " << nume() << " " << titular << ": sold " << sold << '\n';
}

}
