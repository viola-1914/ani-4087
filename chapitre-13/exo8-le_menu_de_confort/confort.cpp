// Chapitre 13, exercice 8 : le menu de confort.
// Applique les reglages de confort choisis avant l'entree dans la salle.
// Ce qui manque ou ce qui est refuse prend le defaut le plus prudent.
#include <iostream>
#include <string>
#include <vector>

// Un entier ne s'ecrit qu'avec des chiffres ; on le borne entre min et max.
static bool entierPermis(const std::string &texte, long min, long max, long &valeur) {
    if (texte.empty() || texte.size() > 9) {
        return false;
    }
    for (char ch : texte) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    valeur = std::stol(texte);
    return valeur >= min && valeur <= max;
}

struct Reglage {
    std::string cle;
    std::string valeur;   // le defaut, remplace seulement par une valeur permise
    bool choisi = false;
};

int main() {
    std::vector<Reglage> reglages = {
        {"deplacement", "teleportation"},
        {"rotation", "crans"},
        {"angle", "30"},
        {"vignettage", "modere"},
        {"vitesse", "2500"},
    };
    std::vector<std::string> refuses, inconnues;

    long n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }
    for (long i = 0; i < n; ++i) {
        std::string cle, valeur;
        if (!(std::cin >> cle >> valeur)) {
            break;
        }

        bool connue = true, permise = false;
        std::string retenue = valeur;
        long entier = 0;
        if (cle == "deplacement") {
            permise = valeur == "teleportation" || valeur == "continu";
        } else if (cle == "rotation") {
            permise = valeur == "crans" || valeur == "continue";
        } else if (cle == "angle") {
            permise = entierPermis(valeur, 15, 90, entier);
            if (permise) retenue = std::to_string(entier);
        } else if (cle == "vignettage") {
            permise = valeur == "aucun" || valeur == "leger" || valeur == "modere" ||
                      valeur == "fort";
        } else if (cle == "vitesse") {
            permise = entierPermis(valeur, 1000, 3000, entier);
            if (permise) retenue = std::to_string(entier);
        } else {
            connue = false;
        }

        if (!connue) {
            inconnues.push_back(cle);
        } else if (!permise) {
            refuses.push_back(cle);   // la cle garde son defaut
        } else {
            for (Reglage &r : reglages) {
                if (r.cle == cle) {
                    r.valeur = retenue;
                    r.choisi = true;
                }
            }
        }
    }

    for (const Reglage &r : reglages) {
        std::cout << r.cle << ' ' << r.valeur << (r.choisi ? " CHOISI" : " DEFAUT") << '\n';
    }
    std::cout << "acceleration aucune FIXE\n";
    std::cout << "vertical jamais FIXE\n";

    std::cout << "REFUSES";
    if (refuses.empty()) std::cout << " AUCUN";
    for (const std::string &c : refuses) std::cout << ' ' << c;
    std::cout << '\n';

    std::cout << "INCONNUES";
    if (inconnues.empty()) std::cout << " AUCUNE";
    for (const std::string &c : inconnues) std::cout << ' ' << c;
    std::cout << '\n';
    return 0;
}
