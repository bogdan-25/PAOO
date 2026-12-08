#pragma once
#include <tema3/articol.hpp>
#include <tema3/pret.hpp>
#include <cstddef>
#include <ostream>

namespace magazin {

class Cos {
private:
    Articol* articole;
    std::size_t numar;

public:
    Cos();
    Cos(const Cos& other);
    Cos(Cos&& other) noexcept;
    ~Cos();

    Cos& operator=(const Cos& rhs);
    Cos& operator=(Cos&& rhs) noexcept;

    Cos& operator+=(const Articol& articol);
    Articol& operator[](std::size_t index);
    const Articol& operator[](std::size_t index) const;
    bool operator==(const Cos& other) const;
    bool operator!=(const Cos& other) const;

    Pret total() const;

    friend std::ostream& operator<<(std::ostream& os, const Cos& cos);
};

}
