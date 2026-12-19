// Chapitre 15, exercice 1 : le premier paquet.
// Décoder des paquets de 8 octets (identifiant puis compteur, octet de poids fort
// d'abord) et ignorer ceux que l'on a soi-même envoyés.
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

// Lit 4 octets à partir de debut, le premier étant le plus significatif.
static std::uint32_t lireU32(const std::vector<std::uint32_t>& octets, std::size_t debut) {
    std::uint32_t valeur = 0;
    for (std::size_t k = 0; k < 4; ++k) {
        valeur = (valeur << 8) | octets[debut + k];
    }
    return valeur;
}

int main() {
    unsigned long long moi = 0;
    long long nombrePaquets = 0;
    if (!(std::cin >> moi >> nombrePaquets)) {
        std::cout << "RECUS 0 SOI 0 INVALIDES 0\n";
        return 0;
    }

    long long recus = 0;
    long long soi = 0;
    long long invalides = 0;

    for (long long i = 1; i <= nombrePaquets; ++i) {
        long long taille = 0;
        std::cin >> taille;

        std::vector<std::uint32_t> octets;
        for (long long k = 0; k < taille; ++k) {
            std::string hex;
            std::cin >> hex;
            octets.push_back(static_cast<std::uint32_t>(std::stoul(hex, nullptr, 16)) & 0xFFu);
        }

        if (taille != 8) {
            std::cout << i << " INVALIDE\n";
            ++invalides;
            continue;
        }

        const std::uint32_t identifiant = lireU32(octets, 0);
        const std::uint32_t compteur = lireU32(octets, 4);

        if (static_cast<unsigned long long>(identifiant) == moi) {
            std::cout << i << " SOI\n";
            ++soi;
        } else {
            std::cout << i << ' ' << identifiant << ' ' << compteur << '\n';
            ++recus;
        }
    }

    std::cout << "RECUS " << recus << " SOI " << soi << " INVALIDES " << invalides << '\n';
    return 0;
}
