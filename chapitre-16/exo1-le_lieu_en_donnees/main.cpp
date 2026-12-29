// Chapitre 16, exercice 1 : le lieu en données.
// Deux lieux reçoivent les mêmes opérations : l'un donne des identifiants
// stables (compteur qui ne descend jamais), l'autre réutilise le plus petit
// numéro libre. Une commande gardée retient un numéro, pas un nom.
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

// Un lieu : chaque élément présent porte un numéro.
struct Lieu {
    std::map<long long, std::string> nomParNumero;  // trié par numéro croissant
    std::map<std::string, long long> numeroParNom;

    void poser(const std::string& nom, long long numero) {
        nomParNumero[numero] = nom;
        numeroParNom[nom] = numero;
    }

    void retirer(const std::string& nom) {
        auto trouve = numeroParNom.find(nom);
        if (trouve == numeroParNom.end()) {
            return;
        }
        nomParNumero.erase(trouve->second);
        numeroParNom.erase(trouve);
    }

    // Numéro que porte nom maintenant, ou 0 s'il n'est pas là.
    long long numeroDe(const std::string& nom) const {
        auto trouve = numeroParNom.find(nom);
        return trouve == numeroParNom.end() ? 0 : trouve->second;
    }

    // Nom de l'élément qui porte ce numéro, ou ABSENT.
    std::string nomDe(long long numero) const {
        auto trouve = nomParNumero.find(numero);
        return trouve == nomParNumero.end() ? "ABSENT" : trouve->second;
    }
};

// Ce qu'une commande gardée a retenu dans chaque lieu.
struct Garde {
    std::string nom;        // sert seulement à vérifier ce qu'on retrouve
    long long numeroStable;
    long long numeroReutilise;
};

int main() {
    long long nombreOperations = 0;
    if (!(std::cin >> nombreOperations)) {
        nombreOperations = 0;
    }

    Lieu stable;
    Lieu reutilise;

    // STABLE : le compteur monte toujours, même après une suppression.
    long long compteur = 1;

    // REUTILISE : numéros libérés, et premier numéro jamais donné.
    std::set<long long> libres;
    long long jamaisDonne = 1;

    std::vector<Garde> gardes;
    long long erreurs = 0;

    for (long long i = 0; i < nombreOperations; ++i) {
        std::string operation;
        std::string argument;
        if (!(std::cin >> operation >> argument)) {
            break;
        }

        if (operation == "AJOUT") {
            stable.poser(argument, compteur);
            ++compteur;

            // Le plus petit entier positif qu'aucun élément présent ne porte.
            long long numero = jamaisDonne;
            if (!libres.empty()) {
                numero = *libres.begin();
                libres.erase(libres.begin());
            } else {
                ++jamaisDonne;
            }
            reutilise.poser(argument, numero);
        } else if (operation == "SUPPR") {
            long long numero = reutilise.numeroDe(argument);
            if (numero != 0) {
                libres.insert(numero);  // libéré ici, jamais dans STABLE
            }
            stable.retirer(argument);
            reutilise.retirer(argument);
        } else if (operation == "GARDE") {
            gardes.push_back({argument, stable.numeroDe(argument),
                              reutilise.numeroDe(argument)});
        } else if (operation == "RETROUVE") {
            long long g = std::stoll(argument);
            std::string trouveStable = "ABSENT";
            std::string trouveReutilise = "ABSENT";
            if (g >= 1 && g <= static_cast<long long>(gardes.size())) {
                const Garde& garde = gardes[static_cast<std::size_t>(g - 1)];
                trouveStable = stable.nomDe(garde.numeroStable);
                trouveReutilise = reutilise.nomDe(garde.numeroReutilise);
                if (trouveReutilise != "ABSENT" && trouveReutilise != garde.nom) {
                    ++erreurs;  // l'annulation viserait le mauvais objet
                }
            }
            std::cout << argument << " STABLE " << trouveStable
                      << " REUTILISE " << trouveReutilise << '\n';
        }
    }

    if (stable.nomParNumero.empty()) {
        std::cout << "AUCUN\n";
    } else {
        for (const auto& element : stable.nomParNumero) {
            std::cout << element.first << ' ' << element.second << '\n';
        }
    }
    std::cout << "PROCHAIN " << compteur << '\n';
    std::cout << "ERREURS " << erreurs << '\n';
    return 0;
}
