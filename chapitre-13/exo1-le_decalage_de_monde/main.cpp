// Chapitre 13, exercice 1 : le decalage de monde.
// Deplace l'utilisateur au manche, image par image, en accumulant un
// decalage de monde (x, z) : on n'ecrit jamais dans la pose de la tete.
// Les quatre precautions : aplatir l'avant, le renormaliser, se garder du
// regard vertical, calculer la droite dans le plan du sol. La zone morte
// est retiree (remise a l'echelle), pas seulement seuillee.
#include <cmath>
#include <cstdint>
#include <iostream>

int main() {
    const double kPi = 3.14159265358979323846;
    double v = 0.0;
    int64_t dz = 0;
    long long n = 0;
    if (!(std::cin >> v >> dz >> n) || n <= 0) {
        std::cout << "AUCUNE IMAGE\n";
        return 0;
    }

    double x = 0.0, z = 0.0;   // le decalage, garde en double
    double distance = 0.0;

    for (long long i = 1; i <= n; ++i) {
        double lacet = 0.0, tangage = 0.0, dt = 0.0;
        int64_t sx = 0, sy = 0;
        if (!(std::cin >> lacet >> tangage >> sx >> sy >> dt)) {
            break;
        }

        const char *etat = "MARCHE";
        if (sx * sx + sy * sy < dz * dz) {           // carres compares en entiers
            etat = "ZONE_MORTE";
        } else {
            const double l = lacet * kPi / 180.0;
            const double t = tangage * kPi / 180.0;
            double fx = -std::sin(l) * std::cos(t);  // composante verticale laissee de cote
            double fz = -std::cos(l) * std::cos(t);
            const double longueur = std::sqrt(fx * fx + fz * fz);
            if (longueur <= 0.0001) {
                etat = "VERTICAL";                   // garde-fou : pas de division
            } else {
                fx /= longueur;                      // renormalisation
                fz /= longueur;
                const double rx = -fz, rz = fx;      // la droite, dans le plan du sol

                const double a = std::sqrt(static_cast<double>(sx * sx + sy * sy)) / 1000.0;
                const double m = static_cast<double>(dz) / 1000.0;
                const double u = (a - m) / (1.0 - m);   // zone morte retiree
                const double d = v * u * dt / 1000.0;
                const double nx = static_cast<double>(sx) / (1000.0 * a);
                const double ny = static_cast<double>(sy) / (1000.0 * a);
                const double px = (fx * ny + rx * nx) * d;
                const double pz = (fz * ny + rz * nx) * d;
                x += px;
                z += pz;
                distance += std::sqrt(px * px + pz * pz);
            }
        }
        std::cout << i << ' ' << std::llround(x) << ' ' << std::llround(z) << ' ' << etat << '\n';
    }
    std::cout << "DISTANCE " << std::llround(distance) << '\n';
    return 0;
}
