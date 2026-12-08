#pragma once
#include <ostream>

namespace magazin {

class Pret {
private:
    long total;

public:
    explicit Pret(long lei = 0, long bani = 0);

    long totalBani() const;

    Pret operator+(const Pret& p) const;
    Pret operator-(const Pret& p) const;
    Pret operator*(int cantitate) const;
    Pret& operator+=(const Pret& p);
    Pret& operator-=(const Pret& p);
    bool operator==(const Pret& p) const;
    bool operator!=(const Pret& p) const;
    bool operator<(const Pret& p) const;

    friend Pret operator*(int cantitate, const Pret& p);
    friend std::ostream& operator<<(std::ostream& os, const Pret& p);
};

}
