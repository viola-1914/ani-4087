// Chapitre 15, exercice 4 : la découverte.
// La liste des hôtes que voit un client sur le réseau local :
// les balises qui arrivent, leur âge, et les hôtes qui disparaissent.
#include <iostream>
#include <string>
#include <vector>

struct Hote {
    std::string adresse;
    std::string code;
    long long derniere;   // instant de la dernière balise reçue
};

int main() {
    long long delai = 0;
    long long n = 0;
    std::cin >> delai >> n;

    std::vector<Hote> liste;
    long long arrivees = 0;
    long long partis = 0;

    for (long long k = 0; k < n; ++k) {
        long long t = 0;
        std::string type;
        std::cin >> t >> type;

        // Personne n'annonce son départ : on retire, dans l'ordre de la liste,
        // chaque hôte silencieux depuis strictement plus que le délai.
        std::vector<Hote> restants;
        for (const Hote& hote : liste) {
            if (t - hote.derniere > delai) {
                std::cout << t << " PARTI " << hote.adresse << ' ' << hote.code << '\n';
                ++partis;
            } else {
                restants.push_back(hote);
            }
        }
        liste = restants;

        if (type == "BALISE") {
            std::string adresse;
            std::string code;
            std::cin >> adresse >> code;

            bool connu = false;
            for (Hote& hote : liste) {
                if (hote.adresse == adresse && hote.code == code) {
                    hote.derniere = t;
                    connu = true;
                }
            }
            if (!connu) {
                liste.push_back({adresse, code, t});
                ++arrivees;
            }
        } else if (type == "LISTE") {
            if (liste.empty()) {
                std::cout << t << " VIDE\n";
            }
            for (const Hote& hote : liste) {
                std::cout << t << " HOTE " << hote.adresse << ' ' << hote.code << ' '
                          << t - hote.derniere << '\n';
            }
        }
    }

    std::cout << "ARRIVEES " << arrivees << " PARTIS " << partis << '\n';
    return 0;
}
