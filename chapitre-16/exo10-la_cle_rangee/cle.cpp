// Chapitre 16, exercice 10 : la clé rangée.
// On vérifie la fiche de rangement d'une clé de signature : au moins trois
// endroits différents, au moins une copie hors de la machine de travail,
// aucune copie dans le dépôt, et le mot de passe rangé ailleurs que la clé.
#include <cctype>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

// \ devient /, tout en minuscules, sans / à la fin.
static std::string normaliser(const std::string& chemin) {
    std::string resultat;
    for (char c : chemin) {
        if (c == '\\') {
            c = '/';
        }
        resultat += static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    while (!resultat.empty() && resultat.back() == '/') {
        resultat.pop_back();
    }
    return resultat;
}

// Le dossier d'un chemin : ce qui précède son dernier /.
static std::string dossier(const std::string& chemin) {
    std::size_t position = chemin.rfind('/');
    return position == std::string::npos ? std::string() : chemin.substr(0, position);
}

// Un endroit : une machine et un dossier.
using Endroit = std::pair<std::string, std::string>;

int main() {
    std::string machineTravail;
    std::string depot;
    long long nombreCopies = 0;
    std::cin >> machineTravail >> depot >> nombreCopies;
    std::string prefixeDepot = normaliser(depot) + "/";

    std::set<Endroit> endroits;
    bool uneCopieAilleurs = false;
    bool uneCopieDansLeDepot = false;

    for (long long i = 1; i <= nombreCopies; ++i) {
        std::string machine;
        std::string chemin;
        if (!(std::cin >> machine >> chemin)) {
            break;
        }
        chemin = normaliser(chemin);
        bool ici = (machine == machineTravail);
        bool dansLeDepot = ici && chemin.compare(0, prefixeDepot.size(), prefixeDepot) == 0;

        if (!ici) {
            uneCopieAilleurs = true;
        }
        if (dansLeDepot) {
            uneCopieDansLeDepot = true;  // l'historique la garderait même après suppression
        }
        endroits.insert({machine, dossier(chemin)});  // même dossier = un seul endroit

        std::cout << i << ' ' << (ici ? "ICI" : "AILLEURS") << ' '
                  << (dansLeDepot ? "DANS_LE_DEPOT" : "HORS_DU_DEPOT") << '\n';
    }

    std::string machineMotDePasse;
    std::string cheminMotDePasse;
    std::cin >> machineMotDePasse >> cheminMotDePasse;
    Endroit endroitMotDePasse{machineMotDePasse, dossier(normaliser(cheminMotDePasse))};

    std::cout << "ENDROITS " << endroits.size() << '\n';

    bool probleme = uneCopieDansLeDepot;
    if (endroits.size() < 3) {
        std::cout << "MANQUE_ENDROITS\n";
        probleme = true;
    }
    if (!uneCopieAilleurs) {
        std::cout << "AUCUNE_COPIE_AILLEURS\n";
        probleme = true;
    }
    if (endroits.count(endroitMotDePasse) != 0) {
        std::cout << "MOT_DE_PASSE_A_COTE\n";  // qui trouve la clé trouve le mot de passe
        probleme = true;
    }

    std::cout << (probleme ? "FICHE_A_REPRENDRE" : "FICHE_VALIDE") << '\n';
    return 0;
}
