// Chapitre 13, exercice 7 : le vignettage.
// Ferme et rouvre un vignettage peu a peu, image par image, selon la vitesse,
// sans jamais sauter d'un coup a la cible.
#include <cstdint>
#include <iostream>

int main() {
    int64_t vmax = 1, fMax = 0, pf = 1, po = 1, hz = 1, n = 0;
    std::cin >> vmax >> fMax >> pf >> po >> hz >> n;

    int64_t c = 0;            // fermeture, en milliemes
    int64_t maximum = 0;
    int64_t assombries = 0;

    for (int64_t i = 1; i <= n; ++i) {
        int64_t vitesse = 0;
        if (!(std::cin >> vitesse)) {
            break;
        }
        if (vitesse > vmax) {
            vitesse = vmax;   // bornee a vmax
        }
        const int64_t cible = fMax * vitesse / vmax;   // tronquee

        if (cible > c) {
            c = (c + pf < cible) ? c + pf : cible;     // monte, sans depasser la cible
        } else if (cible < c) {
            c = (c - po > cible) ? c - po : cible;     // descend, sans passer sous la cible
        }

        if (c > maximum) {
            maximum = c;
        }
        if (c > 0) {
            ++assombries;
        }
        std::cout << i << ' ' << cible << ' ' << c << '\n';
    }

    const int64_t imagesFermeture = (fMax + pf - 1) / pf;   // arrondi superieur
    const int64_t imagesOuverture = (fMax + po - 1) / po;
    std::cout << "FERMETURE " << imagesFermeture << " IMAGES "
              << imagesFermeture * 1000 / hz << " MS\n";
    std::cout << "OUVERTURE " << imagesOuverture << " IMAGES "
              << imagesOuverture * 1000 / hz << " MS\n";
    std::cout << "MAX " << maximum << " IMAGES_ASSOMBRIES " << assombries << '\n';
    return 0;
}
