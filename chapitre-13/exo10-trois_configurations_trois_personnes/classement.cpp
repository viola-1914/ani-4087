// Chapitre 13, exercice 10 : trois configurations, trois personnes.
// Classe les configurations de deplacement pour chaque personne, compare les
// classements, calcule les moyennes par configuration et par rang de passage.
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

int main() {
    int64_t p = 0, c = 0;
    if (!(std::cin >> p >> c) || p <= 0) {
        std::cout << "AUCUNE PERSONNE\n";
        return 0;
    }

    std::vector<std::string> noms(c);
    for (std::string &nom : noms) {
        std::cin >> nom;
    }
    auto indexDe = [&](const std::string &nom) {
        for (int64_t j = 0; j < c; ++j) {
            if (noms[j] == nom) return j;
        }
        return int64_t(-1);
    };

    std::vector<int64_t> sommeConfig(c, 0), sommePassage(c, 0);
    std::vector<std::vector<int64_t>> classements;   // indices des configurations, du mieux au moins bien

    for (int64_t i = 0; i < p; ++i) {
        std::string personne;
        std::cin >> personne;
        std::vector<int64_t> note(c, 0);
        for (int64_t k = 0; k < c; ++k) {
            std::string config;
            int64_t n = 0;
            std::cin >> config >> n;
            const int64_t j = indexDe(config);
            if (j >= 0) {
                note[j] = n;
                sommeConfig[j] += n;
            }
            sommePassage[k] += n;   // k : rang de passage, a partir de 0
        }

        std::vector<int64_t> ordre(c);
        for (int64_t j = 0; j < c; ++j) ordre[j] = j;   // ordre de la ligne des noms
        std::stable_sort(ordre.begin(), ordre.end(),
                         [&](int64_t a, int64_t b) { return note[a] > note[b]; });
        classements.push_back(ordre);

        std::cout << personne;
        for (int64_t j : ordre) std::cout << ' ' << noms[j];
        std::cout << '\n';
    }

    bool identiques = true;
    for (const auto &cl : classements) {
        if (cl != classements.front()) identiques = false;
    }
    std::cout << "IDENTIQUES " << (identiques ? "OUI" : "NON") << '\n';

    for (int64_t j = 0; j < c; ++j) {
        std::cout << "MOYENNE " << noms[j] << ' ' << sommeConfig[j] * 10 / p << '\n';
    }
    for (int64_t k = 0; k < c; ++k) {
        std::cout << "PASSAGE " << k + 1 << ' ' << sommePassage[k] * 10 / p << '\n';
    }

    // Une configuration au meme rang chez tout le monde, ou AUCUNE.
    auto partout = [&](int64_t rang) -> std::string {
        if (rang >= c) return "AUCUNE";
        const int64_t j = classements.front()[rang];
        for (const auto &cl : classements) {
            if (cl[rang] != j) return "AUCUNE";
        }
        return noms[j];
    };
    std::cout << "PREMIER_PARTOUT " << partout(0) << '\n';
    std::cout << "SECOND_PARTOUT " << partout(1) << '\n';
    return 0;
}
