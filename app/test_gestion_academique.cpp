#include "uincampus/etudiant.hpp"
#include "uincampus/matricule.hpp"
#include "uincampus/promotion.hpp"
#include "uincampus/semestre.hpp"
#include "uincampus/ue.hpp"
#include "uincampus/erreurs.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

int main()
{
try {
std::cout << "\nTEST 1 : Creation du semestre\n";

    uin::Semestre semestre{"L2 Informatique - Semestre 1"};

    if (semestre.libelle().empty()) {
        throw std::runtime_error("Le semestre n'a pas de libelle.");
    }

    std::cout << "Creation du semestre : reussie.\n";

    std::cout << "\nTEST 2 : Ajout d'une UE\n";

    auto ue = semestre.ajouterUE(
        uin::UE{"INF101", "Programmation C++", 6}
    );

    if (ue == nullptr || semestre.chercher("INF101") == nullptr) {
        throw std::runtime_error("L'UE n'a pas ete ajoutee.");
    }

    if (semestre.totalCredits() != 6) {
        throw std::runtime_error("Le total des credits est incorrect.");
    }

    std::cout << "Ajout de l'UE : reussi.\n";

    std::cout << "\nTEST 3 : Detection d'une UE en double\n";

    try {
        semestre.ajouterUE(
            uin::UE{"INF101", "Autre programmation", 4}
        );

        throw std::runtime_error("Une UE en double a ete acceptee.");

    } catch (const uin::ConflitDonnees&) {
        std::cout << "UE en double correctement rejetee.\n";
    }

    std::cout << "\nTEST 4 : Creation d'un etudiant\n";

    uin::Etudiant etudiant{
        {
            .matricule = uin::Matricule{"UIN-2026-001"},
            .nom = "Moussa",
            .prenom = "Aissata"
        }
    };

    if (etudiant.nomComplet().empty()) {
        throw std::runtime_error("Le nom complet est vide.");
    }

    std::cout << "Etudiant cree : "
              << etudiant.nomComplet() << '\n';

    std::cout << "\nTEST 5 : Enregistrement d'un resultat\n";

    etudiant.enregistrerResultat(ue, uin::Note{16.0});

    if (!etudiant.aDesResultats()) {
        throw std::runtime_error("Le resultat n'a pas ete enregistre.");
    }

    if (std::abs(etudiant.moyenne() - 16.0) > 0.001) {
        throw std::runtime_error("La moyenne est incorrecte.");
    }

    std::cout << "Resultat enregistre correctement.\n";
    std::cout << "Moyenne : " << etudiant.moyenne() << "/20\n";

    std::cout << "\nTEST 6 : Inscription dans une promotion\n";

    uin::Promotion promotion{"L2 Informatique 2026-2027"};

    promotion.inscrire(std::move(etudiant));

    if (promotion.effectif() != 1) {
        throw std::runtime_error("Effectif incorrect.");
    }

    if (!promotion.estInscrit("UIN-2026-001")) {
        throw std::runtime_error("Etudiant non inscrit.");
    }

    std::cout << "Inscription reussie.\n";

    std::cout << "\nTEST 7 : Recherche d'un etudiant\n";

    const uin::Etudiant* resultat =
        promotion.chercher("UIN-2026-001");

    if (resultat == nullptr) {
        throw std::runtime_error("Etudiant introuvable.");
    }

    std::cout << "Etudiant trouve : "
              << resultat->nomComplet() << '\n';

    std::cout << "\nTEST 8 : Detection d'une inscription en double\n";

    try {
        uin::Etudiant doublon{
            {
                .matricule = uin::Matricule{"UIN-2026-001"},
                .nom = "Autre",
                .prenom = "Etudiant"
            }
        };

        promotion.inscrire(std::move(doublon));

        throw std::runtime_error(
            "Un matricule en double a ete accepte."
        );

    } catch (const uin::ConflitDonnees&) {
        std::cout << "Doublon correctement rejete.\n";
    }

    std::cout << "\nTOUS LES TESTS DE GESTION ACADEMIQUE SONT REUSSIS.\n";

    return 0;

} catch (const std::exception& erreur) {
    std::cerr << "\nECHEC DU TEST : "
              << erreur.what() << '\n';

    return 1;
}

}