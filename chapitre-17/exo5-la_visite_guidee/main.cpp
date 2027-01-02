// Chapitre 17, exercice 5 : la visite guidee.
// Chaque zone declenche son commentaire quand le visiteur y entre, une seule
// fois par passage : elle ne se rearme qu'une fois le visiteur parti au-dela
// du rayon plus la marge. Un seul commentaire joue a la fois ; les autres
// attendent dans une file, dans leur ordre d'arrivee.

#include <cstdint>
#include <deque>
#include <iostream>
#include <string>
#include <vector>

struct Zone {
    std::string nom;
    std::int64_t x = 0, z = 0, r = 0, d = 0;
    bool armee = true;
    bool dedansAvant = false;
};

int main() {
    std::int64_t Z = 0, M = 0;
    if (!(std::cin >> Z >> M)) {
        std::cout << "DECLENCHES 0 SANS_MARGE 0 EN_ATTENTE 0\n";
        return 0;
    }
    std::vector<Zone> zones;
    for (std::int64_t i = 0; i < Z; ++i) {
        Zone zone;
        if (!(std::cin >> zone.nom >> zone.x >> zone.z >> zone.r >> zone.d)) break;
        zones.push_back(zone);
    }

    std::int64_t N = 0;
    if (!(std::cin >> N)) N = 0;

    std::deque<std::size_t> file;     // zones qui attendent leur tour
    long enCours = -1;                // zone dont le commentaire joue
    std::int64_t fin = 0;             // instant de fin de ce commentaire
    std::int64_t declenches = 0;
    std::int64_t sansMarge = 0;

    for (std::int64_t i = 0; i < N; ++i) {
        std::int64_t t = 0, px = 0, pz = 0;
        if (!(std::cin >> t >> px >> pz)) break;

        // 1. D'abord, terminer le commentaire en cours si sa fin est atteinte,
        //    puis lancer le premier de la file.
        if (enCours >= 0 && fin <= t) {
            std::cout << t << " FIN " << zones[static_cast<std::size_t>(enCours)].nom << '\n';
            enCours = -1;
        }
        if (enCours < 0 && !file.empty()) {
            std::size_t suivante = file.front();
            file.pop_front();
            enCours = static_cast<long>(suivante);
            fin = t + zones[suivante].d;
            std::cout << t << " DEBUT " << zones[suivante].nom << '\n';
        }

        // 2. Ensuite, zone par zone, dans l'ordre de l'entree.
        for (std::size_t k = 0; k < zones.size(); ++k) {
            Zone& zone = zones[k];
            std::int64_t dx = px - zone.x;
            std::int64_t dz = pz - zone.z;
            std::int64_t d2 = dx * dx + dz * dz;
            std::int64_t limite = zone.r + M;
            bool dedans = d2 <= zone.r * zone.r;
            bool loin = d2 > limite * limite;

            // Ce que compterait un declenchement sans marge : chaque entree.
            if (dedans && !zone.dedansAvant) ++sansMarge;
            zone.dedansAvant = dedans;

            if (zone.armee && dedans) {
                zone.armee = false;
                ++declenches;
                if (enCours < 0) {
                    enCours = static_cast<long>(k);
                    fin = t + zone.d;
                    std::cout << t << " DEBUT " << zone.nom << '\n';
                } else {
                    file.push_back(k);
                    std::cout << t << " ATTENTE " << zone.nom << '\n';
                }
            } else if (!zone.armee && loin) {
                zone.armee = true;
            }
        }
    }

    std::cout << "DECLENCHES " << declenches << " SANS_MARGE " << sansMarge
              << " EN_ATTENTE " << file.size() << '\n';
    return 0;
}
