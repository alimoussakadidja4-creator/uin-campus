#include "uincampus/evaluation.hpp"
#include "uincampus/note.hpp"

#include <array>
#include <cmath>
#include <iostream>
#include <stdexcept>

int main()
{
try {
// -------------------------------------------------
// TEST 1 : Examen seul
// -------------------------------------------------

    std::cout << "\nTEST 1 : Examen seul\n";

    uin::ExamenSeul examen;

    const std::array notesExamen{
        uin::Note{16.0}
    };

    const uin::Note resultatExamen =
        examen.noteFinale(notesExamen);

    if (std::abs(resultatExamen.valeur() - 16.0) > 0.001) {
        throw std::runtime_error("Erreur dans le calcul de l'examen.");
    }

    std::cout << "Examen seul : reussi.\n";

    // -------------------------------------------------
    // TEST 2 : Controle continu et examen
    // -------------------------------------------------

    std::cout << "\nTEST 2 : Controle continu et examen\n";

    uin::ControleContinuEtExamen controle{0.4};

    const std::array notesControle{
        uin::Note{14.0},
        uin::Note{16.0}
    };

    const uin::Note resultatControle =
        controle.noteFinale(notesControle);

    // 14 * 0.4 + 16 * 0.6 = 15.2

    if (std::abs(resultatControle.valeur() - 15.2) > 0.001) {
        throw std::runtime_error(
            "Erreur dans le calcul du controle continu."
        );
    }

    std::cout << "Controle continu et examen : reussi.\n";

    // -------------------------------------------------
    // TEST 3 : Moyenne des devoirs
    // -------------------------------------------------

    std::cout << "\nTEST 3 : Moyenne des devoirs\n";

    uin::MoyenneDesDevoirs devoirs{3};

    const std::array notesDevoirs{
        uin::Note{12.0},
        uin::Note{15.0},
        uin::Note{18.0}
    };

    const uin::Note resultatDevoirs =
        devoirs.noteFinale(notesDevoirs);

    // (12 + 15 + 18) / 3 = 15

    if (std::abs(resultatDevoirs.valeur() - 15.0) > 0.001) {
        throw std::runtime_error(
            "Erreur dans le calcul de la moyenne des devoirs."
        );
    }

    std::cout << "Moyenne des devoirs : reussie.\n";

    // -------------------------------------------------
    // TEST 4 : Rejet d'un poids invalide
    // -------------------------------------------------

    std::cout << "\nTEST 4 : Verification du poids\n";

    try {
        uin::ControleContinuEtExamen mauvaisControle{1.5};

        throw std::runtime_error(
            "Un poids invalide a ete accepte."
        );

    } catch (const std::invalid_argument&) {
        std::cout << "Poids invalide correctement rejete.\n";
    }

    // -------------------------------------------------
    // TEST 5 : Rejet d'un nombre de devoirs invalide
    // -------------------------------------------------

    std::cout << "\nTEST 5 : Verification du nombre de devoirs\n";

    try {
        uin::MoyenneDesDevoirs mauvaisDevoirs{1};

        throw std::runtime_error(
            "Un nombre de devoirs invalide a ete accepte."
        );

    } catch (const std::invalid_argument&) {
        std::cout << "Nombre de devoirs invalide correctement rejete.\n";
    }

    // -------------------------------------------------
    // TEST 6 : Rejet d'un nombre de notes incorrect
    // -------------------------------------------------

    std::cout << "\nTEST 6 : Verification du nombre de notes\n";

    try {
        const std::array notesIncorrectes{
            uin::Note{12.0}
        };

        (void)controle.noteFinale(notesIncorrectes);

        throw std::runtime_error(
            "Un nombre incorrect de notes a ete accepte."
        );

    } catch (const std::invalid_argument&) {
        std::cout << "Nombre incorrect de notes correctement rejete.\n";
    }

    std::cout << "\nTOUS LES TESTS D'EVALUATION SONT REUSSIS.\n";

    return 0;

} catch (const std::exception& erreur) {
    std::cerr << "\nECHEC DU TEST : "
              << erreur.what() << '\n';

    return 1;
}

}