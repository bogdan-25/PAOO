#pragma once
#include <lucrare5/pagina.hpp>
#include <string>

class Document {
private:
    Pagina* pagina;

public:
    explicit Document(const std::string& text);
    Document(const Document& other);
    ~Document();

    Document& operator=(const Document& rhs);
#ifdef RETURNEAZA_COPIE
    Document operator+=(const Document& rhs);
#else
    Document& operator+=(const Document& rhs);
#endif

    void afiseaza() const;
};
