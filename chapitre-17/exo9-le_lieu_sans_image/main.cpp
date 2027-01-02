// Chapitre 17, exercice 9 : le lieu sans image.
// Pour chaque orientation de la tete, on calcule le gain de chaque oreille
// pour chaque source. Comparer les deux oreilles dit si la source est a
// gauche ou a droite ; quand les gains se valent, on ne sait pas si elle est
// devant ou derriere. La source est trouvee quand elle est ambigue ET devant.

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

struct Source {
    std::string nom;
    double x = 0.0, z = 0.0;   // en metres, relatifs a l'auditeur
    long trouve = 0;
    bool estTrouve = false;
};

// Arrondi au millieme, sans afficher de -0.000.
static void Gain(double g) {
    double arrondi = std::round(g * 1000.0) / 1000.0;
    if (arrondi == 0.0) arrondi = 0.0;
    std::printf("%.3f", arrondi);
}

int main() {
    const double PI = std::acos(-1.0);

    long ax = 0, az = 0;
    if (!(std::cin >> ax >> az)) return 0;

    int S = 0;
    if (!(std::cin >> S)) S = 0;
    std::vector<Source> sources;
    for (int i = 0; i < S; ++i) {
        Source s;
        long sx = 0, sz = 0;
        if (!(std::cin >> s.nom >> sx >> sz)) break;
        s.x = static_cast<double>(sx - ax) / 1000.0;
        s.z = static_cast<double>(sz - az) / 1000.0;
        sources.push_back(s);
    }

    int L = 0;
    if (!(std::cin >> L)) L = 0;
    std::vector<long> lacets;
    for (int i = 0; i < L; ++i) {
        long l = 0;
        if (!(std::cin >> l)) break;
        lacets.push_back(l);
    }

    for (long lacet : lacets) {
        double r = static_cast<double>(lacet) * PI / 180.0;
        double droiteX = std::cos(r), droiteZ = -std::sin(r);
        double avantX = -std::sin(r), avantZ = -std::cos(r);

        for (Source& s : sources) {
            double d = std::sqrt(s.x * s.x + s.z * s.z);
            double c = (s.x * droiteX + s.z * droiteZ) / d;
            double att = 1.0 / std::max(d, 1.0);   // plancher d'un metre
            double G = att * (1.0 - c) / 2.0;
            double D = att * (1.0 + c) / 2.0;

            // Verdict sur les gains avant l'arrondi.
            std::string verdict;
            if (D > 1.3 * G) {
                verdict = "A_DROITE";
            } else if (G > 1.3 * D) {
                verdict = "A_GAUCHE";
            } else if (s.x * avantX + s.z * avantZ > 0.0) {
                verdict = "AMBIGU_DEVANT";
                if (!s.estTrouve) {
                    s.estTrouve = true;
                    s.trouve = lacet;
                }
            } else {
                verdict = "AMBIGU_DERRIERE";
            }

            std::printf("%ld %s ", lacet, s.nom.c_str());
            Gain(G);
            std::printf(" ");
            Gain(D);
            std::printf(" %s\n", verdict.c_str());
        }
    }

    for (const Source& s : sources) {
        if (s.estTrouve) {
            std::printf("%s TROUVE %ld\n", s.nom.c_str(), s.trouve);
        } else {
            std::printf("%s PAS_TROUVE\n", s.nom.c_str());
        }
    }
    return 0;
}
