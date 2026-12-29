// Chapitre 16, exercice 9 : les appareils comptés.
// On lit la sortie brute d'un outil qui liste les appareils branchés. On retire
// d'abord les séquences de couleur, on saute tout jusqu'à l'en-tête SERIAL, puis
// on ne garde que les lignes dont le premier champ est vraiment un numéro de série.
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Appareil {
    std::string serie;
    std::string etat;
    std::string abi;
};

// Si une séquence de couleur commence à la position i, renvoie sa longueur,
// sinon 0. Elle s'écrit ^[[ (ou le vrai caractère d'échappement suivi de [),
// puis des chiffres et des points-virgules, puis la lettre m.
static std::size_t longueurCouleur(const std::string& ligne, std::size_t i) {
    std::size_t j = 0;
    if (ligne.compare(i, 3, "^[[") == 0) {
        j = i + 3;
    } else if (ligne[i] == '\x1b' && i + 1 < ligne.size() && ligne[i + 1] == '[') {
        j = i + 2;
    } else {
        return 0;
    }
    while (j < ligne.size() &&
           (std::isdigit(static_cast<unsigned char>(ligne[j])) || ligne[j] == ';')) {
        ++j;
    }
    if (j < ligne.size() && ligne[j] == 'm') {
        return j + 1 - i;
    }
    return 0;  // ce n'était pas une séquence de couleur
}

// Retire toutes les séquences de couleur d'une ligne.
static std::string sansCouleurs(const std::string& ligne) {
    std::string resultat;
    std::size_t i = 0;
    while (i < ligne.size()) {
        std::size_t longueur = longueurCouleur(ligne, i);
        if (longueur > 0) {
            i += longueur;
        } else {
            resultat += ligne[i];
            ++i;
        }
    }
    return resultat;
}

static std::vector<std::string> champs(const std::string& ligne) {
    std::vector<std::string> resultat;
    std::istringstream flux(ligne);
    std::string champ;
    while (flux >> champ) {
        resultat.push_back(champ);
    }
    return resultat;
}

// Lettres, chiffres, . _ -, puis éventuellement : et un port en chiffres.
// Il faut au moins une lettre ou un chiffre (une ligne de tirets n'en est pas une).
static bool estUneSerie(const std::string& texte) {
    std::size_t deuxPoints = texte.find(':');
    std::string nom = texte.substr(0, deuxPoints);
    if (nom.empty()) {
        return false;
    }
    bool unAlphanumerique = false;
    for (char c : nom) {
        unsigned char u = static_cast<unsigned char>(c);
        if (std::isalnum(u)) {
            unAlphanumerique = true;
        } else if (c != '.' && c != '_' && c != '-') {
            return false;
        }
    }
    if (deuxPoints != std::string::npos) {
        std::string port = texte.substr(deuxPoints + 1);
        if (port.empty()) {
            return false;
        }
        for (char c : port) {
            if (!std::isdigit(static_cast<unsigned char>(c))) {
                return false;
            }
        }
    }
    return unAlphanumerique;
}

int main() {
    std::vector<Appareil> appareils;
    bool enteteVu = false;
    std::string ligne;

    while (std::getline(std::cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        std::vector<std::string> c = champs(sansCouleurs(ligne));  // couleurs d'abord

        if (!enteteVu) {
            if (!c.empty() && c[0] == "SERIAL") {
                enteteVu = true;  // l'en-tête lui-même est ignoré
            }
            continue;
        }
        if (c.size() >= 4 && estUneSerie(c[0])) {
            appareils.push_back({c[0], c[1], c.back()});  // l'abi est le dernier champ
        }
    }

    std::size_t prets = 0;
    bool nonAutorise = false;
    bool horsLigne = false;
    for (std::size_t i = 0; i < appareils.size(); ++i) {
        const Appareil& a = appareils[i];
        std::cout << i + 1 << ' ' << a.serie << ' ' << a.etat << '\n';
        if (a.etat == "device") {
            ++prets;
        } else if (a.etat == "unauthorized") {
            nonAutorise = true;
        } else if (a.etat == "offline") {
            horsLigne = true;
        }
    }
    std::cout << "APPAREILS " << appareils.size() << " PRETS " << prets << '\n';

    if (prets == 0) {
        if (nonAutorise) {
            std::cout << "NON_AUTORISE\n";
        } else if (horsLigne) {
            std::cout << "HORS_LIGNE\n";
        } else {
            std::cout << "AUCUN\n";
        }
        return 0;
    }

    const Appareil* premier = nullptr;
    bool melangees = false;
    for (const Appareil& a : appareils) {
        if (a.etat != "device") {
            continue;
        }
        if (premier == nullptr) {
            premier = &a;
        } else if (a.abi != premier->abi) {
            melangees = true;
        }
    }
    if (melangees) {
        std::cout << "ABI_MELANGEES\n";
    } else {
        std::cout << "CIBLE " << premier->serie << ' ' << premier->abi << '\n';
    }
    return 0;
}
