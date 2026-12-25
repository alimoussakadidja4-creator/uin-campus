#include "uincampus/creneau.hpp"

#include <iostream>
#include <stdexcept>

int main()
{
try {
uin::creneau c1("20/12/2026", "08:00", "10:00");
std::cout << "Date et creneau valides acceptes.\n";
} catch (const std::invalid_argument& erreur) {
std::cerr << "Erreur : " << erreur.what() << '\n';
return 1;
}

try {
    uin::creneau c2("20/12/2026", "25:90", "10:00");
    std::cerr << "Erreur : heure invalide acceptee.\n";
    return 1;
} catch (const std::invalid_argument& erreur) {
    std::cout << "Heure invalide rejetee : " << erreur.what() << '\n';
}

try {
    uin::creneau c3("20/12/2026", "10:00", "08:00");
    std::cerr << "Erreur : intervalle incorrect accepte.\n";
    return 1;
} catch (const std::invalid_argument& erreur) {
    std::cout << "Intervalle incorrect rejete : " << erreur.what() << '\n';
}

try {
    uin::creneau c4("35/12/2026", "08:00", "10:00");
    std::cerr << "Erreur : date invalide acceptee.\n";
    return 1;
} catch (const std::invalid_argument& erreur) {
    std::cout << "Date invalide rejetee : " << erreur.what() << '\n';
}

try {
    uin::creneau c5("29/02/2024", "08:00", "10:00");
    std::cout << "Date bissextile acceptee.\n";
} catch (const std::invalid_argument& erreur) {
    std::cerr << "Erreur : " << erreur.what() << '\n';
    return 1;
}

return 0;

}