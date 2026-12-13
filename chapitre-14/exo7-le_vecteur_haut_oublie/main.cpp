// Chapitre 14, exercice 7 : le vecteur haut oublie.
// La droite de l'auditeur se deduit de l'avant et du haut (r = f x u).
// Sans haut, ou avec un haut parallele a l'avant, il n'y a pas de droite.
// Tout se calcule en entiers.
#include <cstdio>
#include <iostream>

namespace {

struct Vec3 {
    long long x;
    long long y;
    long long z;
};

long long scalaire(const Vec3& a, const Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// Produit vectoriel, dans l'ordre avant puis haut : u x f donnerait la gauche.
Vec3 vectoriel(const Vec3& f, const Vec3& u) {
    return {f.y * u.z - f.z * u.y, f.z * u.x - f.x * u.z, f.x * u.y - f.y * u.x};
}

bool estNul(const Vec3& v) { return v.x == 0 && v.y == 0 && v.z == 0; }

const char* signe(long long valeur, const char* positif, const char* negatif, const char* nul) {
    if (valeur > 0) {
        return positif;
    }
    if (valeur < 0) {
        return negatif;
    }
    return nul;
}

}  // namespace

int main() {
    long long n = 0;
    if (!(std::cin >> n)) {
        return 0;
    }

    long long incomplets = 0;
    for (long long i = 1; i <= n; ++i) {
        Vec3 f{};
        Vec3 u{};
        Vec3 s{};
        std::cin >> f.x >> f.y >> f.z >> u.x >> u.y >> u.z >> s.x >> s.y >> s.z;

        const Vec3 r = vectoriel(f, u);

        // La droite nulle se teste avant de chercher un cote.
        const char* cote = estNul(r) ? "SANS_DROITE" : signe(scalaire(s, r), "DROITE", "GAUCHE", "MILIEU");
        const char* haut = estNul(u) ? "INCONNU" : signe(scalaire(s, u), "DESSUS", "DESSOUS", "NIVEAU");
        const char* avant = signe(scalaire(s, f), "DEVANT", "DERRIERE", "TRAVERS");

        // Un auditeur incomplet compte une seule fois, meme si r et u sont nuls.
        if (estNul(r) || estNul(u)) {
            ++incomplets;
        }

        std::printf("%lld %s %s %s\n", i, cote, haut, avant);
    }

    std::printf("INCOMPLETS %lld SUR %lld\n", incomplets, n);
    return 0;
}
