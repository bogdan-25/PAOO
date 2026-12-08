#include <tema3/pret.hpp>
#include <tema3/articol.hpp>
#include <tema3/cos.hpp>
#include <tema3/iplata.hpp>
#include <tema3/irambursabil.hpp>
#include <tema3/metoda_plata.hpp>
#include <tema3/card.hpp>
#include <tema3/numerar.hpp>
#include <tema3/monede.hpp>
#include <iostream>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

static const char* daNu(bool valoare) {
    return valoare ? "da" : "nu";
}

static magazin::Cos cumparaturiDeBaza() {
    magazin::Cos cos;
    cos += magazin::Articol{"Paine", magazin::Pret(4, 50)};
    cos += magazin::Articol{"Lapte", magazin::Pret(7, 20)};
    return cos;
}

static void incaseaza(magazin::IPlata& plata, const magazin::Pret& suma) {
    std::cout << "-- " << plata.nume() << ".plateste(" << suma << ")\n";
    plata.plateste(suma);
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

    std::cout << "\n2. Cos: operator+=, operator[], operator<<\n";
    {
        magazin::Cos cos;
        (cos += magazin::Articol{"Paine", paine}) += magazin::Articol{"Lapte", lapte};
        std::cout << "cos: " << cos << '\n';
        std::cout << "cos[1] = " << cos[1] << '\n';
        cos[1].pret = magazin::Pret(6, 90);
        std::cout << "dupa cos[1].pret = 6.90 lei: " << cos << '\n';
        std::cout << "-- sfarsit bloc\n";
    }

    std::cout << "\n3. Cos: copy assignment\n";
    {
        magazin::Cos cosAna = cumparaturiDeBaza();
        magazin::Cos cosMihai;
        std::cout << "-- cosMihai = cosAna;\n";
        cosMihai = cosAna;
        cosMihai += magazin::Articol{"Cafea", magazin::Pret(32, 0)};
        std::cout << "cosAna:   " << cosAna << '\n';
        std::cout << "cosMihai: " << cosMihai << '\n';
        std::cout << "cosAna == cosMihai: " << daNu(cosAna == cosMihai) << '\n';
        magazin::Cos cosIon;
        std::cout << "-- cosIon = cosMihai = cosAna;\n";
        cosIon = cosMihai = cosAna;
        std::cout << "cosIon:   " << cosIon << '\n';
        std::cout << "cosIon == cosAna: " << daNu(cosIon == cosAna) << '\n';
        std::cout << "-- sfarsit bloc\n";
    }

    std::cout << "\n4. Cos: move assignment\n";
    {
        magazin::Cos cosAna = cumparaturiDeBaza();
        magazin::Cos cosMihai;
        std::cout << "-- cosMihai = std::move(cosAna);\n";
        cosMihai = std::move(cosAna);
        std::cout << "cosAna:   " << cosAna << '\n';
        std::cout << "cosMihai: " << cosMihai << '\n';
        std::cout << "-- cosAna = cumparaturiDeBaza();\n";
        cosAna = cumparaturiDeBaza();
        std::cout << "cosAna:   " << cosAna << '\n';
        std::cout << "-- sfarsit bloc\n";
    }

    std::cout << "\nmostenire, functii virtuale, pur virtuale, interfete\n";

    std::cout << "\n5. Clase abstracte si polimorfism prin interfata IPlata\n";
    std::cout << "IPlata abstracta: " << daNu(std::is_abstract<magazin::IPlata>::value)
              << ", MetodaPlata abstracta: " << daNu(std::is_abstract<magazin::MetodaPlata>::value)
              << ", Card abstracta: " << daNu(std::is_abstract<magazin::Card>::value) << '\n';
    magazin::Card card("Ana", magazin::Pret(50, 0), magazin::Pret(20, 0));
    magazin::Numerar numerar("Mihai", magazin::Pret(30, 0));
    magazin::Pret dePlata(60, 0);
    incaseaza(card, dePlata);
    incaseaza(numerar, dePlata);

    std::cout << "\n6. afiseaza(): virtuala, suprascrisa doar in Card\n";
    const magazin::MetodaPlata* metode[] = {&card, &numerar};
    for (const magazin::MetodaPlata* metoda : metode) {
        metoda->afiseaza();
    }

    std::cout << "\n7. Interfata IRambursabil\n";
    magazin::IRambursabil* rambursabile[] = {&card, &numerar};
    for (magazin::IRambursabil* rambursabil : rambursabile) {
        rambursabil->ramburseaza(magazin::Pret(15, 0));
    }

    std::cout << "\n8. Destructor virtual: delete prin pointer la interfata\n";
    {
        std::vector<std::unique_ptr<magazin::IPlata>> plati;
        plati.push_back(std::make_unique<magazin::Card>("Ion", magazin::Pret(100, 0), magazin::Pret(0, 0)));
        plati.push_back(std::make_unique<magazin::Numerar>("Maria", magazin::Pret(10, 0)));
        for (const auto& plata : plati) {
            incaseaza(*plata, magazin::Pret(25, 0));
        }
        std::cout << "-- sfarsit bloc\n";
    }

    std::cout << "\nnamespaces\n";
    magazin::Pret pretCafea(32, 0);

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
