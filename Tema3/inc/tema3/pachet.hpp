#pragma once
#include <tema3/produs.hpp>
#include <tema3/pret.hpp>
#include <cstddef>
#include <initializer_list>
#include <ostream>
#include <string>

namespace magazin {

class Pachet : public Produs {
private:
    Pret* preturi;
    std::size_t numar;

public:
    explicit Pachet(const std::string& eticheta);
    Pachet(const std::string& eticheta, std::initializer_list<Pret> continut);
    Pachet(const Pachet& other);
    Pachet(Pachet&& other) noexcept;
    ~Pachet() override;

    Pachet& operator=(const Pachet& rhs);
    Pachet& operator=(Pachet&& rhs) noexcept;

    Pret pret() const override;
    std::string nume() const override;
    void aplicaReducere(int procent) override;

    Pachet& operator+=(const Pret& p);
    Pret& operator[](std::size_t index);
    const Pret& operator[](std::size_t index) const;
    bool operator==(const Pachet& other) const;
    bool operator!=(const Pachet& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Pachet& p);
};

}
