#pragma once
#include <tema3/metoda_plata.hpp>
#include <tema3/pret.hpp>
#include <string>

namespace magazin {

class Numerar : public MetodaPlata {
public:
    Numerar(const std::string& titular, const Pret& sold);
    ~Numerar() override;

    bool plateste(const Pret& suma) override;
    std::string nume() const override;
};

}
