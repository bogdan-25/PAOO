#pragma once

namespace magazin {

class IReducibil {
public:
    virtual void aplicaReducere(int procent) = 0;
    virtual ~IReducibil() {}
};

}
