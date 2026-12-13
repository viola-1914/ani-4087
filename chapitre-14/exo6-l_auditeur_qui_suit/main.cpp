// Chapitre 14, exercice 6 : l'auditeur qui suit.
// Une source immobile, une tete qui tourne : pour chaque lacet, on calcule
// les gains des deux oreilles. En mode FIGEE, l'orientation n'est jamais
// mise a jour, et le son reste colle au meme cote.
#include <cmath>
#include <cstdio>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

namespace {

const double kPi = std::acos(-1.0);
const double kRapportCote = 1.3;

double versRadians(double degres) { return degres * kPi / 180.0; }

}  // namespace

int main() {
    long long hx = 0, hy = 0, hz = 0;
    long long sx = 0, sy = 0, sz = 0;
    std::string mode;
    long long n = 0;
    if (!(std::cin >> hx >> hy >> hz >> sx >> sy >> sz >> mode >> n)) {
        return 0;
    }

    std::vector<long long> lacets;
    for (long long i = 0; i < n; ++i) {
        long long lacet = 0;
        std::cin >> lacet;
        lacets.push_back(lacet);
    }

    // Vecteur de la tete a la source, en metres (positions en centimetres).
    const double vx = static_cast<double>(sx - hx) / 100.0;
    const double vy = static_cast<double>(sy - hy) / 100.0;
    const double vz = static_cast<double>(sz - hz) / 100.0;
    const double dist = std::sqrt(vx * vx + vy * vy + vz * vz);
    const bool memePosition = (sx == hx && sy == hy && sz == hz);

    // Plancher d'un metre : une source tout pres ne depasse jamais un gain de 1.
    const double att = (dist > 1.0) ? 1.0 / dist : 1.0;

    std::set<std::pair<long long, long long>> couples;

    for (long long i = 0; i < n; ++i) {
        // FIGEE : l'auditeur garde le premier lacet. La ligne affiche le lacet lu.
        const long long lacetAuditeur = (mode == "FIGEE") ? lacets[0] : lacets[i];
        const double l = versRadians(static_cast<double>(lacetAuditeur));

        double g = 1.0;
        double d = 1.0;
        if (!memePosition) {
            const double c = (vx * std::cos(l) - vz * std::sin(l)) / dist;
            g = att * (1.0 - c) / 2.0;
            d = att * (1.0 + c) / 2.0;
        }

        const char* cote = "INCERTAIN";
        if (d > kRapportCote * g) {
            cote = "DROITE";
        } else if (g > kRapportCote * d) {
            cote = "GAUCHE";
        }

        // Comptage sur les valeurs arrondies au millieme.
        couples.insert({std::llround(g * 1000.0), std::llround(d * 1000.0)});

        std::printf("%lld %.3f %.3f %s\n", lacets[i], g, d, cote);
    }

    std::printf("DIFFERENTES %zu\n", couples.size());
    return 0;
}
