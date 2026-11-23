#include <lucrare6/conexiune.hpp>
#include <lucrare6/sala.hpp>
#include <lucrare6/rezervare.hpp>
#include <lucrare6/rezervare_partajata.hpp>
#include <iostream>
#include <memory>
#include <stdexcept>

static void trimiteManual(bool serverOcupat) {
    Conexiune* conexiune = deschideConexiune(serverOcupat ? "server-ocupat" : "server-liber");
    conexiune->afiseaza();
    if (serverOcupat) return;
    delete conexiune;
}

static void trimiteRaii(bool eroare) {
    std::unique_ptr<Conexiune> conexiune(deschideConexiune("server-raii"));
    conexiune->afiseaza();
    if (eroare) throw std::runtime_error("timeout la trimitere");
}

int main() {
    std::cout << std::unitbuf;

    std::cout << "===== Item 13: obiecte care gestioneaza resurse =====\n";

    std::cout << "\n1. delete manual\n";
    std::cout << "-- trimiteManual(false);\n";
    trimiteManual(false);
    std::cout << "-- trimiteManual(true);  (return inainte de delete)\n";
    trimiteManual(true);

    std::cout << "\n2. unique_ptr: destructorul inchide conexiunea si la exceptie\n";
    std::cout << "-- trimiteRaii(true);\n";
    try {
        trimiteRaii(true);
    } catch (const std::exception& e) {
        std::cout << "exceptie prinsa: " << e.what() << '\n';
    }

    std::cout << "\n3. unique_ptr: un singur proprietar\n";
    {
        std::unique_ptr<Conexiune> c1(deschideConexiune("server-unic"));
        std::cout << "-- auto c2 = std::move(c1);\n";
        std::unique_ptr<Conexiune> c2 = std::move(c1);
        std::cout << "c1 " << (c1 ? "detine" : "e null") << ", c2 "
                  << (c2 ? "detine" : "e null") << '\n';
        std::cout << "-- sfarsit bloc\n";
    }

    std::cout << "\n4. shared_ptr: mai multi proprietari\n";
    {
        std::shared_ptr<Conexiune> s1(deschideConexiune("server-comun"));
        {
            std::shared_ptr<Conexiune> s2 = s1;
            std::cout << "use_count = " << s1.use_count() << '\n';
        }
        std::cout << "use_count = " << s1.use_count() << '\n';
        std::cout << "-- sfarsit bloc\n";
    }

    std::cout << "\n===== Item 14: copierea in clasele care gestioneaza resurse =====\n";

    Sala sala{"Sala 101"};

    std::cout << "\n5. Rezervare: RAII pentru o sala\n";
    {
        Rezervare rezervare(&sala);
        std::cout << "  sedinta in desfasurare\n";
    }

    std::cout << "\n6. Copierea unei Rezervari\n";
    {
        Rezervare rezervare(&sala);
#if defined(COPIERE_IMPLICITA) || defined(INCEARCA_COPIERE)
        Rezervare copie(rezervare);
#endif
        std::cout << "-- sfarsit bloc\n";
    }

    std::cout << "\n7. RezervarePartajata: numararea referintelor\n";
    {
        RezervarePartajata echipa(&sala);
        {
            RezervarePartajata invitat(echipa);
            std::cout << "participanti = " << echipa.participanti() << '\n';
        }
        std::cout << "participanti = " << echipa.participanti() << '\n';
        std::cout << "-- sfarsit bloc\n";
    }

    std::cout << "\nEnd\n";
}
