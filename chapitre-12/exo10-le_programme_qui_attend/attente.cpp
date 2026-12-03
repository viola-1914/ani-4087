// Chapitre 12, exercice 10 : le programme qui attend.
// Applique la table de decision de la performance a des series de mesures :
//   carte seule grande       -> CARTE (pixels, ombres, effets)
//   processeur seul grand    -> PROCESSEUR (ordres, tri, logique)
//   les deux grands          -> LES_DEUX
//   aucun grand, intervalle long -> ATTENTE (vsync, chaine, verrou)
//   aucun grand, intervalle court -> DANS_LE_BUDGET
// Un temps est "grand" quand deux fois sa mediane depasse le budget B.
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

static int64_t Mediane(std::vector<int64_t> colonne) {
    if (colonne.empty()) {
        return 0;
    }
    std::sort(colonne.begin(), colonne.end());
    return colonne[(colonne.size() - 1) / 2];
}

int main() {
    int64_t budget = 0;
    long long r = 0;
    if (!(std::cin >> budget >> r) || r <= 0) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    for (long long s = 0; s < r; ++s) {
        std::string nom;
        long long n = 0;
        if (!(std::cin >> nom >> n)) {
            break;
        }
        std::vector<int64_t> g, c, i;
        for (long long k = 0; k < n; ++k) {
            int64_t vg = 0, vc = 0, vi = 0;
            std::cin >> vg >> vc >> vi;
            g.push_back(vg);
            c.push_back(vc);
            i.push_back(vi);
        }
        const int64_t mg = Mediane(g), mc = Mediane(c), mi = Mediane(i);
        const int64_t cadence = (mi > 0) ? 1000000 / mi : 0;   // vient de l'intervalle

        const bool carteGrande = 2 * mg > budget;
        const bool processeurGrand = 2 * mc > budget;
        const char *verdict = nullptr;
        if (carteGrande && processeurGrand) {
            verdict = "LES_DEUX";
        } else if (carteGrande) {
            verdict = "CARTE";
        } else if (processeurGrand) {
            verdict = "PROCESSEUR";
        } else if (mi > budget) {
            verdict = "ATTENTE";   // personne ne travaille, et la cadence est basse
        } else {
            verdict = "DANS_LE_BUDGET";
        }

        std::cout << nom << " GPU " << mg << " CPU " << mc << " INTERVALLE " << mi << " CADENCE " << cadence
                  << ' ' << verdict << '\n';
    }
    return 0;
}
