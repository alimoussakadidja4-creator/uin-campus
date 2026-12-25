# Bibliothèque métier UIN-Campus
add_library(uincampus_core
    version.cpp
    regles.cpp
    saisie.cpp
    calculs.cpp
    note.cpp
    ue.cpp
    etudiant.cpp
    matricule.cpp
    promotion.cpp
    semestre.cpp
    personne.cpp
    enseignant.cpp
    administratif.cpp
    evaluation.cpp
    poste.cpp
    laboratoire.cpp
    creneau.cpp
    persistence.cpp
)

# Alias de la bibliothèque
add_library(uin::core ALIAS uincampus_core)

# Répertoires des fichiers d'en-tête
target_include_directories(uincampus_core
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
    PRIVATE
        ${CMAKE_CURRENT_BINARY_DIR}/generated
)

# Standard C++
target_compile_features(uincampus_core PUBLIC cxx_std_23)

# Dépendances
target_link_libraries(uincampus_core
    PRIVATE
        uincampus_options
        nlohmann_json::nlohmann_json
)