// Chapitre 12, exercice 4 : les boites englobantes.
// Elimine, vue de dessus, les objets hors du champ d'une camera (un angle
// droit et un fond) par leurs boites englobantes : d'abord des boites justes,
// dans l'espace du monde, puis des boites oubliees, laissees a l'origine.
// Un objet est elimine si ses quatre coins sont dehors d'un MEME bord.
#include <cstdint>
#include <iostream>
#include <vector>

struct Boite {
    int64_t minX, maxX, minZ, maxZ;
};

struct Vue {
    int64_t cx, cz;
    int k;
};

// Tourne (x, z) de k quarts de tour, apres avoir retranche la camera.
static void Tourner(int64_t x, int64_t z, int k, int64_t &ox, int64_t &oz) {
    switch (((k % 4) + 4) % 4) {
        case 1: ox = z; oz = -x; break;
        case 2: ox = -x; oz = -z; break;
        case 3: ox = -z; oz = x; break;
        default: ox = x; oz = z; break;
    }
}

static bool Eliminee(const Boite &b, const Vue &vue, int64_t fond) {
    const int64_t coinsX[4] = {b.minX, b.maxX, b.maxX, b.minX};
    const int64_t coinsZ[4] = {b.minZ, b.minZ, b.maxZ, b.maxZ};
    bool tousDroite = true, tousGauche = true, tousFond = true;
    for (int c = 0; c < 4; ++c) {
        int64_t x = 0, z = 0;
        Tourner(coinsX[c] - vue.cx, coinsZ[c] - vue.cz, vue.k, x, z);
        if (!(x + z > 0)) {
            tousDroite = false;
        }
        if (!(z - x > 0)) {
            tousGauche = false;
        }
        if (!(z < -fond)) {
            tousFond = false;
        }
    }
    return tousDroite || tousGauche || tousFond;
}

int main() {
    int64_t fond = 0;
    long long nbVues = 0;
    if (!(std::cin >> fond >> nbVues) || nbVues <= 0) {
        std::cout << "AUCUNE VUE\n";
        return 0;
    }
    std::vector<Vue> vues;
    for (long long i = 0; i < nbVues; ++i) {
        Vue v{0, 0, 0};
        long long k = 0;
        std::cin >> v.cx >> v.cz >> k;
        v.k = static_cast<int>(((k % 4) + 4) % 4);
        vues.push_back(v);
    }

    long long nbObjets = 0;
    std::cin >> nbObjets;
    std::vector<Boite> justes, oubliees;
    for (long long i = 0; i < nbObjets; ++i) {
        int64_t x = 0, z = 0, hx = 0, hz = 0;
        if (!(std::cin >> x >> z >> hx >> hz)) {
            break;
        }
        justes.push_back({x - hx, x + hx, z - hz, z + hz});
        oubliees.push_back({-hx, hx, -hz, hz});   // la position a ete oubliee
    }

    for (size_t j = 0; j < vues.size(); ++j) {
        long long elimJustes = 0, elimOubli = 0;
        for (size_t i = 0; i < justes.size(); ++i) {
            if (Eliminee(justes[i], vues[j], fond)) {
                ++elimJustes;
            }
            if (Eliminee(oubliees[i], vues[j], fond)) {
                ++elimOubli;
            }
        }
        const long long total = static_cast<long long>(justes.size());
        std::cout << "VUE " << j + 1 << " JUSTE ELIMINES " << elimJustes << " DESSINES " << total - elimJustes << '\n';
        std::cout << "VUE " << j + 1 << " OUBLI ELIMINES " << elimOubli << " DESSINES " << total - elimOubli << '\n';
    }
    return 0;
}
