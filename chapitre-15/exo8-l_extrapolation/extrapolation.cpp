// Chapitre 15, exercice 8 : l'extrapolation.
// Prolonger le mouvement d'une personne dont les paquets n'arrivent plus,
// sans puis avec la borne d'extrapolation.
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>

int main() {
    long long borne = 0;
    long long delai = 0;
    long long demiLargeur = 0;
    long long t1 = 0, x1 = 0, t2 = 0, x2 = 0;
    long long m = 0;
    std::cin >> borne >> delai >> demiLargeur >> t1 >> x1 >> t2 >> x2 >> m;

    // La vitesse en nombre à virgule : 60 / 50 vaut 1,2 et non 1.
    const double vitesse = static_cast<double>(x2 - x1) / static_cast<double>(t2 - t1);

    long long dehorsSans = 0;
    long long dehorsAvec = 0;

    for (long long k = 0; k < m; ++k) {
        long long u = 0;
        std::cin >> u;
        const long long silence = u - t2;

        const long long xSans = std::llround(static_cast<double>(x2) + vitesse * static_cast<double>(silence));
        const bool sansDehors = std::llabs(xSans) > demiLargeur;
        if (sansDehors) ++dehorsSans;
        std::cout << u << " SANS " << xSans << ' ' << (sansDehors ? "DEHORS" : "DEDANS") << " AVEC ";

        if (silence > delai) {
            // Plus de nouvelles depuis trop longtemps : on ne dessine plus rien.
            std::cout << "ABSENT\n";
            continue;
        }

        // La borne s'applique au temps écoulé, avant de multiplier par la vitesse.
        const long long silenceBorne = std::min(silence, borne);
        const long long xAvec = std::llround(static_cast<double>(x2) + vitesse * static_cast<double>(silenceBorne));
        const bool avecDehors = std::llabs(xAvec) > demiLargeur;
        if (avecDehors) ++dehorsAvec;
        std::cout << xAvec << ' ' << (avecDehors ? "DEHORS" : "DEDANS") << '\n';
    }

    std::cout << "DEHORS SANS " << dehorsSans << " AVEC " << dehorsAvec << '\n';
    return 0;
}
