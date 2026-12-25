#pragma once

#include "uincampus/administratif.hpp"
#include "uincampus/enseignant.hpp"
#include "uincampus/matricule.hpp"
#include "uincampus/promotion.hpp"
#include "uincampus/semestre.hpp"

#include <filesystem>

namespace uin {

/// Ensemble des données d'une session UIN-Campus.
struct DonneesUIN {
    Semestre semestre;
    Promotion promotion;
    Enseignant responsable;
    Administratif agent;
    Matricule::Generateur generateur;
};

/// Version du format des fichiers écrits par sauvegarder().
inline constexpr int versionFormat = 1;

/// Sauvegarde les données au format JSON.
void sauvegarder(
    const DonneesUIN& donnees,
    const std::filesystem::path& chemin
);

/// Recharge les données sauvegardées.
[[nodiscard]] DonneesUIN charger(
    const std::filesystem::path& chemin
);

/// Exporte les notes au format CSV.
void exporterNotesCsv(
    const Promotion& promotion,
    const std::filesystem::path& chemin
);

} // namespace uin