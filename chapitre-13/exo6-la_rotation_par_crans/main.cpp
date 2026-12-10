// Chapitre 13, exercice 6 : la rotation par crans.
// Change l'axe horizontal du manche en crans de rotation, avec un armement :
// un cran au franchissement du seuil, puis plus rien tant qu'on n'a pas
// relache sous la moitie du seuil.
#include <cstdint>
#include <iostream>

int main() {
    int64_t seuil = 0, cran = 0, n = 0;
    std::cin >> seuil >> cran;
    if (!(std::cin >> n) || n <= 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    bool arme = false;   // au depart, le manche n'est pas arme
    int64_t cumul = 0;
    int64_t crans = 0, sansArmement = 0;

    for (int64_t i = 1; i <= n; ++i) {
        int64_t a = 0;
        if (!(std::cin >> a)) {
            break;
        }
        const int64_t absolu = a < 0 ? -a : a;

        int64_t pivot = 0;
        if (!arme && absolu > seuil) {          // un axe egal au seuil ne le franchit pas
            pivot = a > 0 ? cran : -cran;
            arme = true;
        } else if (arme && 2 * absolu < seuil) {
            arme = false;                        // relache sous la moitie du seuil
        }

        if (absolu > seuil) {
            ++sansArmement;
        }
        if (pivot != 0) {
            ++crans;
        }
        cumul += pivot;
        const int64_t lacet = ((cumul % 360) + 360) % 360;   // meme pour un cumul negatif

        std::cout << i << ' ' << pivot << ' ' << lacet << '\n';
    }

    std::cout << "CRANS " << crans << " SANS_ARMEMENT " << sansArmement << '\n';
    return 0;
}
