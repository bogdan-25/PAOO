#pragma once
#include <string>

class Conexiune {
private:
    std::string server;

public:
    explicit Conexiune(const std::string& server);
    ~Conexiune();
    void afiseaza() const;
};

Conexiune* deschideConexiune(const std::string& server);
