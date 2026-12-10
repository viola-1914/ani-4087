// Chapitre 13, exercice 3 : le decalage applique a moitie.
// Compare ce que voit l'utilisateur quand le decalage de monde est applique
// a tout le repere du joueur (JUSTE) ou a la camera seule (MOITIE).
#include <iostream>
#include <string>
#include <vector>

int main() {
    long long n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }

    long long ox = 0, oz = 0;   // le decalage ne touche jamais la hauteur
    for (long long i = 0; i < n; ++i) {
        long long dx = 0, dz = 0;
        if (!(std::cin >> dx >> dz)) {
            break;
        }
        ox += dx;
        oz += dz;
    }

    long long tx = 0, ty = 0, tz = 0;
    std::cin >> tx >> ty >> tz;
    const long long cx = tx + ox, cy = ty, cz = tz + oz;   // camera, dans les deux versions

    std::cout << "DECALAGE " << ox << ' ' << oz << '\n';

    long long m = 0;
    if (!(std::cin >> m) || m <= 0) {
        std::cout << "AUCUN OBJET\n";
        return 0;
    }

    std::vector<std::string> decroches;
    for (long long i = 0; i < m; ++i) {
        std::string nom, type;
        long long x = 0, y = 0, z = 0;
        if (!(std::cin >> nom >> type >> x >> y >> z)) {
            break;
        }

        // Position dans le monde, version juste et version a moitie.
        long long jx = x, jz = z;
        if (type == "S") {
            jx = x + ox;
            jz = z + oz;
        }
        const long long mx = x, mz = z;   // a moitie : l'objet suivi n'est pas decale

        const long long vjx = jx - cx, vjy = y - cy, vjz = jz - cz;
        const long long vmx = mx - cx, vmy = y - cy, vmz = mz - cz;

        std::cout << nom << " JUSTE " << vjx << ' ' << vjy << ' ' << vjz
                  << " MOITIE " << vmx << ' ' << vmy << ' ' << vmz << '\n';

        if (vjx != vmx || vjy != vmy || vjz != vmz) {
            decroches.push_back(nom);
        }
    }

    std::cout << "DECROCHES";
    if (decroches.empty()) {
        std::cout << " AUCUN";
    }
    for (const std::string &nom : decroches) {
        std::cout << ' ' << nom;
    }
    std::cout << '\n';
    return 0;
}
