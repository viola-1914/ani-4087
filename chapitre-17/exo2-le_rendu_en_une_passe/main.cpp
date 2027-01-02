// Chapitre 17, exercice 2 : le rendu en une passe.
// Pour chaque scene, on compare le temps d'une image rendue en deux passes
// (un passage par oeil) et en une seule passe (les deux yeux d'un coup).
// Le processeur gagne des ordres de dessin, mais la carte garde les pixels
// des deux yeux : le gain depend de qui limite l'image.

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>

int main() {
    std::int64_t N = 0;
    if (!(std::cin >> N)) N = 0;

    std::string meilleurNom;
    std::int64_t meilleurGain = -1;

    for (std::int64_t i = 0; i < N; ++i) {
        std::string nom;
        std::int64_t o = 0, c = 0, p = 0, f = 0, g = 0;
        if (!(std::cin >> nom >> o >> c >> p >> f >> g)) break;

        // La carte remplit toujours les pixels des deux yeux.
        std::int64_t carte = f + 2 * g;

        // Deux passes : deux fois les ordres, jamais deux fois le travail fixe.
        std::int64_t ordres2 = 2 * o;
        std::int64_t cpu2 = p + ordres2 * c;
        std::int64_t image2 = std::max(cpu2, carte);

        // Une passe : les ordres d'un seul oeil.
        std::int64_t ordres1 = o;
        std::int64_t cpu1 = p + ordres1 * c;
        std::int64_t image1 = std::max(cpu1, carte);

        std::int64_t gain = image2 - image1;
        std::int64_t pourcent = (200 * gain + image2) / (2 * image2);

        std::string limite;
        if (cpu2 > carte) {
            limite = "PROCESSEUR";
        } else if (cpu2 < carte) {
            limite = "CARTE";
        } else {
            limite = "EGAL";
        }

        std::cout << nom << " DEUX_PASSES ORDRES " << ordres2 << " CPU " << cpu2
                  << " GPU " << carte << " IMAGE " << image2 << '\n';
        std::cout << nom << " UNE_PASSE ORDRES " << ordres1 << " CPU " << cpu1
                  << " GPU " << carte << " IMAGE " << image1 << '\n';
        std::cout << nom << " GAIN " << gain << " POURCENT " << pourcent
                  << " LIMITE " << limite << '\n';

        // Le plus grand gain ; a egalite, la premiere scene est gardee.
        if (gain > meilleurGain) {
            meilleurGain = gain;
            meilleurNom = nom;
        }
    }

    std::cout << "MEILLEUR_GAIN " << (meilleurGain < 0 ? std::string("AUCUN") : meilleurNom) << '\n';
    return 0;
}
