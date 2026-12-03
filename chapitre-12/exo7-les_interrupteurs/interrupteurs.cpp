// Chapitre 12, exercice 7 : les interrupteurs.
// Classe les postes lourds d'un rendu par leur cout, mesure un interrupteur
// a la fois : cout = temps tout allume - temps avec ce seul poste coupe.
// Un cout negatif veut dire que ce poste fait GAGNER du temps.
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

struct Poste {
    std::string nom;
    int64_t cout;
};

int main() {
    int64_t tout = 0;
    long long n = 0;
    if (!(std::cin >> tout >> n)) {
        return 0;
    }
    std::vector<Poste> postes;
    for (long long i = 0; i < n; ++i) {
        Poste p;
        int64_t t = 0;
        if (!(std::cin >> p.nom >> t)) {
            break;
        }
        p.cout = tout - t;
        postes.push_back(p);
    }

    // Du plus cher au moins cher ; a cout egal, l'ordre de l'entree (tri stable).
    std::stable_sort(postes.begin(), postes.end(),
                     [](const Poste &x, const Poste &y) { return x.cout > y.cout; });

    int64_t somme = 0;
    for (size_t r = 0; r < postes.size(); ++r) {
        std::cout << r + 1 << ' ' << postes[r].nom << ' ' << postes[r].cout << '\n';
        somme += postes[r].cout;
    }
    std::cout << "TOTAL " << somme << '\n';
    std::cout << "RESTE " << tout - somme << '\n';
    return 0;
}
