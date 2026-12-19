// Chapitre 15, exercice 5 : la tête de l'autre.
// Relire le quaternion d'une tête reçue, et dire si le cube dessiné
// regarde dans la bonne direction (avant ET haut).
#include <cmath>
#include <iostream>
#include <string>

struct Vec3 {
    double x, y, z;
};

struct Quat {
    double x, y, z, w;
};

static Vec3 croix(const Vec3& p, const Vec3& q) {
    return {p.y * q.z - p.z * q.y, p.z * q.x - p.x * q.z, p.x * q.y - p.y * q.x};
}

// v' = v + 2w c1 + 2 c2, avec u = (x, y, z), c1 = u x v et c2 = u x c1.
static Vec3 tourner(const Quat& q, const Vec3& v) {
    const Vec3 u{q.x, q.y, q.z};
    const Vec3 c1 = croix(u, v);
    const Vec3 c2 = croix(u, c1);
    return {v.x + 2.0 * q.w * c1.x + 2.0 * c2.x,
            v.y + 2.0 * q.w * c1.y + 2.0 * c2.y,
            v.z + 2.0 * q.w * c1.z + 2.0 * c2.z};
}

struct Milliemes {
    long x, y, z;
};

static Milliemes enMilliemes(const Vec3& v) {
    return {std::lround(v.x * 1000.0), std::lround(v.y * 1000.0), std::lround(v.z * 1000.0)};
}

static bool egaux(const Milliemes& a, const Milliemes& b) {
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

static void afficher(const Milliemes& m) {
    std::cout << ' ' << m.x << ' ' << m.y << ' ' << m.z;
}

int main() {
    std::string ordre;
    long long n = 0;
    std::cin >> ordre >> n;

    const double pi = std::acos(-1.0);
    const Vec3 avantRepos{0.0, 0.0, -1.0};
    const Vec3 hautRepos{0.0, 1.0, 0.0};
    long long erreurs = 0;

    for (long long i = 1; i <= n; ++i) {
        double lacet = 0.0;
        double tangage = 0.0;
        std::cin >> lacet >> tangage;

        const double ha = lacet * pi / 180.0 / 2.0;
        const double hb = tangage * pi / 180.0 / 2.0;

        // Le quaternion envoyé, qui voyage dans l'ordre x y z w.
        const Quat envoye{std::cos(ha) * std::sin(hb), std::sin(ha) * std::cos(hb),
                          -std::sin(ha) * std::sin(hb), std::cos(ha) * std::cos(hb)};
        const double voyage[4] = {envoye.x, envoye.y, envoye.z, envoye.w};

        Quat relu = envoye;
        if (ordre == "WXYZ") {
            relu = {voyage[1], voyage[2], voyage[3], voyage[0]};
        }

        const Milliemes avantEnvoye = enMilliemes(tourner(envoye, avantRepos));
        const Milliemes hautEnvoye = enMilliemes(tourner(envoye, hautRepos));
        const Milliemes avantRecu = enMilliemes(tourner(relu, avantRepos));
        const Milliemes hautRecu = enMilliemes(tourner(relu, hautRepos));

        std::string verdict = "JUSTE";
        if (!egaux(avantEnvoye, avantRecu)) {
            verdict = "FAUX";
        } else if (!egaux(hautEnvoye, hautRecu)) {
            verdict = "RENVERSE";
        }
        if (verdict != "JUSTE") ++erreurs;

        std::cout << i << " ENVOYE";
        afficher(avantEnvoye);
        afficher(hautEnvoye);
        std::cout << '\n' << i << " RECU";
        afficher(avantRecu);
        afficher(hautRecu);
        std::cout << ' ' << verdict << '\n';
    }

    std::cout << "ERREURS " << erreurs << " SUR " << n << '\n';
    return 0;
}
