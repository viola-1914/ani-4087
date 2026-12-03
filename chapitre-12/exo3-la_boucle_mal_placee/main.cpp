// Chapitre 12, exercice 3 : la boucle mal placee.
// Une mise a jour de la scene ecrite DANS la boucle des yeux tourne une fois
// par oeil : le pas de temps est applique deux fois en stereo. Diviser le pas
// par deux cache la faute... jusqu'au jour d'un test en mono.
// Positions en micrometres (mm/s x ms). Produits sur 128 bits, division a la
// fin, tronquee vers zero comme en C++.
#include <cstdint>
#include <iostream>
#include <string>

static void Afficher(__int128 valeur) {
    std::cout << static_cast<long long>(valeur);
}

int main() {
    int64_t v = 0, dt = 0, t = 0;
    if (!(std::cin >> v >> dt >> t)) {
        return 0;
    }
    const __int128 attendue = static_cast<__int128>(t) * v * dt;
    std::cout << "ATTENDUE ";
    Afficher(attendue);
    std::cout << '\n';

    long long n = 0;
    std::cin >> n;
    long long fausses = 0;

    for (long long i = 1; i <= n; ++i) {
        int64_t e = 1, k = 1;
        std::string d;
        if (!(std::cin >> e >> d >> k)) {
            break;
        }
        if (k < 1) {
            k = 1;
        }
        const int64_t u = (d == "DEDANS") ? e : 1;   // une mise a jour par oeil si DEDANS
        const __int128 position = static_cast<__int128>(t) * u * v * dt / k;

        const char *verdict = (u == k) ? "JUSTE" : (u > k ? "TROP_VITE" : "TROP_LENT");
        if (u != k) {
            ++fausses;
        }
        std::cout << i << " MAJ " << u << " POSITION ";
        Afficher(position);
        std::cout << ' ' << verdict << '\n';
    }

    std::cout << "FAUSSES " << fausses << '\n';
    return 0;
}
