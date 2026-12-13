// Chapitre 14, exercice 8 : le decalage oublie.
// Un visiteur se deplace au manche : le deplacement s'ajoute a un decalage
// de monde. L'auditeur AVEC recoit tete + decalage ; l'auditeur SANS recoit
// la tete seule et reste au point de depart. Vu de dessus, en millimetres.
#include <cstdio>
#include <cstdlib>
#include <iostream>

namespace {

struct Vec2 {
    long long x;
    long long z;
};

// Racine carree entiere, arrondie vers le bas, sans passer par les flottants.
long long racineEntiere(long long n) {
    if (n <= 0) {
        return 0;
    }
    long long bas = 0;
    long long haut = 3037000499LL;  // racine du plus grand long long
    while (bas < haut) {
        const long long milieu = bas + (haut - bas + 1) / 2;
        if (milieu <= n / milieu) {
            bas = milieu;
        } else {
            haut = milieu - 1;
        }
    }
    return bas;
}

// Reste positif de la division par 4 : -3 donne 1.
long long ramener(long long k) { return ((k % 4) + 4) % 4; }

Vec2 droiteDe(long long k) {
    const Vec2 droites[4] = {{1, 0}, {0, -1}, {-1, 0}, {0, 1}};
    return droites[k];
}

struct Ecoute {
    long long dist;
    const char* cote;
};

Ecoute ecouter(Vec2 auditeur, Vec2 source, long long k) {
    const Vec2 v = {source.x - auditeur.x, source.z - auditeur.z};
    const Vec2 droite = droiteDe(k);
    const long long r = v.x * droite.x + v.z * droite.z;
    const char* cote = "AXE";
    if (r > 0) {
        cote = "DROITE";
    } else if (r < 0) {
        cote = "GAUCHE";
    }
    return {racineEntiere(v.x * v.x + v.z * v.z), cote};
}

}  // namespace

int main() {
    Vec2 source{};
    long long n = 0;
    if (!(std::cin >> source.x >> source.z >> n)) {
        return 0;
    }

    Vec2 decalage{0, 0};
    long long ecartMax = 0;

    for (long long t = 1; t <= n; ++t) {
        Vec2 tete{};
        long long k = 0;
        Vec2 manche{};
        std::cin >> tete.x >> tete.z >> k >> manche.x >> manche.z;
        k = ramener(k);

        // Le deplacement s'ajoute au decalage avant tout autre calcul.
        decalage.x += manche.x;
        decalage.z += manche.z;

        const Vec2 auditeurAvec = {tete.x + decalage.x, tete.z + decalage.z};
        const Vec2 auditeurSans = tete;  // l'oubli : la tete seule

        const Ecoute avec = ecouter(auditeurAvec, source, k);
        const Ecoute sans = ecouter(auditeurSans, source, k);

        const long long ecart = std::llabs(avec.dist - sans.dist);
        if (ecart > ecartMax) {
            ecartMax = ecart;
        }

        std::printf("%lld AVEC %lld %s SANS %lld %s\n", t, avec.dist, avec.cote, sans.dist, sans.cote);
    }

    std::printf("ECART_MAX %lld\n", ecartMax);
    return 0;
}
