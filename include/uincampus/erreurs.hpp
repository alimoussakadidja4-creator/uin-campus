#pragma once

#include <stdexcept>
#include <type_traits>

namespace uin {

/// Classe de base des erreurs métier de UIN-Campus.
class ErreurUIN : public std::runtime_error {
  public:
    using std::runtime_error::runtime_error;
};

/// Une donnée existe déjà.
class ConflitDonnees final : public ErreurUIN {
  public:
    using ErreurUIN::ErreurUIN;
};

/// Une capacité maximale est atteinte.
class CapaciteAtteinte final : public ErreurUIN {
  public:
    using ErreurUIN::ErreurUIN;
};

/// La saisie a été interrompue.
class SaisieInterrompue final : public ErreurUIN {
  public:
    SaisieInterrompue() : ErreurUIN{"Saisie interrompue : fin de l'entrée"} {}
};

static_assert(std::is_nothrow_copy_constructible_v<ConflitDonnees>);
static_assert(std::is_nothrow_copy_constructible_v<SaisieInterrompue>);

} // namespace uin