#include "uincampus/poste.hpp"
#include <stdexcept>
#include <utility>

namespace uin {
Poste::Poste(IdPoste id, std::string marque, std::string modele)

    : id_(std::move(id)), marque_(std::move(marque)), modele_(std::move(modele)),
      etat_(EtatPoste::Disponible)
{
    if (id_.empty() || marque_.empty() || modele_.empty()) {
        throw std::invalid_argument("L'identifiant, la marque et le modele sont obligatoires.");
    }
}

IdPoste Poste::getId() const
{
    return id_;
}

std::string Poste::getMarque() const

{
    return marque_;
}

std::string Poste::getModele() const

{
    return modele_;
}

EtatPoste Poste::getEtat() const
{
    return etat_;
}

void Poste::changerEtat(EtatPoste nouvelEtat)
{
    etat_ = nouvelEtat;
}

} // namespace uin