// Chapitre 14, exercice 4 : les quatre ancrages.
// Pour chaque image, calcule ou se trouve un panneau ancre au monde,
// au corps, a la main ou a la tete (vu de dessus, en millimetres),
// et dit s'il est dans la vue de la tete.
#include <cstdio>
#include <cstdlib>
#include <iostream>

namespace {

struct Vec2 {
    long long x;
    long long z;
};

// Reste positif de la division par 4 : -3 donne 1.
long long ramener(long long lacet) {
    return ((lacet % 4) + 4) % 4;
}

// Tourne un decalage local de k quarts de tour (k deja entre 0 et 3).
Vec2 tourner(Vec2 v, long long k) {
    switch (k) {
        case 1: return {v.z, -v.x};
        case 2: return {-v.x, -v.z};
        case 3: return {-v.z, v.x};
        default: return v;
    }
}

Vec2 avantDe(long long k) {
    const Vec2 avants[4] = {{0, -1}, {-1, 0}, {0, 1}, {1, 0}};
    return avants[k];
}

Vec2 droiteDe(long long k) {
    const Vec2 droites[4] = {{1, 0}, {0, -1}, {-1, 0}, {0, 1}};
    return droites[k];
}

long long scalaire(Vec2 a, Vec2 b) { return a.x * b.x + a.z * b.z; }

// VU si le panneau est devant (F > 0) et dans le cone de 90 degres (|G| <= F).
bool estVu(Vec2 tete, long long lacetTete, Vec2 panneau) {
    const Vec2 v = {panneau.x - tete.x, panneau.z - tete.z};
    const long long f = scalaire(v, avantDe(lacetTete));
    const long long g = scalaire(v, droiteDe(lacetTete));
    return f > 0 && std::llabs(g) <= f;
}

}  // namespace

int main() {
    Vec2 monde{};
    Vec2 corps{};
    Vec2 teteLocal{};
    Vec2 mainLocal{};
    long long n = 0;
    if (!(std::cin >> monde.x >> monde.z >> corps.x >> corps.z >> teteLocal.x >> teteLocal.z
                   >> mainLocal.x >> mainLocal.z >> n)) {
        return 0;
    }

    const char* noms[4] = {"MONDE", "CORPS", "MAIN", "TETE"};
    long long vus[4] = {0, 0, 0, 0};

    for (long long t = 1; t <= n; ++t) {
        Vec2 tete{};
        Vec2 main{};
        long long kTete = 0;
        long long kMain = 0;
        std::cin >> tete.x >> tete.z >> kTete >> main.x >> main.z >> kMain;
        kTete = ramener(kTete);
        kMain = ramener(kMain);

        const Vec2 decalMain = tourner(mainLocal, kMain);   // tourne avec la main
        const Vec2 decalTete = tourner(teteLocal, kTete);   // tourne avec la tete

        Vec2 places[4];
        places[0] = monde;                                         // fixe dans le lieu
        places[1] = {tete.x + corps.x, tete.z + corps.z};          // suit la position, pas le lacet
        places[2] = {main.x + decalMain.x, main.z + decalMain.z};
        places[3] = {tete.x + decalTete.x, tete.z + decalTete.z};

        for (int i = 0; i < 4; ++i) {
            const bool vu = estVu(tete, kTete, places[i]);
            if (vu) {
                ++vus[i];
            }
            std::printf("%lld %s %lld %lld %s\n", t, noms[i], places[i].x, places[i].z, vu ? "VU" : "HORS");
        }
    }

    std::printf("VU MONDE %lld CORPS %lld MAIN %lld TETE %lld\n", vus[0], vus[1], vus[2], vus[3]);
    return 0;
}
