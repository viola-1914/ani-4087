// Chapitre 17, exercice 3 : le backend enregistreur.
// On rejoue une session enregistree deux fois : une fois avec le temps du
// fichier, une fois avec l'horloge de la machine. La porte s'ouvre au
// premier appui ; son angle depend du temps ecoule depuis l'ouverture.
// Si l'horloge n'avance pas au meme rythme que le fichier, les images
// different : un rejeu fidele doit tout lire dans le fichier, le temps compris.

#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

struct Image {
    std::int64_t t = 0;
    std::int64_t x = 0;
    int a = 0;
};

// Angle en dixiemes de degre, tronque, plafonne a 90 degres.
static std::int64_t Angle(std::int64_t vitesse, std::int64_t ecoule) {
    if (ecoule < 0) ecoule = 0;
    return std::min<std::int64_t>(vitesse * ecoule / 100, 900);
}

static std::string EnDegres(std::int64_t dixiemes) {
    return std::to_string(dixiemes / 10) + "." + std::to_string(dixiemes % 10);
}

int main() {
    std::int64_t V = 0, N = 0;
    if (!(std::cin >> V)) V = 0;
    if (!(std::cin >> N)) N = 0;

    std::vector<Image> images;
    for (std::int64_t i = 0; i < N; ++i) {
        Image im;
        if (!(std::cin >> im.t >> im.x >> im.a)) break;
        images.push_back(im);
    }
    std::vector<std::int64_t> horloge(images.size(), 0);
    for (std::size_t i = 0; i < horloge.size(); ++i) {
        if (!(std::cin >> horloge[i])) break;
    }

    // L'image d'ouverture : le premier appui, et lui seul.
    long ouverture = -1;
    for (std::size_t i = 0; i < images.size(); ++i) {
        if (images[i].a == 1) {
            ouverture = static_cast<long>(i);
            break;
        }
    }

    std::int64_t ecarts = 0;
    std::int64_t premier = 0;
    for (std::size_t i = 0; i < images.size(); ++i) {
        std::int64_t angleFichier = 0;
        std::int64_t angleHorloge = 0;
        if (ouverture >= 0 && static_cast<long>(i) >= ouverture) {
            std::size_t o = static_cast<std::size_t>(ouverture);
            angleFichier = Angle(V, images[i].t - images[o].t);
            angleHorloge = Angle(V, horloge[i] - horloge[o]);
        }
        bool egal = (angleFichier == angleHorloge);
        if (!egal) {
            ++ecarts;
            if (premier == 0) premier = static_cast<std::int64_t>(i) + 1;
        }
        std::cout << (i + 1) << ' ' << images[i].x << " ENREGISTRE " << EnDegres(angleFichier)
                  << " HORLOGE " << EnDegres(angleHorloge) << ' ' << (egal ? "EGAL" : "ECART") << '\n';
    }

    std::cout << "ECARTS " << ecarts << " SUR " << images.size() << '\n';
    std::cout << "PREMIER_ECART " << (premier == 0 ? std::string("AUCUN") : std::to_string(premier)) << '\n';
    return 0;
}
