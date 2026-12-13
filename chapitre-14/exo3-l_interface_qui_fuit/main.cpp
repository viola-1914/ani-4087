// Chapitre 14, exercice 3 : l'interface qui fuit.
// Le meme visiteur essaie de regarder un compteur, ancre au monde (M)
// puis ancre a la tete (T). Ancre a la tete, l'ecart ne fond jamais.
#include <cstdio>
#include <cstdlib>
#include <iostream>

namespace {

// Pas de rotation tire de l'ecart vu : moitie tronquee vers zero
// (la division entiere du C++ le fait deja), au moins 1 en valeur absolue.
long long pasDepuis(long long ecart) {
    long long pas = ecart / 2;
    if (pas == 0 && ecart != 0) {
        pas = (ecart > 0) ? 1 : -1;
    }
    return pas;
}

}  // namespace

int main() {
    long long a = 0;
    long long tolerance = 0;
    long long essais = 0;
    if (!(std::cin >> a >> tolerance >> essais)) {
        return 0;
    }

    long long lacetM = 0;
    long long lacetT = 0;
    long long ecartM = a;
    const long long ecartT = a;  // ancre a la tete : ne depend pas du lacet

    long long luMonde = -1;
    long long luTete = -1;

    for (long long t = 0; t <= essais; ++t) {
        if (t > 0) {
            lacetM += pasDepuis(ecartM);
            ecartM = a - lacetM;
            lacetT += pasDepuis(ecartT);
        }

        if (luMonde < 0 && std::llabs(ecartM) <= tolerance) {
            luMonde = t;
        }
        if (luTete < 0 && std::llabs(ecartT) <= tolerance) {
            luTete = t;
        }

        std::printf("%lld %lld %lld %lld %lld\n", t, lacetM, ecartM, lacetT, ecartT);
    }

    if (luMonde >= 0) {
        std::printf("MONDE LU %lld\n", luMonde);
    } else {
        std::printf("MONDE JAMAIS\n");
    }
    if (luTete >= 0) {
        std::printf("TETE LU %lld\n", luTete);
    } else {
        std::printf("TETE JAMAIS\n");
    }
    return 0;
}
