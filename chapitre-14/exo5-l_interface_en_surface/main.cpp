// Chapitre 14, exercice 5 : l'interface en surface.
// Un rayon part de la main ; on cherche ou il touche un panneau vertical
// pose dans le plan z = zp, et on traduit ce point en pixel de l'image
// de l'interface (colonne depuis la gauche, ligne depuis le haut).
#include <cmath>
#include <cstdio>
#include <iostream>

int main() {
    long long cx = 0;
    long long cy = 0;
    long long zp = 0;
    long long largeur = 0;
    long long hauteur = 0;
    long long pxLargeur = 0;
    long long pxHauteur = 0;
    long long nbRayons = 0;
    if (!(std::cin >> cx >> cy >> zp >> largeur >> hauteur >> pxLargeur >> pxHauteur >> nbRayons)) {
        return 0;
    }

    // Bords du panneau en nombres a virgule : W / 2 peut ne pas etre entier.
    const double bordGauche = static_cast<double>(cx) - static_cast<double>(largeur) / 2.0;
    const double bordHaut = static_cast<double>(cy) + static_cast<double>(hauteur) / 2.0;

    long long touches = 0;
    for (long long i = 1; i <= nbRayons; ++i) {
        long long ox = 0, oy = 0, oz = 0, dx = 0, dy = 0, dz = 0;
        std::cin >> ox >> oy >> oz >> dx >> dy >> dz;

        // Les trois refus, dans l'ordre, avant tout calcul.
        if (oz <= zp) {
            std::printf("%lld DOS\n", i);
            continue;
        }
        if (dz == 0) {
            std::printf("%lld PARALLELE\n", i);
            continue;
        }
        if (dz > 0) {
            std::printf("%lld OPPOSE\n", i);
            continue;
        }

        // Point touche, calcule en nombres a virgule.
        const double t = static_cast<double>(zp - oz) / static_cast<double>(dz);
        const double x = static_cast<double>(ox) + t * static_cast<double>(dx);
        const double y = static_cast<double>(oy) + t * static_cast<double>(dy);

        // u : 0 a gauche, 1 a droite. v : 0 en haut, 1 en bas (y monte, les lignes descendent).
        const double u = (x - bordGauche) / static_cast<double>(largeur);
        const double v = (bordHaut - y) / static_cast<double>(hauteur);

        // Bords droit et bas exclus.
        if (u < 0.0 || u >= 1.0 || v < 0.0 || v >= 1.0) {
            std::printf("%lld HORS\n", i);
            continue;
        }

        const long long col = static_cast<long long>(std::floor(u * static_cast<double>(pxLargeur)));
        const long long lig = static_cast<long long>(std::floor(v * static_cast<double>(pxHauteur)));
        ++touches;
        std::printf("%lld PIXEL %lld %lld\n", i, col, lig);
    }

    std::printf("TOUCHES %lld SUR %lld\n", touches, nbRayons);
    return 0;
}
