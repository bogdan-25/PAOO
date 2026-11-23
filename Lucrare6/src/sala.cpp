#include <lucrare6/sala.hpp>
#include <iostream>

void ocupa(Sala* sala) {
    sala->ocupata = true;
    std::cout << "  [Sala " << sala->nume << "] ocupata\n";
}

void elibereaza(Sala* sala) {
    if (!sala->ocupata) {
        std::cout << "  [Sala " << sala->nume << "] EROARE: eliberata a doua oara\n";
        return;
    }
    sala->ocupata = false;
    std::cout << "  [Sala " << sala->nume << "] eliberata\n";
}
