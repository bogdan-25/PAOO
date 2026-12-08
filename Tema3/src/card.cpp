#include <tema3/card.hpp>
#include <iostream>

namespace magazin {

Card::Card(const std::string& titular, const Pret& sold, const Pret& descoperit)
    : MetodaPlata(titular, sold), descoperit(descoperit) {}

Card::~Card() {
    std::cout << "  [~Card] " << titular << '\n';
}

bool Card::plateste(const Pret& suma) {
    if (sold + descoperit < suma) {
        std::cout << "  Card " << titular << ": refuzat " << suma << '\n';
        return false;
    }
    sold -= suma;
    std::cout << "  Card " << titular << ": platit " << suma << ", sold " << sold << '\n';
    return true;
}

std::string Card::nume() const {
    return "Card";
}

void Card::afiseaza() const {
    MetodaPlata::afiseaza();
    std::cout << "    descoperit permis " << descoperit << '\n';
}

}
