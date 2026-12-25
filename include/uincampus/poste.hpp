#pragma once

#include <string>

namespace uin {

enum class EtatPoste { Disponible, Occupe, EnPanne, EnMaintenance };

using IdPoste = std::string;

class Poste {
  private:
    IdPoste id_;
    std::string marque_;
    std::string modele_;
    EtatPoste etat_;

  public:
    Poste(IdPoste id, std::string marque, std::string modele);
    [[nodiscard]] IdPoste getId() const;
    [[nodiscard]] std::string getMarque() const;
    [[nodiscard]] std::string getModele() const;
    [[nodiscard]] EtatPoste getEtat() const;

    void changerEtat(EtatPoste nouvelEtat);
};

} // namespace uin
