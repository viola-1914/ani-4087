// Chapitre 15, exercice 9 : les trois cubes.
// Préparer le dessin des personnes présentes : une couleur par personne,
// un repère de regard, et le piège de sa propre tête.
#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int main() {
    long long moi = 0;
    std::string mode;
    long long ex = 0, ey = 0, ez = 0;
    std::cin >> moi >> mode >> ex >> ey >> ez;

    long long nombreCouleurs = 0;
    std::cin >> nombreCouleurs;
    std::vector<std::string> couleurs(static_cast<std::size_t>(nombreCouleurs));
    for (std::string& c : couleurs) std::cin >> c;

    // Avant et droite vus de dessus, en (x, z), pour un lacet de 0 à 3 quarts de tour.
    const long long avantX[4] = {0, -1, 0, 1};
    const long long avantZ[4] = {-1, 0, 1, 0};
    const long long droiteX[4] = {1, 0, -1, 0};
    const long long droiteZ[4] = {0, -1, 0, 1};

    std::map<long long, long long> rangs;   // rang de couleur de chaque identifiant dessiné
    long long dessines = 0;
    bool ecranUni = false;

    long long n = 0;
    std::cin >> n;
    for (long long i = 0; i < n; ++i) {
        long long id = 0, hx = 0, hy = 0, hz = 0, lacet = 0;
        std::cin >> id >> hx >> hy >> hz >> lacet;

        // Sa propre tête, revenue par la diffusion : on ne la dessine pas.
        if (mode == "FILTRE" && id == moi) {
            std::cout << id << " SOI IGNORE\n";
            continue;
        }

        if (rangs.find(id) == rangs.end()) {
            const long long rang = static_cast<long long>(rangs.size());
            rangs[id] = rang;
        }
        const std::string& couleur = couleurs[static_cast<std::size_t>(rangs[id] % nombreCouleurs)];

        const long long k = ((lacet % 4) + 4) % 4;
        const long long rx = hx + 100 * avantX[k];
        const long long rz = hz + 100 * avantZ[k];
        std::cout << id << " COULEUR " << couleur << " REGARD " << rx << ' ' << hy << ' ' << rz << '\n';
        ++dessines;

        // Vos yeux sont-ils dans le cube de tête (180 x 220 x 200) ?
        const long long vx = ex - hx;
        const long long vy = ey - hy;
        const long long vz = ez - hz;
        const long long g = vx * droiteX[k] + vz * droiteZ[k];
        const long long f = vx * avantX[k] + vz * avantZ[k];
        if (std::llabs(g) < 90 && std::llabs(vy) < 110 && std::llabs(f) < 100) {
            ecranUni = true;
        }
    }

    std::cout << "DESSINES " << dessines << " CUBES " << 3 * dessines << '\n';
    std::cout << "ECRAN " << (ecranUni ? "UNI" : "NORMAL") << '\n';
    return 0;
}
