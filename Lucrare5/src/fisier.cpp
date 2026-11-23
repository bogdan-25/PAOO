#include <lucrare5/fisier.hpp>
#include <iostream>

Fisier::Fisier() : nume("fara nume") {
    std::cout << "  [Fisier] ctor implicit\n";
}

Fisier::Fisier(const std::string& nume) : nume(nume) {}

Fisier::Fisier(const Fisier& rhs) : nume(rhs.nume) {
    std::cout << "  [Fisier] copy ctor\n";
}

Fisier& Fisier::operator=(const Fisier& rhs) {
    std::cout << "  [Fisier] operator=\n";
    nume = rhs.nume;
    return *this;
}

void Fisier::afiseaza() const {
    std::cout << nume;
}

FisierCriptat::FisierCriptat(const std::string& nume, int cheie)
    : Fisier(nume), cheie(cheie) {}

#ifdef UITA_BAZA
FisierCriptat::FisierCriptat(const FisierCriptat& rhs)
    : cheie(rhs.cheie) {}

FisierCriptat& FisierCriptat::operator=(const FisierCriptat& rhs) {
    cheie = rhs.cheie;
    return *this;
}
#else
FisierCriptat::FisierCriptat(const FisierCriptat& rhs)
    : Fisier(rhs), cheie(rhs.cheie) {}

FisierCriptat& FisierCriptat::operator=(const FisierCriptat& rhs) {
    Fisier::operator=(rhs);
    cheie = rhs.cheie;
    return *this;
}
#endif

void FisierCriptat::afiseaza() const {
    std::cout << "FisierCriptat ";
    Fisier::afiseaza();
    std::cout << ", cheie " << cheie << '\n';
}
