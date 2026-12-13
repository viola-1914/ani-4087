// Chapitre 14, exercice 2 : le panneau ancre au monde.
// Un panneau fixe au mur, un visiteur qui se deplace : pour chaque
// position, on dit si le visiteur voit la face, s'il est trop pres,
// et sinon combien de pixels couvre une lettre et si elle se lit.
#include <cmath>
#include <cstdio>
#include <iostream>

namespace {

const double kPi = std::acos(-1.0);
const double kSeuilIllisible = 12.0;
const double kSeuilLisible = 20.0;
const long long kDistanceMinCarre = 500LL * 500LL;  // 500 mm, au carre

double versDegres(double radians) { return radians * 180.0 / kPi; }
double versRadians(double degres) { return degres * kPi / 180.0; }

}  // namespace

int main() {
    long long largeur = 0;
    long long champ = 0;
    long long px = 0;
    long long pz = 0;
    long long nx = 0;
    long long nz = 0;
    long long h = 0;
    long long nbPositions = 0;
    if (!(std::cin >> largeur >> champ >> px >> pz >> nx >> nz >> h >> nbPositions)) {
        return 0;
    }

    const double densite = static_cast<double>(largeur) / static_cast<double>(champ);

    long long lisibles = 0;
    bool auMoinsUne = false;
    double distanceMax = 0.0;

    for (long long i = 1; i <= nbPositions; ++i) {
        long long x = 0;
        long long z = 0;
        std::cin >> x >> z;

        const long long vx = x - px;
        const long long vz = z - pz;

        // Produit scalaire : nul ou negatif, le visiteur ne voit pas la face.
        if (vx * nx + vz * nz <= 0) {
            std::printf("%lld DOS\n", i);
            continue;
        }

        // Comparaison des carres en entiers : 500 mm pile n'est pas trop pres.
        const long long distanceCarre = vx * vx + vz * vz;
        const double d = std::sqrt(static_cast<double>(distanceCarre));
        const long long dAffichee = std::llround(d);

        if (distanceCarre < kDistanceMinCarre) {
            std::printf("%lld %lld TROP_PRES\n", i, dAffichee);
            continue;
        }

        const double angle = versDegres(2.0 * std::atan(static_cast<double>(h) / (2.0 * d)));
        const double pixels = angle * densite;

        const char* verdict = "LISIBLE";
        if (pixels < kSeuilIllisible) {
            verdict = "ILLISIBLE";
        } else if (pixels < kSeuilLisible) {
            verdict = "PENIBLE";
        } else {
            ++lisibles;
        }

        // Toute position retenue compte, lisible ou non.
        if (!auMoinsUne || d > distanceMax) {
            distanceMax = d;
        }
        auMoinsUne = true;

        std::printf("%lld %lld %.1f %s\n", i, dAffichee, pixels, verdict);
    }

    std::printf("LISIBLE %lld SUR %lld\n", lisibles, nbPositions);

    if (auMoinsUne) {
        const double angleMin = kSeuilLisible / densite;
        const double hauteurMin = 2.0 * distanceMax * std::tan(versRadians(angleMin / 2.0));
        std::printf("HAUTEUR_MIN %lld\n", static_cast<long long>(std::ceil(hauteurMin)));
    } else {
        std::printf("HAUTEUR_MIN AUCUNE\n");
    }
    return 0;
}
