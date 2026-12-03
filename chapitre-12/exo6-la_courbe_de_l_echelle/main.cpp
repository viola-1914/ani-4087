// Chapitre 12, exercice 6 : la courbe de l'echelle.
// La resolution par oeil n'est jamais ecrite en dur : le systeme la
// recommande (casque : W x H ; simulateur : une moitie de fenetre par oeil),
// et on la multiplie par une echelle. Un modele affine predit le temps carte :
//   gpu = a + b x pixels / 1 000 000
// et l'on garde la plus grande echelle qui tient dans le budget T.
#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::string source;
    int64_t largeur = 0, hauteur = 0;
    if (!(std::cin >> source >> largeur >> hauteur)) {
        return 0;
    }
    if (source == "SIM") {
        largeur = largeur / 2;   // une moitie de fenetre par oeil
    }
    int64_t a = 0, b = 0, budget = 0;
    std::cin >> a >> b >> budget;
    long long n = 0;
    std::cin >> n;

    std::cout << "RECOMMANDE " << largeur << ' ' << hauteur << '\n';

    int64_t meilleure = -1;
    for (long long i = 0; i < n; ++i) {
        int64_t s = 0;
        if (!(std::cin >> s)) {
            break;
        }
        if (s < 20) {
            s = 20;
        }
        if (s > 200) {
            s = 200;
        }
        int64_t w = largeur * s / 100;
        int64_t h = hauteur * s / 100;
        if (w < 64) {
            w = 64;
        }
        if (h < 64) {
            h = 64;
        }
        const int64_t p = w * h;
        // Division tronquee faite a la fin, produit sur 128 bits.
        const int64_t gpu = a + static_cast<int64_t>(static_cast<__int128>(b) * p / 1000000);
        const bool ok = gpu <= budget;
        std::cout << s << ' ' << w << ' ' << h << ' ' << p << ' ' << gpu << (ok ? " OK" : " TROP") << '\n';
        if (ok && s > meilleure) {
            meilleure = s;
        }
    }

    if (meilleure < 0) {
        std::cout << "MEILLEURE AUCUNE\n";
    } else {
        std::cout << "MEILLEURE " << meilleure << '\n';
    }
    return 0;
}
