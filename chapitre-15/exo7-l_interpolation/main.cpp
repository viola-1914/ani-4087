// Chapitre 15, exercice 7 : l'interpolation.
// La pose affichée d'une personne distante, image par image,
// sans interpolation (BRUT) puis avec (LISSE).
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

struct Pose {
    long long t;
    long long x;
    long long lacet;
};

// Écrit une valeur arrondie au dixième le plus proche, avec un chiffre après le point.
static std::string dixieme(double valeur) {
    const long long d = std::llround(valeur * 10.0);
    const long long a = std::llabs(d);
    return std::string(d < 0 ? "-" : "") + std::to_string(a / 10) + "." + std::to_string(a % 10);
}

// Ramène un angle en degrés entre 0 (compris) et 360 (exclu).
static double ramener(double angle) {
    double r = std::fmod(angle, 360.0);
    if (r < 0.0) r += 360.0;
    return r;
}

int main() {
    long long n = 0;
    std::cin >> n;
    std::vector<Pose> poses(static_cast<std::size_t>(n));
    for (Pose& p : poses) std::cin >> p.t >> p.x >> p.lacet;

    long long m = 0;
    std::cin >> m;

    double sautBrutMax = 0.0;
    double sautLisseMax = 0.0;
    double brutPrecedent = 0.0;
    double lissePrecedent = 0.0;

    for (long long k = 0; k < m; ++k) {
        long long u = 0;
        std::cin >> u;

        // BRUT : la dernière pose reçue à l'instant u, sinon la première.
        std::size_t dernier = 0;
        for (std::size_t i = 0; i < poses.size(); ++i) {
            if (poses[i].t <= u) dernier = i;
        }
        const Pose& brut = poses[dernier];

        // LISSE : interpolation entre les deux poses qui encadrent u.
        double x = 0.0;
        double lacet = 0.0;
        if (u <= poses.front().t) {
            x = static_cast<double>(poses.front().x);
            lacet = static_cast<double>(poses.front().lacet);
        } else if (u >= poses.back().t) {
            x = static_cast<double>(poses.back().x);
            lacet = static_cast<double>(poses.back().lacet);
        } else {
            const Pose& a = poses[dernier];
            const Pose& b = poses[dernier + 1];
            const double f = static_cast<double>(u - a.t) / static_cast<double>(b.t - a.t);
            x = static_cast<double>(a.x) + f * static_cast<double>(b.x - a.x);

            // Chemin le plus court : un reste toujours positif, puis -180.
            long long reste = (b.lacet - a.lacet + 540) % 360;
            if (reste < 0) reste += 360;
            const long long ecart = reste - 180;
            lacet = ramener(static_cast<double>(a.lacet) + f * static_cast<double>(ecart));
        }

        if (k > 0) {
            const double sautBrut = std::fabs(static_cast<double>(brut.x) - brutPrecedent);
            const double sautLisse = std::fabs(x - lissePrecedent);
            if (sautBrut > sautBrutMax) sautBrutMax = sautBrut;
            if (sautLisse > sautLisseMax) sautLisseMax = sautLisse;
        }
        brutPrecedent = static_cast<double>(brut.x);
        lissePrecedent = x;

        std::cout << u << " BRUT " << brut.x << ' ' << brut.lacet << " LISSE " << dixieme(x)
                  << ' ' << dixieme(lacet) << '\n';
    }

    std::cout << "SAUT_MAX BRUT " << dixieme(sautBrutMax) << " LISSE " << dixieme(sautLisseMax)
              << '\n';
    return 0;
}
