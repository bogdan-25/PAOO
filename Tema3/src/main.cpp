#include <tema3/pret.hpp>
#include <tema3/monede.hpp>
#include <tema3/iarticol.hpp>
#include <tema3/ireducibil.hpp>
#include <tema3/produs.hpp>
#include <tema3/vrac.hpp>
#include <tema3/pachet.hpp>
#include <initializer_list>
#include <iostream>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

static const char* daNu(bool valoare) {
    return valoare ? "da" : "nu";
}

static magazin::Pachet pachetCafea() {
    return magazin::Pachet("Cafea", {magazin::Pret(12, 0), magazin::Pret(3, 0)});
}

static void raport(const magazin::IArticol& articol) {
    std::cout << "  " << articol.nume() << ": " << magazin::ro::formateaza(articol.pret()) << '\n';
}

int main() {
    std::cout << std::unitbuf;

    std::cout << "supraincarcarea operatorilor\n";

    std::cout << "\n1. Pret: operatori membri si friend\n";
    magazin::Pret paine(4, 50);
    magazin::Pret lapte(7, 20);
    std::cout << "paine = " << paine << ", lapte = " << lapte << '\n';
    std::cout << "paine + lapte = " << (paine + lapte) << '\n';
    std::cout << "lapte - paine = " << (lapte - paine) << '\n';
    std::cout << "paine * 3     = " << (paine * 3) << "   membru: paine.operator*(3)\n";
    std::cout << "3 * paine     = " << (3 * paine) << "   friend: operator*(3, paine)\n";
    magazin::Pret suma;
    suma += paine;
    suma += lapte;
    std::cout << "suma += paine; suma += lapte => " << suma << '\n';
    std::cout << "paine < lapte: " << daNu(paine < lapte)
              << ", paine == lapte: " << daNu(paine == lapte)
              << ", paine != lapte: " << daNu(paine != lapte) << '\n';

    std::cout << "\n2. Pachet: operator+=, operator[], operator<<\n";
    {
        magazin::Pachet micDejun("Mic dejun");
        (micDejun += paine) += lapte;
        std::cout << micDejun << '\n';
        std::cout << "micDejun[1] = " << micDejun[1] << '\n';
        micDejun[1] = magazin::Pret(6, 90);
        std::cout << "dupa micDejun[1] = 6.90 lei: " << micDejun << '\n';
        std::cout << "-- sfarsit bloc\n";
    }

    std::cout << "\n3. Pachet: copy assignment\n";
    {
        magazin::Pachet micDejun("Mic dejun", {paine, lapte});
        magazin::Pachet pranz("Pranz");
        std::cout << "-- pranz = micDejun;\n";
        pranz = micDejun;
        pranz += magazin::Pret(32, 0);
        std::cout << "micDejun: " << micDejun << '\n';
        std::cout << "pranz:    " << pranz << '\n';
        std::cout << "micDejun == pranz: " << daNu(micDejun == pranz) << '\n';
        magazin::Pachet cina("Cina");
        std::cout << "-- cina = pranz = micDejun;\n";
        cina = pranz = micDejun;
        std::cout << "cina:     " << cina << '\n';
        std::cout << "cina == micDejun: " << daNu(cina == micDejun) << '\n';
        std::cout << "-- sfarsit bloc\n";
    }

    std::cout << "\n4. Pachet: move assignment\n";
    {
        magazin::Pachet micDejun("Mic dejun", {paine, lapte});
        magazin::Pachet pranz("Pranz", {magazin::Pret(25, 0)});
        std::cout << "-- pranz = std::move(micDejun);\n";
        pranz = std::move(micDejun);
        std::cout << "micDejun: " << micDejun << '\n';
        std::cout << "pranz:    " << pranz << '\n';
        std::cout << "-- micDejun = pachetCafea();\n";
        micDejun = pachetCafea();
        std::cout << "micDejun: " << micDejun << '\n';
        std::cout << "-- sfarsit bloc\n";
    }

    std::cout << "\nmostenire, functii virtuale, pur virtuale, interfete\n";

    std::cout << "\n5. Interfete, clasa abstracta si polimorfism\n";
    std::cout << "IArticol abstracta: " << daNu(std::is_abstract<magazin::IArticol>::value)
              << ", Produs abstracta: " << daNu(std::is_abstract<magazin::Produs>::value)
              << ", ProdusVrac abstracta: " << daNu(std::is_abstract<magazin::ProdusVrac>::value)
              << ", Pachet abstracta: " << daNu(std::is_abstract<magazin::Pachet>::value) << '\n';
    magazin::ProdusVrac cafea("Cafea boabe", magazin::Pret(80, 0), 250);
    magazin::Pachet micDejun("Mic dejun", {paine, lapte});
    magazin::IArticol* articol = &cafea;
    std::cout << "IArticol* articol = &cafea;  articol->nume() = " << articol->nume() << '\n';
    raport(cafea);
    raport(micDejun);

    std::cout << "\n6. afiseaza(): virtuala, cu implementare in Produs\n";
    const magazin::Produs* produse[] = {&cafea, &micDejun};
    for (const magazin::Produs* produs : produse) {
        std::cout << "-- produs->afiseaza();   (" << produs->nume() << ")\n";
        produs->afiseaza();
    }

    std::cout << "\n7. Interfata IReducibil: aplicaReducere(10)\n";
    magazin::IReducibil* reducibile[] = {&cafea, &micDejun};
    for (magazin::IReducibil* reducibil : reducibile) {
        reducibil->aplicaReducere(10);
    }
    raport(cafea);
    raport(micDejun);

    std::cout << "\n8. Destructor virtual: vector<unique_ptr<IArticol>>\n";
    {
        std::vector<std::unique_ptr<magazin::IArticol>> cos;
        cos.push_back(std::make_unique<magazin::ProdusVrac>("Nuci", magazin::Pret(60, 0), 500));
        cos.push_back(std::make_unique<magazin::Pachet>(
            "Gustare", std::initializer_list<magazin::Pret>{magazin::Pret(5, 0), magazin::Pret(3, 50)}));
        for (const auto& element : cos) {
            raport(*element);
        }
        std::cout << "-- sfarsit bloc\n";
    }

    std::cout << "\nnamespaces\n";
    magazin::Pret pretCafea = cafea.pret();

    std::cout << "\n9. Nume complet calificat\n";
    std::cout << "magazin::ro::formateaza(pretCafea) = " << magazin::ro::formateaza(pretCafea) << '\n';
    std::cout << "magazin::eu::formateaza(pretCafea) = " << magazin::eu::formateaza(pretCafea)
              << "   (curs 4,97)\n";

    std::cout << "\n10. Declaratie using: un singur nume\n";
    {
        using magazin::eu::formateaza;
        std::cout << "formateaza(pretCafea) = " << formateaza(pretCafea) << '\n';
    }

    std::cout << "\n11. Directiva using namespace: toate numele\n";
    {
        using namespace magazin::ro;
        std::cout << "formateaza(pretCafea) = " << formateaza(pretCafea) << "   (magazin::ro)\n";
    }
    {
        using namespace magazin::eu;
        std::cout << "formateaza(pretCafea) = " << formateaza(pretCafea) << "   (magazin::eu)\n";
    }

    std::cout << "\nEnd\n";
}
