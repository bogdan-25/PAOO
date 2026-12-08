#include <tema3/pachet.hpp>
#include <algorithm>
#include <iostream>
#include <utility>

namespace magazin {

Pachet::Pachet(const std::string& eticheta) : Produs(eticheta), preturi(nullptr), numar(0) {}

Pachet::Pachet(const std::string& eticheta, std::initializer_list<Pret> continut)
    : Produs(eticheta), preturi(new Pret[continut.size()]), numar(continut.size()) {
    std::copy(continut.begin(), continut.end(), preturi);
}

Pachet::Pachet(const Pachet& other)
    : Produs(other), preturi(other.numar ? new Pret[other.numar] : nullptr), numar(other.numar) {
    std::copy(other.preturi, other.preturi + numar, preturi);
    std::cout << "  [Pachet] copy ctor ('" << eticheta << "', " << numar << " produse)\n";
}

Pachet::Pachet(Pachet&& other) noexcept
    : Produs(std::move(other)), preturi(other.preturi), numar(other.numar) {
    other.preturi = nullptr;
    other.numar = 0;
    std::cout << "  [Pachet] move ctor (preia " << numar << " produse)\n";
}

Pachet::~Pachet() {
    std::cout << "  [~Pachet] '" << eticheta << "' elibereaza " << numar << " produse\n";
    delete[] preturi;
}

Pachet& Pachet::operator=(const Pachet& rhs) {
    std::cout << "  [Pachet] copy operator= (copiere profunda, " << rhs.numar << " produse)\n";
    Pret* noi = rhs.numar ? new Pret[rhs.numar] : nullptr;
    std::copy(rhs.preturi, rhs.preturi + rhs.numar, noi);
    Produs::operator=(rhs);
    delete[] preturi;
    preturi = noi;
    numar = rhs.numar;
    return *this;
}

Pachet& Pachet::operator=(Pachet&& rhs) noexcept {
    std::cout << "  [Pachet] move operator= (preia " << rhs.numar << " produse)\n";
    if (this != &rhs) {
        delete[] preturi;
        preturi = rhs.preturi;
        numar = rhs.numar;
        rhs.preturi = nullptr;
        rhs.numar = 0;
        Produs::operator=(std::move(rhs));
    }
    return *this;
}

Pret Pachet::pret() const {
    Pret suma;
    for (std::size_t i = 0; i < numar; ++i) suma += preturi[i];
    return suma;
}

std::string Pachet::nume() const {
    if (numar == 0) return "Pachet gol";
    return "Pachet cu " + std::to_string(numar) + " produse";
}

void Pachet::aplicaReducere(int procent) {
    for (std::size_t i = 0; i < numar; ++i) {
        preturi[i] = Pret(0, preturi[i].totalBani() * (100 - procent) / 100);
    }
}

Pachet& Pachet::operator+=(const Pret& p) {
    Pret* noi = new Pret[numar + 1];
    std::copy(preturi, preturi + numar, noi);
    noi[numar] = p;
    delete[] preturi;
    preturi = noi;
    ++numar;
    return *this;
}

Pret& Pachet::operator[](std::size_t index) {
    return preturi[index];
}

const Pret& Pachet::operator[](std::size_t index) const {
    return preturi[index];
}

bool Pachet::operator==(const Pachet& other) const {
    return numar == other.numar && std::equal(preturi, preturi + numar, other.preturi);
}

bool Pachet::operator!=(const Pachet& other) const {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const Pachet& p) {
    os << p.nume() << " '" << p.eticheta << "' {";
    for (std::size_t i = 0; i < p.numar; ++i) os << (i ? ", " : "") << p.preturi[i];
    return os << "} = " << p.pret();
}

}
