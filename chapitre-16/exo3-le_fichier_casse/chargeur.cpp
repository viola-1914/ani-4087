// Chapitre 16, exercice 3 : le fichier cassé.
// Chargeur d'un fichier de lieu lu sur l'entrée standard. Il vérifie chaque
// ligne, ignore ou corrige ce qui est faux, et ne plante jamais.
#include <cerrno>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

// Découpe une ligne en mots séparés par des espaces.
static std::vector<std::string> mots(const std::string& ligne) {
    std::vector<std::string> resultat;
    std::istringstream flux(ligne);
    std::string mot;
    while (flux >> mot) {
        resultat.push_back(mot);
    }
    return resultat;
}

// Lit un entier strictement positif écrit uniquement avec des chiffres.
static bool lireEntierPositif(const std::string& texte, unsigned long long& valeur) {
    if (texte.empty() || texte.size() > 18) {
        return false;
    }
    for (char c : texte) {
        if (c < '0' || c > '9') {
            return false;
        }
    }
    valeur = std::strtoull(texte.c_str(), nullptr, 10);
    return valeur > 0;
}

// Lit un nombre à virgule : tout le mot doit être consommé, et fini.
static bool lireNombre(const std::string& texte, double& valeur) {
    if (texte.empty()) {
        return false;
    }
    errno = 0;
    char* fin = nullptr;
    valeur = std::strtod(texte.c_str(), &fin);
    if (fin == texte.c_str() || *fin != '\0' || errno == ERANGE) {
        return false;
    }
    return std::isfinite(valeur);
}

// Écrit une composante avec quatre chiffres après le point, sans « -0.0000 ».
static std::string quatreDecimales(double valeur) {
    if (std::fabs(valeur) < 0.00005) {
        valeur = 0.0;
    }
    char tampon[64];
    std::snprintf(tampon, sizeof tampon, "%.4f", valeur);
    return std::string(tampon);
}

int main() {
    std::string ligne;

    // Ligne 1 : l'en-tête « lieu nom version prochain ».
    if (!std::getline(std::cin, ligne)) {
        std::cout << "REFUS ENTETE\nLIEU_PRECEDENT_GARDE\n";
        return 0;
    }
    if (!ligne.empty() && ligne.back() == '\r') {
        ligne.pop_back();
    }
    std::vector<std::string> entete = mots(ligne);
    unsigned long long prochain = 0;
    if (entete.size() != 4 || entete[0] != "lieu" || !lireEntierPositif(entete[3], prochain)) {
        std::cout << "REFUS ENTETE\nLIEU_PRECEDENT_GARDE\n";
        return 0;
    }
    if (entete[2] != "1") {
        std::cout << "REFUS VERSION\nLIEU_PRECEDENT_GARDE\n";
        return 0;
    }

    std::set<unsigned long long> idsCharges;  // seuls les éléments chargés réservent leur id
    unsigned long long plusGrandId = 0;
    long long charges = 0;
    long long ignores = 0;
    long long corriges = 0;

    long long numeroLigne = 1;
    while (std::getline(std::cin, ligne)) {
        ++numeroLigne;
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        std::vector<std::string> m = mots(ligne);

        // 1. TRONQUEE : 13 mots, le mot element, un id et dix nombres lisibles.
        bool lisible = (m.size() == 13 && m[0] == "element");
        unsigned long long id = 0;
        double nombres[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        if (lisible) {
            lisible = lireEntierPositif(m[1], id);
        }
        for (int j = 0; lisible && j < 10; ++j) {
            lisible = lireNombre(m[static_cast<std::size_t>(3 + j)], nombres[j]);
        }
        if (!lisible) {
            std::cout << numeroLigne << " IGNOREE TRONQUEE\n";
            ++ignores;
            continue;
        }

        // 2. FORME : cube, plan ou sphere seulement.
        const std::string& forme = m[2];
        if (forme != "cube" && forme != "plan" && forme != "sphere") {
            std::cout << numeroLigne << " IGNOREE FORME\n";
            ++ignores;
            continue;
        }

        // 3. DOUBLON : comparé aux éléments déjà chargés.
        if (idsCharges.count(id) != 0) {
            std::cout << numeroLigne << " IGNOREE DOUBLON\n";
            ++ignores;
            continue;
        }

        // 4. TAILLE : aucune composante négative ou nulle.
        double sx = nombres[7];
        double sy = nombres[8];
        double sz = nombres[9];
        if (sx <= 0.0 || sy <= 0.0 || sz <= 0.0) {
            std::cout << numeroLigne << " IGNOREE TAILLE\n";
            ++ignores;
            continue;
        }

        // 5. ORIENTATION : un quaternion de longueur presque nulle n'a pas de sens.
        double qx = nombres[3];
        double qy = nombres[4];
        double qz = nombres[5];
        double qw = nombres[6];
        double n = std::sqrt(qx * qx + qy * qy + qz * qz + qw * qw);
        if (n < 0.000001) {
            std::cout << numeroLigne << " IGNOREE ORIENTATION\n";
            ++ignores;
            continue;
        }

        // L'élément est chargé.
        idsCharges.insert(id);
        if (id > plusGrandId) {
            plusGrandId = id;
        }
        ++charges;

        if (std::fabs(n - 1.0) > 0.001) {
            qx /= n;
            qy /= n;
            qz /= n;
            qw /= n;
            std::cout << numeroLigne << " CORRIGEE " << quatreDecimales(qx) << ' '
                      << quatreDecimales(qy) << ' ' << quatreDecimales(qz) << ' '
                      << quatreDecimales(qw) << '\n';
            ++corriges;
        } else {
            std::cout << numeroLigne << " OK\n";
        }
    }

    // Le compteur ne doit jamais faire réutiliser un id déjà chargé.
    unsigned long long p = prochain;
    if (plusGrandId + 1 > p) {
        p = plusGrandId + 1;
    }
    std::cout << "CHARGES " << charges << " IGNORES " << ignores << " CORRIGES " << corriges << '\n';
    std::cout << "PROCHAIN " << p << '\n';
    return 0;
}
