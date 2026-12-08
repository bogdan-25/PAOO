#include <tema3/monede.hpp>
#include <iomanip>
#include <sstream>

namespace magazin {

static std::string scrie(long bani, const char* moneda) {
    std::ostringstream os;
    if (bani < 0) {
        os << '-';
        bani = -bani;
    }
    os << bani / 100 << ',' << std::setw(2) << std::setfill('0') << bani % 100 << ' ' << moneda;
    return os.str();
}

namespace ro {
std::string formateaza(const Pret& p) {
    return scrie(p.totalBani(), "lei");
}
}

namespace eu {
std::string formateaza(const Pret& p) {
    return scrie((p.totalBani() * 100 + 248) / 497, "EUR");
}
}

}
