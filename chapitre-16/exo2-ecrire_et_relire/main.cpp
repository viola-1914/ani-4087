// Chapitre 16, exercice 2 : écrire et relire.
// On écrit un float avec k chiffres significatifs, comme dans un fichier de
// sauvegarde, on le relit, puis on le récrit. On compare la valeur relue à la
// valeur de départ (exactement), et le second texte au premier.
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>

// Écrit v avec k chiffres significatifs, au format %.*g.
static std::string ecrire(float v, int k) {
    char tampon[64];
    std::snprintf(tampon, sizeof tampon, "%.*g", k, static_cast<double>(v));
    return std::string(tampon);
}

// Relit un texte dans un float (pas un double : un double garde trop de chiffres).
static float relire(const std::string& texte) {
    return std::strtof(texte.c_str(), nullptr);
}

// Résultat d'un aller-retour avec k chiffres.
struct AllerRetour {
    std::string premierTexte;   // t1, celui du premier fichier
    bool valeurGardee;          // r == v exactement
    bool memeTexte;             // t2 == t1
};

static AllerRetour allerRetour(float v, int k) {
    AllerRetour resultat;
    resultat.premierTexte = ecrire(v, k);
    float relu = relire(resultat.premierTexte);
    std::string secondTexte = ecrire(relu, k);
    resultat.valeurGardee = (relu == v);  // comparaison exacte, sans marge
    resultat.memeTexte = (secondTexte == resultat.premierTexte);
    return resultat;
}

int main() {
    long long nombre = 0;
    if (!(std::cin >> nombre)) {
        nombre = 0;
    }

    long long perdusSix = 0;
    long long differentsSix = 0;
    long long perdusNeuf = 0;
    long long differentsNeuf = 0;

    for (long long i = 1; i <= nombre; ++i) {
        std::string texte;
        if (!(std::cin >> texte)) {
            break;
        }
        float v = relire(texte);

        AllerRetour six = allerRetour(v, 6);
        AllerRetour neuf = allerRetour(v, 9);

        if (!six.valeurGardee) ++perdusSix;
        if (!six.memeTexte) ++differentsSix;
        if (!neuf.valeurGardee) ++perdusNeuf;
        if (!neuf.memeTexte) ++differentsNeuf;

        std::cout << i << ' '
                  << six.premierTexte << ' '
                  << (six.valeurGardee ? "GARDE" : "PERDU") << ' '
                  << (six.memeTexte ? "MEME" : "DIFFERENT") << ' '
                  << neuf.premierTexte << ' '
                  << (neuf.valeurGardee ? "GARDE" : "PERDU") << ' '
                  << (neuf.memeTexte ? "MEME" : "DIFFERENT") << '\n';
    }

    std::cout << "SIX PERDUS " << perdusSix << " DIFFERENTS " << differentsSix << '\n';
    std::cout << "NEUF PERDUS " << perdusNeuf << " DIFFERENTS " << differentsNeuf << '\n';
    return 0;
}
