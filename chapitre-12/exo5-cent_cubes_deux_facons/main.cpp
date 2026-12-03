// Chapitre 12, exercice 5 : cent cubes, deux facons.
// Compte les ordres de dessin d'une scene soumise objet par objet, puis
// instanciee (un groupe = meme maillage ET meme materiau, en paquets d'au
// plus M instances), et le temps de processeur de chaque facon.
#include <cstdint>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

int main() {
    int64_t e = 1, m = 1, c = 0;
    if (!(std::cin >> e >> m >> c)) {
        return 0;
    }
    if (m < 1) {
        m = 1;
    }
    long long n = 0;
    std::cin >> n;
    if (n < 0) {
        n = 0;
    }

    using Cle = std::pair<std::string, std::string>;   // (maillage, materiau)
    std::vector<Cle> ordreGroupes;                     // ordre d'apparition
    std::map<Cle, int64_t> taille;
    int64_t objets = 0;
    for (long long i = 0; i < n; ++i) {
        std::string maillage, materiau;
        if (!(std::cin >> maillage >> materiau)) {
            break;
        }
        ++objets;
        const Cle cle(maillage, materiau);
        if (taille.count(cle) == 0) {
            ordreGroupes.push_back(cle);
        }
        ++taille[cle];
    }

    int64_t sommeK = 0;
    if (ordreGroupes.empty()) {
        std::cout << "AUCUN GROUPE\n";
    }
    for (const Cle &cle : ordreGroupes) {
        const int64_t nb = taille[cle];
        const int64_t k = (nb + m - 1) / m;   // paquets, arrondi a l'entier superieur
        sommeK += k;
        std::cout << "GROUPE " << cle.first << ' ' << cle.second << ' ' << nb << " ORDRES " << k << '\n';
    }

    const int64_t o1 = e * objets;      // un ordre par objet et par oeil
    const int64_t o2 = e * sommeK;      // un ordre par paquet et par oeil
    const int64_t x1 = o1 * c;
    const int64_t x2 = o2 * c;
    std::cout << "UN_PAR_UN " << o1 << " CPU " << x1 << '\n';
    std::cout << "INSTANCIE " << o2 << " CPU " << x2 << '\n';
    std::cout << "GAIN " << x1 - x2 << '\n';
    return 0;
}
