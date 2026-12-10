// Chapitre 13, exercice 5 : la teleportation.
// On vise un point au sol avec un rayon tant que la gachette est tenue,
// et on y saute au relachement, si le dernier point vise est dans la salle.
#include <cstdint>
#include <iostream>

int main() {
    int64_t l = 0, px = 0, pz = 0, n = 0;
    std::cin >> l >> px >> pz;
    if (!(std::cin >> n)) {
        n = 0;
    }

    bool tenue = false;        // avant la premiere image, la gachette est lachee
    bool viseValide = false;   // ce qu'on visait a la derniere image tenue
    int64_t viseX = 0, viseZ = 0;
    int64_t sauts = 0;

    for (int64_t i = 1; i <= n; ++i) {
        int64_t g = 0, ox = 0, oy = 0, oz = 0, dx = 0, dy = 0, dz = 0;
        if (!(std::cin >> g >> ox >> oy >> oz >> dx >> dy >> dz)) {
            break;
        }

        if (g == 1) {
            viseValide = false;
            if (dy < 0) {   // le rayon descend : il touche le sol
                // Division faite a la fin, tronquee vers zero comme en C++.
                const int64_t x = ox + dx * oy / (-dy);
                const int64_t z = oz + dz * oy / (-dy);
                if (-l <= x && x <= l && -l <= z && z <= l) {   // le bord est valide
                    viseValide = true;
                    viseX = x;
                    viseZ = z;
                }
            }
            if (viseValide) {
                std::cout << i << " VISE " << viseX << ' ' << viseZ << '\n';
            } else {
                std::cout << i << " VISE HORS\n";
            }
            tenue = true;
        } else {
            if (tenue) {   // relachement
                if (viseValide) {
                    px = viseX;
                    pz = viseZ;
                    ++sauts;
                    std::cout << i << " SAUT " << px << ' ' << pz << '\n';
                } else {
                    std::cout << i << " ANNULE\n";
                }
            }
            tenue = false;
        }
    }

    std::cout << "POSITION " << px << ' ' << pz << '\n';
    std::cout << "SAUTS " << sauts << '\n';
    return 0;
}
