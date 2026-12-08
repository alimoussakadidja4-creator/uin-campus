# UIN-Campus

Système de gestion académique de l'UIN (projet du cours de POO en C++ moderne).

## Versions des outils utilisés

- g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0
- Ubuntu clang version 21.1.8 (6ubuntu1)
- cmake version 4.2.3
- ninja 1.13.2
- GNU gdb (Ubuntu 17.1-2ubuntu1) 17.1
- git version 2.53.0

## Construire et exécuter

    cmake --preset debug
    cmake --build --preset debug
    ./build/debug/app/uin-campus

## Options de la ligne de commande

    ./build/debug/app/uin-campus --version
    ./build/debug/app/uin-campus --aide

## Organisation du code

- include/uincampus/ : interface publique (uincampus.hpp regroupe tout)
- src/ : bibliothèque uincampus_core (alias uin::core)
  - version : version et informations de construction (config.hpp généré par CMake)
  - regles : barème, seuils des mentions
  - saisie : saisie robuste au clavier
  - calculs : moyennes et statistiques
  - note, ue, etudiant : classes métier
  - matricule : matricule au format UIN-AAAA-NNN et son générateur
  - promotion : ensemble d'étudiants, inscription par déplacement, classement avec ex æquo
- app/main.cpp : saisie d'une promotion et affichage des relevés et du classement

## Historique

Un commit par étape du cours : chapitre 3 (règles, saisie), 4 (calculs), 5 (span, array,
options), 6 (restructuration CMake), 7 (Note, UE, Etudiant), 8 (constructeurs),
9 (Promotion, déplacement), 10 (Matricule, classement).
