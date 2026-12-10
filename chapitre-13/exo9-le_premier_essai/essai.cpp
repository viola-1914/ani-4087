// Chapitre 13, exercice 9 : le premier essai.
// Relit le journal d'un essai de confort : decoupe les segments de mouvement,
// leur donne un risque, trouve l'arret au premier signe et cumule le conflit
// (secondes en segment FORT ou TRES_FORT) avant cet arret.
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

struct Segment {
    int64_t debut = 0;
    int64_t fin = 0;
    std::string genre;
};

static std::string risque(const std::string &genre) {
    if (genre == "TETE" || genre == "MARCHE") return "NUL";
    if (genre == "CONSTANTE") return "FAIBLE";
    if (genre == "ACCELERE" || genre == "VERTICAL") return "FORT";
    if (genre == "ROTATION" || genre == "SUBI") return "TRES_FORT";
    return "NUL";
}

int main() {
    int64_t duree = 0, n = 0;
    std::cin >> duree >> n;

    std::vector<Segment> segments;
    bool signeVu = false;
    int64_t tSigne = 0;
    std::string genreSigne;

    for (int64_t i = 0; i < n; ++i) {
        int64_t t = 0;
        std::string type, genre;
        if (!(std::cin >> t >> type >> genre)) {
            break;
        }
        if (type == "MOUVEMENT") {
            if (!segments.empty()) {
                segments.back().fin = t;   // le segment precedent s'arrete ici
            }
            segments.push_back({t, duree, genre});
        } else if (type == "SIGNE" && !signeVu) {
            signeVu = true;
            tSigne = t;
            genreSigne = genre;
        }
    }

    const int64_t arret = signeVu ? tSigne : duree;
    int64_t conflit = 0;

    if (segments.empty()) {
        std::cout << "SEGMENT AUCUN\n";
    }
    for (const Segment &s : segments) {
        const std::string r = risque(s.genre);
        std::cout << "SEGMENT " << s.debut << ' ' << s.fin << ' ' << s.genre << ' ' << r << '\n';
        if (r == "FORT" || r == "TRES_FORT") {
            const int64_t fin = std::min(s.fin, arret);   // seulement avant l'arret
            if (fin > s.debut) {
                conflit += fin - s.debut;
            }
        }
    }

    if (signeVu) {
        std::cout << "PREMIER_SIGNE " << tSigne << ' ' << genreSigne << '\n';
    } else {
        std::cout << "PREMIER_SIGNE AUCUN\n";
    }
    std::cout << "ARRET " << arret << '\n';
    std::cout << "CONFLIT " << conflit << '\n';
    std::cout << "DE_TROP " << duree - arret << '\n';
    return 0;
}
