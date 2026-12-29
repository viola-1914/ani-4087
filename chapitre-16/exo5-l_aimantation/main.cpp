// Chapitre 16, exercice 5 : l'aimantation.
// Chaque coin d'un mur AIMANTE est arrondi au multiple du pas le plus proche
// (à égalité, on s'éloigne de zéro). Un mur LIBRE reste tel quel. Les murs
// forment une boucle : on compte les joints fermés et la plus grande fente.
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

struct Mur {
    long long x1 = 0;
    long long z1 = 0;
    long long x2 = 0;
    long long z2 = 0;
};

// Multiple de pas le plus proche de v, en entiers. À égalité, loin de zéro.
static long long aimanter(long long v, long long pas) {
    long long signe = (v < 0) ? -1 : 1;
    long long absolu = (v < 0) ? -v : v;
    long long quotient = absolu / pas;
    long long reste = absolu % pas;
    if (2 * reste >= pas) {
        ++quotient;
    }
    return signe * quotient * pas;
}

// Racine carrée entière, arrondie vers le bas, sans erreur d'arrondi.
static long long racineEntiere(long long n) {
    if (n <= 0) {
        return 0;
    }
    long long r = static_cast<long long>(std::sqrt(static_cast<double>(n)));
    while (r > 0 && r * r > n) {
        --r;
    }
    while ((r + 1) * (r + 1) <= n) {
        ++r;
    }
    return r;
}

int main() {
    long long pas = 1;
    long long nombre = 0;
    if (!(std::cin >> pas >> nombre)) {
        nombre = 0;
    }
    if (pas <= 0) {
        pas = 1;
    }

    std::vector<Mur> murs;
    for (long long i = 1; i <= nombre; ++i) {
        std::string mode;
        Mur mur;
        if (!(std::cin >> mode >> mur.x1 >> mur.z1 >> mur.x2 >> mur.z2)) {
            break;
        }
        if (mode == "AIMANTE") {
            mur.x1 = aimanter(mur.x1, pas);
            mur.z1 = aimanter(mur.z1, pas);
            mur.x2 = aimanter(mur.x2, pas);
            mur.z2 = aimanter(mur.z2, pas);
        }
        murs.push_back(mur);
        std::cout << i << ' ' << mur.x1 << ' ' << mur.z1 << ' ' << mur.x2 << ' ' << mur.z2
                  << '\n';
    }

    // Joint i : fin du mur i et début du mur suivant ; le dernier rejoint le premier.
    long long joints = 0;
    long long fenteMax = 0;
    std::size_t total = murs.size();
    for (std::size_t i = 0; i < total; ++i) {
        const Mur& courant = murs[i];
        const Mur& suivant = murs[(i + 1) % total];
        long long ex = suivant.x1 - courant.x2;
        long long ez = suivant.z1 - courant.z2;
        if (ex == 0 && ez == 0) {
            ++joints;
        }
        long long fente = racineEntiere(ex * ex + ez * ez);
        if (fente > fenteMax) {
            fenteMax = fente;
        }
    }

    std::cout << "JOINTS " << joints << " SUR " << total << '\n';
    std::cout << "FENTE_MAX " << fenteMax << '\n';
    return 0;
}
