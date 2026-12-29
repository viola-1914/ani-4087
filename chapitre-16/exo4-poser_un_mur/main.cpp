// Chapitre 16, exercice 4 : poser un mur.
// On suit le geste image par image : appui (premier coin), aperçu (rien n'est
// créé), relâchement (le mur est posé par une commande). Deux piles gardent
// les murs faits et défaits pour ANNULER et REFAIRE.
#include <cstdlib>
#include <iostream>
#include <map>
#include <string>
#include <vector>

// Un point du sol. On garde le texte lu pour réafficher la coordonnée telle
// quelle, et sa valeur pour calculer la longueur.
struct Point {
    std::string texteX = "0";
    std::string texteZ = "0";
    double x = 0.0;
    double z = 0.0;
};

struct Mur {
    long long identifiant = 0;
    Point debut;
    Point fin;
};

int main() {
    long long nombreImages = 0;
    if (!(std::cin >> nombreImages)) {
        nombreImages = 0;
    }

    std::map<long long, Mur> lieu;  // les murs présents, triés par identifiant
    std::vector<Mur> faites;
    std::vector<Mur> defaites;
    long long prochainIdentifiant = 1;  // ne redescend jamais

    int boutonAvant = 0;  // le bouton vaut 0 avant la première image
    Point premierCoin;
    Point pointCourant;   // l'aperçu : il n'est pas dans le lieu

    for (long long t = 1; t <= nombreImages; ++t) {
        std::string premier;
        if (!(std::cin >> premier)) {
            break;
        }

        std::string phase;
        if (premier == "ANNULER") {
            if (faites.empty()) {
                phase = "REFUSE";
            } else {
                Mur mur = faites.back();
                faites.pop_back();
                lieu.erase(mur.identifiant);
                defaites.push_back(mur);
                phase = "ANNULE";
            }
        } else if (premier == "REFAIRE") {
            if (defaites.empty()) {
                phase = "REFUSE";
            } else {
                Mur mur = defaites.back();  // il garde son identifiant
                defaites.pop_back();
                lieu[mur.identifiant] = mur;
                faites.push_back(mur);
                phase = "REFAIT";
            }
        } else {
            int bouton = std::atoi(premier.c_str());
            Point vise;
            std::cin >> vise.texteX >> vise.texteZ;
            vise.x = std::strtod(vise.texteX.c_str(), nullptr);
            vise.z = std::strtod(vise.texteZ.c_str(), nullptr);

            if (bouton == 1 && boutonAvant == 0) {
                premierCoin = vise;
                pointCourant = vise;
                phase = "DEBUT";
            } else if (bouton == 1 && boutonAvant == 1) {
                pointCourant = vise;  // seulement l'aperçu bouge
                phase = "APERCU";
            } else if (bouton == 0 && boutonAvant == 1) {
                // Relâché : le point de cette image ne compte pas.
                double dx = pointCourant.x - premierCoin.x;
                double dz = pointCourant.z - premierCoin.z;
                if (dx * dx + dz * dz < 100.0) {
                    phase = "TROP_COURT";
                } else {
                    Mur mur;
                    mur.identifiant = prochainIdentifiant;
                    ++prochainIdentifiant;
                    mur.debut = premierCoin;
                    mur.fin = pointCourant;
                    lieu[mur.identifiant] = mur;
                    faites.push_back(mur);
                    defaites.clear();  // une action nouvelle vide « défaites »
                    phase = "POSE";
                }
            } else {
                phase = "VISEE";
            }
            boutonAvant = bouton;
        }

        std::cout << t << ' ' << phase << ' ' << lieu.size() << ' ' << faites.size()
                  << ' ' << defaites.size() << '\n';
    }

    if (lieu.empty()) {
        std::cout << "AUCUN\n";
    } else {
        for (const auto& entree : lieu) {
            const Mur& mur = entree.second;
            std::cout << "MUR " << mur.identifiant << ' ' << mur.debut.texteX << ' '
                      << mur.debut.texteZ << ' ' << mur.fin.texteX << ' ' << mur.fin.texteZ
                      << '\n';
        }
    }
    return 0;
}
