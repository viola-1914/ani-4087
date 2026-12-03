// Chapitre 12, exercice 1 : votre premier profil.
// Relit les compteurs d'un renderer image par image, rend la mediane et le
// maximum de chacun (chaque colonne triee seule), puis dit quel processeur
// limite en comparant les MEDIANES des temps carte et processeur.
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>

// Mediane : la valeur a la place (N - 1) / 2 de la colonne triee.
static int64_t Mediane(std::vector<int64_t> colonne) {
    std::sort(colonne.begin(), colonne.end());
    return colonne[(colonne.size() - 1) / 2];
}

static int64_t Maximum(const std::vector<int64_t> &colonne) {
    return *std::max_element(colonne.begin(), colonne.end());
}

int main() {
    long long n = 0;
    if (!(std::cin >> n) || n <= 0) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    const char *noms[5] = {"GPU", "CPU", "ORDRES", "ELIMINES", "LOTS"};
    std::vector<int64_t> colonnes[5];
    for (long long i = 0; i < n; ++i) {
        int64_t valeurs[5] = {0, 0, 0, 0, 0};
        if (!(std::cin >> valeurs[0] >> valeurs[1] >> valeurs[2] >> valeurs[3] >> valeurs[4])) {
            break;
        }
        for (int k = 0; k < 5; ++k) {
            colonnes[k].push_back(valeurs[k]);
        }
    }
    if (colonnes[0].empty()) {
        std::cout << "AUCUNE MESURE\n";
        return 0;
    }

    int64_t medianes[5] = {0, 0, 0, 0, 0};
    for (int k = 0; k < 5; ++k) {
        medianes[k] = Mediane(colonnes[k]);
        std::cout << noms[k] << " MEDIANE " << medianes[k] << " MAX " << Maximum(colonnes[k]) << '\n';
    }

    if (medianes[0] > medianes[1]) {
        std::cout << "LIMITE CARTE\n";
    } else if (medianes[1] > medianes[0]) {
        std::cout << "LIMITE PROCESSEUR\n";
    } else {
        std::cout << "LIMITE EGALITE\n";
    }
    return 0;
}
