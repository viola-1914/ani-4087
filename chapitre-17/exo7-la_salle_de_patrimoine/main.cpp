// Chapitre 17, exercice 7 : la salle de patrimoine.
// Une photographie garde les proportions, pas les dimensions. La premiere
// longueur mesuree sur place fixe l'echelle de tous les elements ; chaque
// mesure suivante sert a controler cette echelle.

#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

struct Element {
    std::string nom;
    std::int64_t pixels = 0;
};

struct Mesure {
    std::string nom;
    std::int64_t mm = 0;
};

// Pixels de l'element nomme, ou -1 s'il n'est pas dans la liste.
static std::int64_t PixelsDe(const std::vector<Element>& elements, const std::string& nom) {
    for (const Element& e : elements) {
        if (e.nom == nom) return e.pixels;
    }
    return -1;
}

// Longueur en mm, arrondie au plus proche, une moitie vers le haut.
static std::int64_t Longueur(std::int64_t p, std::int64_t m0, std::int64_t p0) {
    return (2 * p * m0 + p0) / (2 * p0);
}

int main() {
    int N = 0;
    if (!(std::cin >> N)) N = 0;
    std::vector<Element> elements;
    for (int i = 0; i < N; ++i) {
        Element e;
        if (!(std::cin >> e.nom >> e.pixels)) break;
        elements.push_back(e);
    }

    int M = 0;
    if (!(std::cin >> M)) M = 0;
    std::vector<Mesure> mesures;
    for (int i = 0; i < M; ++i) {
        Mesure m;
        if (!(std::cin >> m.nom >> m.mm)) break;
        mesures.push_back(m);
    }

    // Sans mesure, aucune echelle n'existe.
    std::int64_t p0 = mesures.empty() ? -1 : PixelsDe(elements, mesures[0].nom);
    if (p0 <= 0) {
        std::cout << "ECHELLE INCONNUE\n";
        return 0;
    }
    std::int64_t m0 = mesures[0].mm;

    for (const Element& e : elements) {
        std::cout << e.nom << ' ' << Longueur(e.pixels, m0, p0) << '\n';
    }

    // Chaque mesure apres la premiere controle l'echelle.
    bool fiable = true;
    for (std::size_t i = 1; i < mesures.size(); ++i) {
        std::int64_t p = PixelsDe(elements, mesures[i].nom);
        if (p < 0 || mesures[i].mm <= 0) continue;
        std::int64_t estimee = Longueur(p, m0, p0);
        std::int64_t mesuree = mesures[i].mm;
        std::int64_t dixiemes = (2000 * std::llabs(estimee - mesuree) + mesuree) / (2 * mesuree);
        if (dixiemes > 50) fiable = false;
        std::cout << "CONTROLE " << mesures[i].nom << ' ' << estimee << ' ' << mesuree
                  << " ECART " << dixiemes / 10 << '.' << dixiemes % 10 << '\n';
    }

    if (mesures.size() == 1) {
        std::cout << "ECHELLE NON_CONTROLEE\n";
    } else {
        std::cout << "ECHELLE " << (fiable ? "FIABLE" : "DOUTEUSE") << '\n';
    }
    return 0;
}
