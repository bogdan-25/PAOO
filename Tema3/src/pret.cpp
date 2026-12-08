#include <tema3/pret.hpp>

namespace magazin {

Pret::Pret(long lei, long bani) : total(lei * 100 + bani) {}

long Pret::totalBani() const {
    return total;
}

Pret Pret::operator+(const Pret& p) const {
    return Pret(0, total + p.total);
}

Pret Pret::operator-(const Pret& p) const {
    return Pret(0, total - p.total);
}

Pret Pret::operator*(int cantitate) const {
    return Pret(0, total * cantitate);
}

Pret& Pret::operator+=(const Pret& p) {
    total += p.total;
    return *this;
}

Pret& Pret::operator-=(const Pret& p) {
    total -= p.total;
    return *this;
}

bool Pret::operator==(const Pret& p) const {
    return total == p.total;
}

bool Pret::operator!=(const Pret& p) const {
    return !(*this == p);
}

bool Pret::operator<(const Pret& p) const {
    return total < p.total;
}

Pret operator*(int cantitate, const Pret& p) {
    return Pret(0, cantitate * p.total);
}

std::ostream& operator<<(std::ostream& os, const Pret& p) {
    long valoare = p.total < 0 ? -p.total : p.total;
    long bani = valoare % 100;
    return os << (p.total < 0 ? "-" : "") << valoare / 100 << '.'
              << (bani < 10 ? "0" : "") << bani << " lei";
}

}
