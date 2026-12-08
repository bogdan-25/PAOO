#include <tema3/articol.hpp>

namespace magazin {

bool operator==(const Articol& a, const Articol& b) {
    return a.nume == b.nume && a.pret == b.pret;
}

std::ostream& operator<<(std::ostream& os, const Articol& a) {
    return os << a.nume << ' ' << a.pret;
}

}
