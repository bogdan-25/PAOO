#pragma once
#include <tema3/produs.hpp>
#include <tema3/pret.hpp>
#include <string>

namespace magazin {

class ProdusVrac : public Produs {
private:
    Pret pretPeKg;
    int grame;

public:
    ProdusVrac(const std::string& eticheta, const Pret& pretPeKg, int grame);
    ~ProdusVrac() override;

    Pret pret() const override;
    std::string nume() const override;
    void aplicaReducere(int procent) override;
    void afiseaza() const override;
};

}
