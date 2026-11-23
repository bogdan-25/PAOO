#pragma once
#include <lucrare6/sala.hpp>
#include <memory>

class RezervarePartajata {
private:
    std::shared_ptr<Sala> sala;

public:
    explicit RezervarePartajata(Sala* sala);
    long participanti() const;
};
