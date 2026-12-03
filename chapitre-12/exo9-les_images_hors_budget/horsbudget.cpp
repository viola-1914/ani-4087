// Chapitre 12, exercice 9 : les images hors budget.
// Resume une serie de temps par image comme il faut : moyenne (pour
// montrer ce qu'elle cache), mediane, maximum, et surtout le nombre d'images
// hors budget, leur histogramme, et la plus longue serie consecutive.
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <vector>

// Multiple de l juste inferieur ou egal a v (division vers le bas).
static int64_t Plancher(int64_t v, int64_t l) {
    int64_t q = v / l;
    if ((v % l != 0) && ((v < 0) != (l < 0))) {
        --q;
    }
    return q * l;
}

int main() {
    int64_t budget = 0, largeur = 1;
    long long n = 0;
    if (!(std::cin >> budget >> largeur >> n) || n <= 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }
    if (largeur < 1) {
        largeur = 1;
    }
    std::vector<int64_t> temps;
    for (long long i = 0; i < n; ++i) {
        int64_t t = 0;
        if (!(std::cin >> t)) {
            break;
        }
        temps.push_back(t);
    }
    if (temps.empty()) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }
    const int64_t nb = static_cast<int64_t>(temps.size());

    int64_t somme = 0;
    int64_t hors = 0;
    for (int64_t t : temps) {
        somme += t;
        if (t > budget) {
            ++hors;          // strictement plus long : egal au budget n'est pas hors budget
        }
    }
    std::vector<int64_t> tries = temps;
    std::sort(tries.begin(), tries.end());

    std::cout << "MOYENNE " << somme / nb << '\n';
    std::cout << "MEDIANE " << tries[static_cast<size_t>((nb - 1) / 2)] << '\n';
    std::cout << "MAX " << tries.back() << '\n';
    std::cout << "HORS_BUDGET " << hors << '\n';
    std::cout << "POUR_MILLE " << hors * 1000 / nb << '\n';

    // Histogramme : classes [a, a + L), vides comprises, jusqu'a celle du maximum.
    const int64_t debut = Plancher(tries.front(), largeur);
    for (int64_t a = debut; a <= tries.back(); a += largeur) {
        int64_t compte = 0;
        for (int64_t t : tries) {
            if (t >= a && t < a + largeur) {
                ++compte;
            }
        }
        std::cout << "HISTO " << a << ' ' << compte << '\n';
    }

    // Plus longue serie d'images hors budget consecutives (la premiere a egalite).
    int64_t meilleure = 0, debutMeilleure = 0, courante = 0, debutCourante = 0;
    for (int64_t i = 0; i < nb; ++i) {
        if (temps[static_cast<size_t>(i)] > budget) {
            if (courante == 0) {
                debutCourante = i + 1;
            }
            ++courante;
            if (courante > meilleure) {
                meilleure = courante;
                debutMeilleure = debutCourante;
            }
        } else {
            courante = 0;
        }
    }
    if (meilleure == 0) {
        std::cout << "SERIE 0\n";
    } else {
        std::cout << "SERIE " << meilleure << " DEBUT " << debutMeilleure << '\n';
    }
    return 0;
}
