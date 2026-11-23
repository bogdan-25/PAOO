#include <lucrare5/document.hpp>
#include <iostream>

Document::Document(const std::string& text) : pagina(new Pagina(text)) {}

Document::Document(const Document& other) : pagina(new Pagina(*other.pagina)) {}

Document::~Document() {
    delete pagina;
}

Document& Document::operator=(const Document& rhs) {
#ifdef ATRIBUIRE_NAIVA
    delete pagina;
    pagina = new Pagina(*rhs.pagina);
#else
    Pagina* veche = pagina;
    pagina = new Pagina(*rhs.pagina);
    delete veche;
#endif
    return *this;
}

#ifdef RETURNEAZA_COPIE
Document Document::operator+=(const Document& rhs) {
#else
Document& Document::operator+=(const Document& rhs) {
#endif
    Pagina* veche = pagina;
    pagina = new Pagina(veche->continut() + rhs.pagina->continut());
    delete veche;
    return *this;
}

void Document::afiseaza() const {
    std::cout << "Document: " << pagina->continut() << '\n';
}
