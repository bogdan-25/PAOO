#pragma once
#include <tema3/pret.hpp>

namespace magazin {

class IRambursabil {
public:
    virtual void ramburseaza(const Pret& suma) = 0;
    virtual ~IRambursabil() {}
};

}
