#include "uincampus/exceptions.hpp"
#include "uincampus/laboratoire.hpp"

#include <iostream>
#include <stdexcept>

int main()
{
uin::Laboratoire lab("LAB-001", "Informatique", "Bloc A");

uin::Poste poste1("POSTE-001", "HP", "EliteBook");
uin::Poste poste2("POSTE-002", "Dell", "Latitude");
uin::Poste poste3("POSTE-003", "Lenovo", "ThinkPad");

lab.ajouterPoste(poste1);
lab.ajouterPoste(poste2);
lab.ajouterPoste(poste3);

try {
    uin::Poste poste4("POSTE-001", "Lenovo", "ThinkPad");
    lab.ajouterPoste(poste4);
    std::cerr << "Erreur : doublon accepte.\n";
    return 1;
} catch (const uin::PosteDejaExistantException& erreur) {
    std::cout << "Exception personnalisee : "
              << erreur.what() << '\n';
}

std::cout << "Laboratoire : " << lab.getNom() << '\n';
std::cout << "Identifiant : " << lab.getId() << '\n';
std::cout << "Localisation : " << lab.getLocalisation() << '\n';
std::cout << "Nombre de postes : " << lab.getNombrePostes() << '\n';

const uin::Poste* resultat = lab.trouverPoste("POSTE-002");

if (resultat != nullptr) {
    std::cout << "Poste trouve : " << resultat->getMarque() << '\n';
    std::cout << "Modele : " << resultat->getModele() << '\n';
} else {
    std::cerr << "Erreur : poste existant introuvable.\n";
    return 1;
}

const uin::Poste* posteIntrouvable = lab.trouverPoste("POSTE-005");

if (posteIntrouvable == nullptr) {
    std::cout << "Recherche : poste introuvable, comportement correct.\n";
} else {
    std::cerr << "Erreur : poste inexistant trouve.\n";
    return 1;
}

try {
    uin::Laboratoire mauvaisLab("LAB-002", "", "Bloc A");
    std::cerr << "Erreur : identifiant vide accepte.\n";
    return 1;
} catch (const std::invalid_argument& erreur) {
    std::cout << "Erreur detectee : " << erreur.what() << '\n';
}

return 0;

}