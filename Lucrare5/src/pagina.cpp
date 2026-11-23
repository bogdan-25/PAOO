#include <lucrare5/pagina.hpp>
#include <iostream>

Pagina::Pagina(const std::string& text) : text(text) {
    std::cout << "  [Pagina " << this->text << "] ctor\n";
}

Pagina::Pagina(const Pagina& other) : text(other.text) {
    std::cout << "  [Pagina " << text << "] copiere\n";
}

Pagina::~Pagina() {
    std::cout << "  [Pagina " << text << "] dtor\n";
    text = "<stearsa>";
}

const std::string& Pagina::continut() const {
    return text;
}
