#include "uincampus/persistence.hpp"

#include <filesystem>
#include <iostream>
#include <stdexcept>

int main()
{
namespace fs = std::filesystem;

const fs::path fichier = "test_persistence.json";

try {
    // 1. Création des données à sauvegarder
    uin::DonneesUIN donnees{
        uin::Semestre("Semestre 1"),
        uin::Promotion("L2 Informatique"),
        uin::Enseignant(
            uin::EtatCivil{"Diallo", "Aminata"},
            uin::Grade::Assistant,
            "Informatique"
        ),
        uin::Administratif(
            uin::EtatCivil{"Issa", "Mariam"},
            "Scolarite",
            "Gestionnaire"
        ),
        uin::Matricule::Generateur(2026, 7)
    };

    std::cout << "1. Donnees creees avec succes.\n";

    // 2. Sauvegarde des donnees
    uin::sauvegarder(donnees, fichier);

    if (!fs::exists(fichier)) {
        throw std::runtime_error(
            "Le fichier JSON n'a pas ete cree."
        );
    }

    std::cout << "2. Sauvegarde reussie.\n";

    // 3. Rechargement des donnees
    uin::DonneesUIN chargees = uin::charger(fichier);

    std::cout << "3. Rechargement reussi.\n";

    // 4. Verification des donnees rechargees
    if (chargees.semestre.totalCredits() !=
        donnees.semestre.totalCredits()) {
        throw std::runtime_error(
            "Les credits du semestre ne correspondent pas."
        );
    }

    if (chargees.agent.service() != donnees.agent.service()) {
        throw std::runtime_error(
            "Le service administratif ne correspond pas."
        );
    }

    if (chargees.agent.fonction() != donnees.agent.fonction()) {
        throw std::runtime_error(
            "La fonction administrative ne correspond pas."
        );
    }

    if (chargees.generateur.annee() !=
        donnees.generateur.annee()) {
        throw std::runtime_error(
            "L'annee du generateur ne correspond pas."
        );
    }

    if (chargees.generateur.dernierNumero() !=
        donnees.generateur.dernierNumero()) {
        throw std::runtime_error(
            "Le dernier numero du generateur ne correspond pas."
        );
    }

    std::cout << "4. Verification des donnees reussie.\n";

    // 5. Nettoyage du fichier de test
    fs::remove(fichier);

    std::cout << "\nTOUS LES TESTS DE PERSISTANCE SONT REUSSIS.\n";

    return 0;
}
catch (const std::exception& erreur) {
    std::cerr << "\nECHEC DU TEST : "
              << erreur.what() << '\n';

    return 1;
}

}