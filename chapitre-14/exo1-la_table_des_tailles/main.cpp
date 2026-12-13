// Chapitre 14, exercice 1 : la table des tailles.
// Pour chaque lettre (hauteur h, distance d en mm), calcule les pixels
// de casque couverts, le verdict de lisibilite et la hauteur minimale
// lisible a cette distance.
#include <cmath>
#include <cstdio>
#include <iostream>

namespace {

const double kPi = std::acos(-1.0);
const double kSeuilIllisible = 12.0;
const double kSeuilLisible = 20.0;

double versDegres(double radians) { return radians * 180.0 / kPi; }
double versRadians(double degres) { return degres * kPi / 180.0; }

}  // namespace

int main() {
    long long largeur = 0;
    long long champ = 0;
    long long n = 0;
    if (!(std::cin >> largeur >> champ >> n)) {
        return 0;
    }

    // Densite en pixels par degre, sans division entiere.
    const double densite = static_cast<double>(largeur) / static_cast<double>(champ);
    // Angle (en degres) qui couvre exactement 20 pixels.
    const double angleMin = kSeuilLisible / densite;

    long long lisibles = 0;
    for (long long i = 0; i < n; ++i) {
        long long h = 0;
        long long d = 0;
        std::cin >> h >> d;

        const double angle = versDegres(2.0 * std::atan(static_cast<double>(h) / (2.0 * static_cast<double>(d))));
        const double pixels = angle * densite;

        const char* verdict = "LISIBLE";
        if (pixels < kSeuilIllisible) {
            verdict = "ILLISIBLE";
        } else if (pixels < kSeuilLisible) {
            verdict = "PENIBLE";
        } else {
            ++lisibles;
        }

        const double hauteurMin = 2.0 * static_cast<double>(d) * std::tan(versRadians(angleMin / 2.0));
        const long long m = static_cast<long long>(std::ceil(hauteurMin));

        std::printf("%lld %lld %.1f %s %lld\n", h, d, pixels, verdict, m);
    }

    std::printf("LISIBLES %lld SUR %lld\n", lisibles, n);
    return 0;
}
