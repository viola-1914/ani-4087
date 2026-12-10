// Chapitre 13, exercice 4 : le pas de temps non borne.
// Distance parcourue au manche, avec et sans borne sur le pas de temps.
// Vitesse en mm/s multipliee par des ms : le resultat est en micrometres.
#include <cstdint>
#include <iostream>

struct Bilan {
    int64_t distance = 0;
    int64_t saut = 0;      // plus grande valeur absolue d'un deplacement
    int64_t image = 0;     // premiere image qui l'atteint (0 : aucune)

    void ajouter(int64_t deplacement, int64_t i) {
        distance += deplacement;
        const int64_t absolu = deplacement < 0 ? -deplacement : deplacement;
        if (absolu > saut) {   // strictement plus grand : on garde la premiere image
            saut = absolu;
            image = i;
        }
    }
};

static void afficher(const char *nom, const Bilan &b) {
    std::cout << nom << " DISTANCE " << b.distance << " SAUT " << b.saut << " IMAGE ";
    if (b.saut == 0) {
        std::cout << "AUCUNE";
    } else {
        std::cout << b.image;
    }
    std::cout << '\n';
}

int main() {
    int64_t v = 0, borne = 0, remplacement = 0;
    int64_t t0 = 0, n = 0;
    if (!(std::cin >> v >> borne >> remplacement >> t0 >> n) || n <= 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    Bilan sans, avec;
    int64_t remplaces = 0;
    int64_t precedent = t0;   // le premier pas part de t0

    for (int64_t i = 1; i <= n; ++i) {
        int64_t t = 0, p = 0;
        if (!(std::cin >> t >> p)) {
            break;
        }
        const int64_t pas = t - precedent;
        precedent = t;

        int64_t pasBorne = pas;
        if (pas < 0 || pas > borne) {   // un pas egal a B, ou nul, est garde
            pasBorne = remplacement;
            ++remplaces;                 // compte meme manche lache
        }

        sans.ajouter(v * pas * p, i);
        avec.ajouter(v * pasBorne * p, i);
    }

    afficher("SANS_BORNE", sans);
    afficher("AVEC_BORNE", avec);
    std::cout << "REMPLACES " << remplaces << '\n';
    return 0;
}
