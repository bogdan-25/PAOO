#pragma once
#include <tema3/metoda_plata.hpp>
#include <tema3/pret.hpp>
#include <string>

namespace magazin {

class Card : public MetodaPlata {
private:
    Pret descoperit;

public:
    Card(const std::string& titular, const Pret& sold, const Pret& descoperit);
    ~Card() override;

    bool plateste(const Pret& suma) override;
    std::string nume() const override;
    void afiseaza() const override;
};

}
