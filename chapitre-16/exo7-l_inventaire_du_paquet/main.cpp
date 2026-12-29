// Chapitre 16, exercice 7 : l'inventaire du paquet.
// On additionne la taille de tous les fichiers (sur 64 bits), et on donne un
// verdict pour chaque fichier de plus de cent kilooctets. Une texture livrée
// trop grande se réduit : le gain se compte en pixels, donc au carré du côté.
#include <iostream>
#include <string>

int main() {
    const long long seuil = 102400;  // cent kilooctets

    long long nombre = 0;
    if (!(std::cin >> nombre)) {
        nombre = 0;
    }

    long long total = 0;
    long long gain = 0;
    bool unListe = false;

    for (long long i = 0; i < nombre; ++i) {
        std::string chemin;
        long long octets = 0;
        std::string type;
        if (!(std::cin >> chemin >> octets >> type)) {
            break;
        }
        total += octets;  // tous les fichiers, listés ou non

        // On lit toujours les champs du type, même si le fichier n'est pas listé.
        std::string verdict;
        long long rapport = 1;
        if (type == "TEXTURE") {
            long long livree = 0;
            long long employee = 0;
            std::cin >> livree >> employee;
            if (employee > 0 && livree > employee) {
                long long cote = livree / employee;
                rapport = cote * cote;  // des pixels, pas des côtés
                verdict = "REDUIRE " + std::to_string(rapport);
            } else {
                verdict = "NECESSAIRE";
            }
        } else if (type == "EXECUTABLE") {
            std::string configuration;
            std::cin >> configuration;
            verdict = (configuration == "Release") ? "NECESSAIRE" : "REFAIRE_EN_RELEASE";
        } else {
            verdict = "A_JUSTIFIER";
        }

        if (octets > seuil) {  // strictement plus : 102400 pile n'est pas listé
            unListe = true;
            std::cout << chemin << ' ' << octets << ' ' << verdict << '\n';
            if (rapport > 1) {
                gain += octets - octets / rapport;
            }
        }
    }

    if (!unListe) {
        std::cout << "AUCUN\n";
    }
    std::cout << "TOTAL " << total << '\n';
    std::cout << "GAIN " << gain << '\n';
    std::cout << "APRES " << total - gain << '\n';
    return 0;
}
