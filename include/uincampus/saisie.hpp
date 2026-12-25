#pragma once

#include "uincampus/note.hpp"

#include <expected>
#include <optional>
#include <string>
#include <string_view>

namespace uin {

std::string lireTexte(std::string_view invite);

std::string lireTexteNonVide(std::string_view invite);

int lireEntier(std::string_view invite, int min, int max);

Note lireNote(std::string_view invite);

[[nodiscard]] std::optional<int> versEntier(std::string_view texte);

[[nodiscard]] std::expected<double, std::string> versReel(std::string_view texte);

} // namespace uin