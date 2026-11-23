#pragma once
#include <string>

class Pagina {
private:
    std::string text;

public:
    explicit Pagina(const std::string& text);
    Pagina(const Pagina& other);
    ~Pagina();
    const std::string& continut() const;
};
