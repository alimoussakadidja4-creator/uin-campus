#include "uincampus/persistence.hpp"

#include "uincampus/erreurs.hpp"
#include "uincampus/evaluation.hpp"

#include <nlohmann/json.hpp>

#include <algorithm>
#include <chrono>
#include <format>
#include <fstream>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>

namespace uin {

namespace {

using json = nlohmann::json;
namespace fs = std::filesystem;

constexpr std::string_view identifiantFormat = "uin-campus";

// -----------------------------------------------------------------------------
// Écriture sûre des fichiers
// -----------------------------------------------------------------------------

void ecrireFichier(const fs::path& chemin, std::string_view contenu)
{
    fs::path temporaire = chemin;
    temporaire += ".tmp";

    {
        std::ofstream flux{temporaire, std::ios::binary};

        if (!flux) {
            throw ErreurFichier{
                std::format("Impossible de créer {}", temporaire.string())
            };
        }

        flux << contenu;
        flux.close();

        if (!flux) {
            throw ErreurFichier{
                std::format("Échec de l'écriture de {}", temporaire.string())
            };
        }
    }

    std::error_code ec;
    fs::rename(temporaire, chemin, ec);

    if (ec) {
        fs::remove(temporaire, ec);

        throw ErreurFichier{
            std::format("Impossible de remplacer {}", chemin.string())
        };
    }
}

// -----------------------------------------------------------------------------
// Horodatage
// -----------------------------------------------------------------------------

std::string horodatage()
{
    const auto maintenant =
        std::chrono::floor<std::chrono::seconds>(
            std::chrono::system_clock::now()
        );

    return std::format("{:%Y-%m-%dT%H:%M:%SZ}", maintenant);
}

// -----------------------------------------------------------------------------
// Modes d'évaluation : ModeEvaluation vers JSON
// -----------------------------------------------------------------------------

json evaluationVersJson(const ModeEvaluation& mode)
{
    if (dynamic_cast<const ExamenSeul*>(&mode)) {
        return {
            {"type", "examen-seul"}
        };
    }

    if (const auto* controle =
            dynamic_cast<const ControleContinuEtExamen*>(&mode)) {
        return {
            {"type", "controle-continu-examen"},
            {"poidsControleContinu", controle->poidsControleContinu()}
        };
    }

    if (const auto* devoirs =
            dynamic_cast<const MoyenneDesDevoirs*>(&mode)) {
        return {
            {"type", "moyenne-devoirs"},
            {"nombreDevoirs", devoirs->nombreEpreuves()}
        };
    }

    throw FormatInvalide{
        "Type de mode d'évaluation non pris en charge"
    };
}

// -----------------------------------------------------------------------------
// Modes d'évaluation : JSON vers ModeEvaluation
// -----------------------------------------------------------------------------

std::shared_ptr<const ModeEvaluation>
evaluationDepuisJson(const json& j)
{
    const std::string type = j.at("type").get<std::string>();

    if (type == "examen-seul") {
        return std::make_shared<ExamenSeul>();
    }

    if (type == "controle-continu-examen") {
        const double poids =
            j.at("poidsControleContinu").get<double>();

        return std::make_shared<ControleContinuEtExamen>(poids);
    }

    if (type == "moyenne-devoirs") {
        const int nombre =
            j.at("nombreDevoirs").get<int>();

        return std::make_shared<MoyenneDesDevoirs>(nombre);
    }

    throw FormatInvalide{
        std::format("Mode d'évaluation inconnu : {}", type)
    };
}

// -----------------------------------------------------------------------------
// Conversion des UE vers JSON
// -----------------------------------------------------------------------------

json versJson(const UE& ue)
{
    return {
        {"code", ue.code()},
        {"intitule", ue.intitule()},
        {"credits", ue.credits()},
        {"coefficient", ue.coefficient()},
        {"evaluation", evaluationVersJson(ue.evaluation())}
    };
}

// -----------------------------------------------------------------------------
// Conversion des étudiants vers JSON
// -----------------------------------------------------------------------------

json versJson(const Etudiant& e)
{
    json resultats = json::array();

    for (const ResultatUE& resultat : e.resultats()) {
        resultats.push_back({
            {"ue", resultat.ue->code()},
            {"note", resultat.note.valeur()}
        });
    }

    return {
        {"matricule", e.matricule().texte()},
        {"nom", e.nom()},
        {"prenom", e.prenom()},
        {"resultats", std::move(resultats)}
    };
}

// -----------------------------------------------------------------------------
// Conversion des enseignants vers JSON
// -----------------------------------------------------------------------------

json versJson(const Enseignant& e)
{
    return {
        {"nom", e.nom()},
        {"prenom", e.prenom()},
        {"grade", std::to_underlying(e.grade())},
        {"specialite", e.specialite()},
        {"uesAssurees", e.uesAssurees()}
    };
}

// -----------------------------------------------------------------------------
// Conversion des agents administratifs vers JSON
// -----------------------------------------------------------------------------

json versJson(const Administratif& a)
{
    return {
        {"nom", a.nom()},
        {"prenom", a.prenom()},
        {"service", a.service()},
        {"fonction", a.fonction()}
    };
}

// -----------------------------------------------------------------------------
// Conversion de toutes les données vers JSON
// -----------------------------------------------------------------------------

json versJson(const DonneesUIN& d)
{
    json ues = json::array();

    for (const auto& ue : d.semestre.ues()) {
        ues.push_back(versJson(*ue));
    }

    json etudiants = json::array();

    for (const Etudiant& e : d.promotion.etudiants()) {
        etudiants.push_back(versJson(e));
    }

    return {
        {"format", std::string{identifiantFormat}},
        {"version", versionFormat},
        {"exporteLe", horodatage()},

        {"semestre", {
            {"libelle", d.semestre.libelle()},
            {"ues", std::move(ues)}
        }},

        {"promotion", {
            {"nom", d.promotion.nom()},
            {"etudiants", std::move(etudiants)}
        }},

        {"responsable", versJson(d.responsable)},
        {"agent", versJson(d.agent)},

        {"generateurMatricules", {
            {"annee", d.generateur.annee()},
            {"dernierNumero", d.generateur.dernierNumero()}
        }}
    };
}

// -----------------------------------------------------------------------------
// Conversion du JSON vers une UE
// -----------------------------------------------------------------------------

UE ueDepuisJson(const json& j)
{
    auto evaluation =
        evaluationDepuisJson(j.at("evaluation"));

    return UE{
        j.at("code").get<std::string>(),
        j.at("intitule").get<std::string>(),
        j.at("credits").get<int>(),
        j.at("coefficient").get<double>(),
        std::move(evaluation)
    };
}

// -----------------------------------------------------------------------------
// Conversion du JSON vers un étudiant
// -----------------------------------------------------------------------------

Etudiant etudiantDepuisJson(const json& j, const Semestre& semestre)
{
    Etudiant etudiant{{
        .matricule = Matricule{
            j.at("matricule").get<std::string>()
        },
        .nom = j.at("nom").get<std::string>(),
        .prenom = j.at("prenom").get<std::string>()
    }};

    for (const json& r : j.at("resultats")) {
        const std::string code =
            r.at("ue").get<std::string>();

        auto ue = semestre.chercher(code);

        if (!ue) {
            throw FormatInvalide{
                std::format(
                    "Étudiant {} : UE inconnue {}",
                    etudiant.matricule(),
                    code
                )
            };
        }

        etudiant.enregistrerResultat(
            std::move(ue),
            Note{r.at("note").get<double>()}
        );
    }

    return etudiant;
}

// -----------------------------------------------------------------------------
// Conversion du JSON vers un enseignant
// -----------------------------------------------------------------------------

Enseignant enseignantDepuisJson(const json& j)
{
    const int grade = j.at("grade").get<int>();

    if (grade < 0 ||
        grade > std::to_underlying(Grade::Professeur)) {
        throw FormatInvalide{
            std::format("Grade inconnu : {}", grade)
        };
    }

    Enseignant enseignant{
        {
            .nom = j.at("nom").get<std::string>(),
            .prenom = j.at("prenom").get<std::string>()
        },
        static_cast<Grade>(grade),
        j.at("specialite").get<std::string>()
    };

    if (j.contains("uesAssurees")) {
        for (const std::string& code :
             j.at("uesAssurees").get<std::vector<std::string>>()) {
            enseignant.attribuerUE(code);
        }
    }

    return enseignant;
}

// -----------------------------------------------------------------------------
// Conversion du JSON vers un agent administratif
// -----------------------------------------------------------------------------

Administratif administratifDepuisJson(const json& j)
{
    return Administratif{
        {
            .nom = j.at("nom").get<std::string>(),
            .prenom = j.at("prenom").get<std::string>()
        },
        j.at("service").get<std::string>(),
        j.at("fonction").get<std::string>()
    };
}

// -----------------------------------------------------------------------------
// Reconstruction de toutes les données
// -----------------------------------------------------------------------------

DonneesUIN donneesDepuisJson(const json& j)
{
    if (j.at("format").get<std::string>() != identifiantFormat) {
        throw FormatInvalide{
            "Ce fichier n'est pas un fichier UIN-Campus"
        };
    }

    const int version = j.at("version").get<int>();

    if (version != versionFormat) {
        throw FormatInvalide{
            std::format(
                "Version de format non prise en charge : {}",
                version
            )
        };
    }

    // Reconstruction du semestre.
    const json& js = j.at("semestre");

    Semestre semestre{
        js.at("libelle").get<std::string>()
    };

    for (const json& ue : js.at("ues")) {
        semestre.ajouterUE(ueDepuisJson(ue));
    }

    // Reconstruction de la promotion.
    const json& jp = j.at("promotion");

    Promotion promotion{
        jp.at("nom").get<std::string>()
    };

    for (const json& e : jp.at("etudiants")) {
        promotion.inscrire(
            etudiantDepuisJson(e, semestre)
        );
    }

    // Reconstruction du générateur de matricules.
    const json& jg = j.at("generateurMatricules");

    Matricule::Generateur generateur{
        jg.at("annee").get<int>(),
        jg.at("dernierNumero").get<int>()
    };

    // Vérification de cohérence.
    const bool incoherent =
        std::ranges::any_of(
            promotion.etudiants(),
            [&generateur](const Etudiant& e) {
                return
                    e.matricule().annee() == generateur.annee()
                    && e.matricule().numero()
                       > generateur.dernierNumero();
            }
        );

    if (incoherent) {
        throw FormatInvalide{
            "Générateur de matricules en retard sur les étudiants enregistrés"
        };
    }

    return DonneesUIN{
        .semestre = std::move(semestre),
        .promotion = std::move(promotion),
        .responsable = enseignantDepuisJson(j.at("responsable")),
        .agent = administratifDepuisJson(j.at("agent")),
        .generateur = generateur
    };
}

// -----------------------------------------------------------------------------
// CSV : protection des champs
// -----------------------------------------------------------------------------

std::string champCsv(std::string_view texte)
{
    if (texte.find_first_of(";\"\r\n") ==
        std::string_view::npos) {
        return std::string{texte};
    }

    std::string resultat{"\""};

    for (char c : texte) {
        if (c == '"') {
            resultat += '"';
        }

        resultat += c;
    }

    resultat += '"';

    return resultat;
}

// -----------------------------------------------------------------------------
// CSV : conversion des nombres
// -----------------------------------------------------------------------------

std::string reelCsv(double valeur)
{
    std::string texte = std::format("{:.2f}", valeur);

    std::ranges::replace(texte, '.', ',');

    return texte;
}

} // namespace

// -----------------------------------------------------------------------------
// Sauvegarde JSON
// -----------------------------------------------------------------------------

void sauvegarder(
    const DonneesUIN& donnees,
    const std::filesystem::path& chemin
)
{
    ecrireFichier(
        chemin,
        versJson(donnees).dump(2) + "\n"
    );
}

// -----------------------------------------------------------------------------
// Chargement JSON
// -----------------------------------------------------------------------------

DonneesUIN charger(const std::filesystem::path& chemin)
{
    std::ifstream flux{chemin, std::ios::binary};

    if (!flux) {
        throw FormatInvalide{
            std::format("Impossible d'ouvrir {}", chemin.string())
        };
    }

    try {
        return donneesDepuisJson(json::parse(flux));
    }
    catch (const json::exception& e) {
        throw FormatInvalide{
            std::format(
                "{} : fichier JSON invalide ({})",
                chemin.string(),
                e.what()
            )
        };
    }
    catch (const std::invalid_argument& e) {
        throw FormatInvalide{
            std::format(
                "{} : donnée invalide ({})",
                chemin.string(),
                e.what()
            )
        };
    }
    catch (const ConflitDonnees& e) {
        throw FormatInvalide{
            std::format("{} : {}", chemin.string(), e.what())
        };
    }
}

// -----------------------------------------------------------------------------
// Exportation CSV des notes
// -----------------------------------------------------------------------------

void exporterNotesCsv(
    const Promotion& promotion,
    const std::filesystem::path& chemin
)
{
    std::string contenu{"\xEF\xBB\xBF"};

    contenu += "matricule;nom;prenom;ue;note\n";

    for (const Etudiant& e : promotion.etudiants()) {
        for (const ResultatUE& resultat : e.resultats()) {
            contenu += std::format(
                "{};{};{};{};{}\n",
                champCsv(e.matricule().texte()),
                champCsv(e.nom()),
                champCsv(e.prenom()),
                champCsv(resultat.ue->code()),
                reelCsv(resultat.note.valeur())
            );
        }
    }

    ecrireFichier(chemin, contenu);
}

} // namespace uin