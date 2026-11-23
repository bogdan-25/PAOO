#include <lucrare6/conexiune.hpp>
#include <iostream>

Conexiune::Conexiune(const std::string& server) : server(server) {
    std::cout << "  [Conexiune " << this->server << "] deschisa\n";
}

Conexiune::~Conexiune() {
    std::cout << "  [Conexiune " << server << "] inchisa\n";
}

void Conexiune::afiseaza() const {
    std::cout << "Conexiune la " << server << '\n';
}

Conexiune* deschideConexiune(const std::string& server) {
    return new Conexiune(server);
}
