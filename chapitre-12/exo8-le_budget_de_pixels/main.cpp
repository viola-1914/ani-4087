// Chapitre 12, exercice 8 : le budget de pixels.
// Compare des affichages par leur debit de pixels (w x h x images par
// rafraichissement x frequence), et chacun au premier, en centiemes.
// Un casque rend deux images par rafraichissement : une par oeil.
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

struct Config {
    std::string nom;
    int64_t debit;
};

int main() {
    long long n = 0;
    if (!(std::cin >> n) || n <= 0) {
        std::cout << "AUCUNE CONFIGURATION\n";
        return 0;
    }
    std::vector<Config> configs;
    for (long long i = 0; i < n; ++i) {
        Config c;
        int64_t w = 0, h = 0, y = 0, f = 0;
        if (!(std::cin >> c.nom >> w >> h >> y >> f)) {
            break;
        }
        c.debit = w * h * y * f;   // 64 bits
        configs.push_back(c);
    }
    if (configs.empty()) {
        std::cout << "AUCUNE CONFIGURATION\n";
        return 0;
    }

    for (const Config &c : configs) {
        std::cout << c.nom << " DEBIT " << c.debit << '\n';
    }
    const int64_t reference = configs[0].debit;
    for (const Config &c : configs) {
        std::cout << "RAPPORT " << c.nom << ' ';
        if (reference == 0) {
            std::cout << 0 << '\n';
        } else {
            std::cout << static_cast<int64_t>(static_cast<__int128>(c.debit) * 100 / reference) << '\n';
        }
    }

    size_t gourmand = 0;
    for (size_t i = 1; i < configs.size(); ++i) {
        if (configs[i].debit > configs[gourmand].debit) {   // strict : la premiere gagne a egalite
            gourmand = i;
        }
    }
    std::cout << "PLUS_GOURMAND " << configs[gourmand].nom << '\n';
    return 0;
}
