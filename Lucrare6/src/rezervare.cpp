#include <lucrare6/rezervare.hpp>

Rezervare::Rezervare(Sala* sala) : sala(sala) {
    ocupa(this->sala);
}

Rezervare::~Rezervare() {
    elibereaza(sala);
}
