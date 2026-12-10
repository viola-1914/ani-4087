// Chapitre 13, exercice 2 : les quatre fautes.
// Mesure, pour chaque pose de la tete, les defauts d'un deplacement naif
// qui prend l'avant et la droite de la tete sans les corriger.
#include <cmath>
#include <iostream>

int main() {
    const double kPi = 3.14159265358979323846;
    double v = 0.0;
    long long n = 0;
    if (!(std::cin >> v >> n) || n <= 0) {
        std::cout << "AUCUNE POSE\n";
        return 0;
    }

    long long plonge = 0, monte = 0, lent = 0, roule = 0, garde = 0;

    for (long long i = 1; i <= n; ++i) {
        double lacet = 0.0, tangage = 0.0, roulis = 0.0;
        if (!(std::cin >> lacet >> tangage >> roulis)) {
            break;
        }
        const double l = lacet * kPi / 180.0;
        const double t = tangage * kPi / 180.0;
        const double r = roulis * kPi / 180.0;

        const double fx = -std::cos(t) * std::sin(l);
        const double fy = std::sin(t);
        const double fz = -std::cos(t) * std::cos(l);
        const double ry = std::sin(r) * std::cos(t);

        const double horizontal = std::sqrt(fx * fx + fz * fz);
        const bool estGarde = horizontal <= 0.0001;   // teste avant tout arrondi

        const long long vy = std::llround(v * fy);
        const long long h = std::llround(v * horizontal);
        const long long ly = std::llround(v * ry);
        const long long vr = std::llround(v);

        std::cout << i << ' ' << vy << ' ' << h << ' ' << ly;
        bool aucun = true;
        if (vy < 0) { std::cout << " PLONGE"; ++plonge; aucun = false; }
        if (vy > 0) { std::cout << " MONTE"; ++monte; aucun = false; }
        if (h < vr) { std::cout << " LENT"; ++lent; aucun = false; }
        if (ly != 0) { std::cout << " ROULE"; ++roule; aucun = false; }
        if (estGarde) { std::cout << " GARDE"; ++garde; aucun = false; }
        if (aucun) { std::cout << " AUCUNE"; }
        std::cout << '\n';
    }

    std::cout << "PLONGE " << plonge << " MONTE " << monte << " LENT " << lent
              << " ROULE " << roule << " GARDE " << garde << '\n';
    return 0;
}
