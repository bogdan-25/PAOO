#pragma once
#include <tema3/pret.hpp>
#include <string>

namespace magazin {

class IArticol {
public:
    virtual Pret pret() const = 0;
    virtual std::string nume() const = 0;
    virtual ~IArticol() {}
};

}
