#pragma once
#include <tema3/pret.hpp>
#include <string>

namespace magazin {

class IPlata {
public:
    virtual bool plateste(const Pret& suma) = 0;
    virtual std::string nume() const = 0;
    virtual ~IPlata() {}
};

}
