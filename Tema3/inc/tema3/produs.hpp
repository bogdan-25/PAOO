#pragma once
#include <tema3/iarticol.hpp>
#include <tema3/ireducibil.hpp>
#include <string>

namespace magazin {

class Produs : public IArticol, public IReducibil {
protected:
    std::string eticheta;

public:
    explicit Produs(const std::string& eticheta);

    virtual void afiseaza() const;
};

}
