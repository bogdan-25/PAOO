#include <lucrare5/document.hpp>
#include <lucrare5/fisier.hpp>
#include <iostream>

int main() {
    std::cout << std::unitbuf;

    std::cout << "===== Item 10: operator= returneaza o referinta la *this =====\n";

    std::cout << "\n1. Tipuri built-in\n";
    int a, b, c;
    a = b = c = 7;
    std::cout << "a = b = c = 7 => " << a << ' ' << b << ' ' << c << '\n';

    std::cout << "\n2. Document: atribuire in lant\n";
    {
        Document ciorna1("Ciorna");
        Document ciorna2("Ciorna");
        Document versiuneFinala("Final");
        std::cout << "-- ciorna1 = ciorna2 = versiuneFinala;\n";
        ciorna1 = ciorna2 = versiuneFinala;
        ciorna1.afiseaza();
        ciorna2.afiseaza();
        std::cout << "-- sfarsit bloc\n";
    }

    std::cout << "\n3. Document: (text += corp) += incheiere\n";
    {
        Document text("Intro ");
        Document corp("Corp ");
        Document incheiere("Final");
        std::cout << "-- (text += corp) += incheiere;\n";
        (text += corp) += incheiere;
        text.afiseaza();
        std::cout << "asteptat: Intro Corp Final\n";
        std::cout << "-- sfarsit bloc\n";
    }

    std::cout << "\n===== Item 11: atribuirea catre sine in operator= =====\n";

    std::cout << "\n4. Document: atribuire catre sine\n";
    {
        Document notite("Notite");
        Document* p1 = &notite;
        Document* p2 = &notite;
        std::cout << "-- notite = notite;\n";
        notite = notite;
        notite.afiseaza();
        std::cout << "-- *p1 = *p2;\n";
        *p1 = *p2;
        notite.afiseaza();
        std::cout << "-- sfarsit bloc\n";
    }

    std::cout << "\n===== Item 12: copierea tuturor partilor unui obiect =====\n";

    std::cout << "\n5. FisierCriptat (mosteneste Fisier)\n";
    FisierCriptat parole("parole.txt", 42);
    FisierCriptat buget("buget.xlsx", 7);
    std::cout << "-- FisierCriptat copie(parole);\n";
    FisierCriptat copie(parole);
    copie.afiseaza();
    std::cout << "-- buget = parole;\n";
    buget = parole;
    buget.afiseaza();

    std::cout << "\nEnd\n";
}
