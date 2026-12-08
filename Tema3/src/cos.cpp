#include <tema3/cos.hpp>
#include <algorithm>
#include <iostream>

namespace magazin {

static Articol* copiaza(const Articol* sursa, std::size_t numar) {
    if (numar == 0) return nullptr;
    Articol* copie = new Articol[numar];
    std::copy(sursa, sursa + numar, copie);
    return copie;
}

Cos::Cos() : articole(nullptr), numar(0) {}

Cos::Cos(const Cos& other) : articole(copiaza(other.articole, other.numar)), numar(other.numar) {
    std::cout << "  [Cos] copy ctor (" << numar << " articole)\n";
}

Cos::Cos(Cos&& other) noexcept : articole(other.articole), numar(other.numar) {
    other.articole = nullptr;
    other.numar = 0;
    std::cout << "  [Cos] move ctor (preia " << numar << " articole)\n";
}

Cos::~Cos() {
    std::cout << "  [~Cos] elibereaza " << numar << " articole\n";
    delete[] articole;
}

Cos& Cos::operator=(const Cos& rhs) {
    std::cout << "  [Cos] copy operator= (copiere profunda, " << rhs.numar << " articole)\n";
    Articol* noi = copiaza(rhs.articole, rhs.numar);
    delete[] articole;
    articole = noi;
    numar = rhs.numar;
    return *this;
}

Cos& Cos::operator=(Cos&& rhs) noexcept {
    std::cout << "  [Cos] move operator= (preia " << rhs.numar << " articole)\n";
    if (this != &rhs) {
        delete[] articole;
        articole = rhs.articole;
        numar = rhs.numar;
        rhs.articole = nullptr;
        rhs.numar = 0;
    }
    return *this;
}

Cos& Cos::operator+=(const Articol& articol) {
    Articol* noi = new Articol[numar + 1];
    std::copy(articole, articole + numar, noi);
    noi[numar] = articol;
    delete[] articole;
    articole = noi;
    ++numar;
    return *this;
}

Articol& Cos::operator[](std::size_t index) {
    return articole[index];
}

const Articol& Cos::operator[](std::size_t index) const {
    return articole[index];
}

bool Cos::operator==(const Cos& other) const {
    return numar == other.numar && std::equal(articole, articole + numar, other.articole);
}

bool Cos::operator!=(const Cos& other) const {
    return !(*this == other);
}

Pret Cos::total() const {
    Pret suma;
    for (std::size_t i = 0; i < numar; ++i) suma += articole[i].pret;
    return suma;
}

std::ostream& operator<<(std::ostream& os, const Cos& cos) {
    os << '{';
    for (std::size_t i = 0; i < cos.numar; ++i) os << (i ? ", " : "") << cos.articole[i];
    return os << "} total " << cos.total();
}

}
