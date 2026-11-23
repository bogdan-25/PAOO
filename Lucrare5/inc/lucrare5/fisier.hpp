#pragma once
#include <string>

class Fisier {
private:
    std::string nume;

public:
    Fisier();
    explicit Fisier(const std::string& nume);
    Fisier(const Fisier& rhs);
    Fisier& operator=(const Fisier& rhs);
    void afiseaza() const;
};

class FisierCriptat : public Fisier {
private:
    int cheie;

public:
    FisierCriptat(const std::string& nume, int cheie);
    FisierCriptat(const FisierCriptat& rhs);
    FisierCriptat& operator=(const FisierCriptat& rhs);
    void afiseaza() const;
};
