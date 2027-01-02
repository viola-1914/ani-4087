// Chapitre 17, exercice 6 : le simulateur de conduite.
// Pour chaque profil, on cherche les pas ou la vue et l'oreille interne se
// contredisent : les yeux voient la voiture accelerer ou tourner, le corps
// assis ne sent rien. Ce qui rend malade, c'est la plus longue suite de pas
// en conflit, pas le total ni la brutalite d'un seul pas.

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::int64_t D = 0, A = 0, R = 0, L = 0;
    if (!(std::cin >> D >> A >> R >> L)) return 0;
    int P = 0;
    if (!(std::cin >> P)) P = 0;

    int penibles = 0;
    int lus = 0;
    for (int k = 0; k < P; ++k) {
        std::string nom;
        int N = 0;
        if (!(std::cin >> nom >> N)) break;
        std::vector<std::int64_t> vitesse(static_cast<std::size_t>(N), 0);
        std::vector<std::int64_t> rotation(static_cast<std::size_t>(N), 0);
        for (auto& v : vitesse) std::cin >> v;
        for (auto& r : rotation) std::cin >> r;
        ++lus;

        int conflits = 0, accelere = 0, tourne = 0;
        int suite = 0, plusLongue = 0;
        for (std::size_t i = 0; i < vitesse.size(); ++i) {
            // Accelere : l'ecart de vitesse en cm/s, ramene au pas en ms,
            // depasse le seuil. Le premier pas n'a pas de precedent.
            bool acc = false;
            if (i > 0) {
                std::int64_t ecart = std::llabs(vitesse[i] - vitesse[i - 1]);
                acc = ecart * 1000 > A * D;
            }
            // Tourne : une rotation a gauche est negative.
            bool tour = std::llabs(rotation[i]) > R;

            if (acc) ++accelere;
            if (tour) ++tourne;
            if (acc || tour) {
                ++conflits;
                ++suite;
                if (suite > plusLongue) plusLongue = suite;
            } else {
                suite = 0;
            }
        }

        std::int64_t c = conflits * D;
        std::int64_t p = plusLongue * D;
        bool penible = p > L;
        if (penible) ++penibles;
        std::cout << nom << " CONFLIT " << c << " PLUS_LONG " << p << " ACCELERE " << accelere
                  << " TOURNE " << tourne << " VERDICT " << (penible ? "PENIBLE" : "SUPPORTABLE") << '\n';
    }

    std::cout << "PENIBLES " << penibles << " SUR " << lus << '\n';
    return 0;
}
