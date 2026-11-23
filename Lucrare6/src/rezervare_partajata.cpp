#include <lucrare6/rezervare_partajata.hpp>

RezervarePartajata::RezervarePartajata(Sala* sala) : sala(sala, elibereaza) {
    ocupa(this->sala.get());
}

long RezervarePartajata::participanti() const {
    return sala.use_count();
}
