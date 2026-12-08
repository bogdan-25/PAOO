#pragma once
#include <tema3/iplata.hpp>
#include <tema3/irambursabil.hpp>
#include <tema3/pret.hpp>
#include <string>

namespace magazin {

class MetodaPlata : public IPlata, public IRambursabil {
protected:
    std::string titular;
    Pret sold;

public:
    MetodaPlata(const std::string& titular, const Pret& sold);
    ~MetodaPlata() override;

    void ramburseaza(const Pret& suma) override;
    virtual void afiseaza() const;
};

}
