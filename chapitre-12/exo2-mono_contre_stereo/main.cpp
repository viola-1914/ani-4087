// Chapitre 12, exercice 2 : mono contre stereo.
// Calcule le cout d'une image pour un oeil, puis pour deux, en ne doublant
// que ce qui depend du point de vue (V). Ce qui se fait une fois par trame
// (U) reste hors de la boucle des yeux. Calcul sur 64 bits.
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

int main() {
    long long n = 0;
    if (!(std::cin >> n) || n < 0) {
        n = 0;
    }

    int64_t mono = 0;
    int64_t stereo = 0;
    std::vector<std::string> doublent;

    for (long long i = 0; i < n; ++i) {
        std::string nom, p;
        int64_t coutTache = 0;
        if (!(std::cin >> nom >> coutTache >> p)) {
            break;
        }
        mono += coutTache;
        if (p == "V") {
            stereo += 2 * coutTache;    // une fois par oeil
            doublent.push_back(nom);
        } else {
            stereo += coutTache;        // une seule fois par trame
        }
    }

    const int64_t naif = 2 * mono;  // toute la trame dans la boucle des yeux

    std::cout << "MONO " << mono << '\n';
    std::cout << "STEREO " << stereo << '\n';
    if (mono == 0) {
        std::cout << "RAPPORT AUCUN\n";
    } else {
        // Produit sur 128 bits pour ne pas deborder ; division tronquee.
        const __int128 rapport = static_cast<__int128>(stereo) * 100 / mono;
        std::cout << "RAPPORT " << static_cast<int64_t>(rapport) << '\n';
    }
    std::cout << "NAIF " << naif << '\n';
    std::cout << "ECONOMIE " << naif - stereo << '\n';
    std::cout << "DOUBLENT";
    if (doublent.empty()) {
        std::cout << " AUCUN";
    }
    for (const std::string &nom : doublent) {
        std::cout << ' ' << nom;
    }
    std::cout << '\n';
    return 0;
}
