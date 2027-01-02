// Chapitre 17, exercice 8 : l'atelier a deux.
// La meme suite d'actions est rejouee sur deux historiques : un historique
// par auteur (chacun n'annule que ce qu'il a fait) et un historique commun
// (on annule la derniere action, de qui qu'elle soit). Une surprise est une
// annulation ou un refaire commun qui touche l'element d'une autre personne.

#include <cstdint>
#include <iostream>
#include <set>
#include <string>
#include <vector>

// Une paire de piles, et les elements presents dans la scene.
struct Historique {
    std::vector<std::int64_t> annuler;
    std::vector<std::int64_t> refaire;

    void Poser(std::int64_t id, std::set<std::int64_t>& presents) {
        annuler.push_back(id);
        refaire.clear();
        presents.insert(id);
    }

    // Renvoie l'identifiant touche, ou -1 si la pile est vide.
    std::int64_t Annuler(std::set<std::int64_t>& presents) {
        if (annuler.empty()) return -1;
        std::int64_t id = annuler.back();
        annuler.pop_back();
        refaire.push_back(id);
        presents.erase(id);
        return id;
    }

    std::int64_t Refaire(std::set<std::int64_t>& presents) {
        if (refaire.empty()) return -1;
        std::int64_t id = refaire.back();
        refaire.pop_back();
        annuler.push_back(id);
        presents.insert(id);
        return id;
    }
};

static std::string Touche(std::int64_t id) {
    return id < 0 ? std::string("REFUSE") : std::to_string(id);
}

static void AfficherPresents(const std::string& titre, const std::set<std::int64_t>& presents) {
    std::cout << "PRESENTS " << titre;
    if (presents.empty()) {
        std::cout << " AUCUN";
    } else {
        for (std::int64_t id : presents) std::cout << ' ' << id;  // ordre croissant
    }
    std::cout << '\n';
}

int main() {
    int N = 0;
    if (!(std::cin >> N)) N = 0;

    Historique parAuteur[10];
    Historique commun;
    std::set<std::int64_t> presentsAuteur;
    std::set<std::int64_t> presentsCommun;
    std::int64_t poses[10] = {0};
    int surprises = 0;

    for (int i = 0; i < N; ++i) {
        int a = 0;
        std::string action;
        if (!(std::cin >> a >> action)) break;
        if (a < 0 || a > 9) a = 0;

        std::int64_t x = -1, y = -1;
        if (action == "POSER") {
            // Le meme identifiant dans les deux historiques, numerote par auteur.
            ++poses[a];
            std::int64_t id = static_cast<std::int64_t>(a) * 1000000 + poses[a];
            parAuteur[a].Poser(id, presentsAuteur);
            commun.Poser(id, presentsCommun);
            x = y = id;
        } else if (action == "ANNULER") {
            x = parAuteur[a].Annuler(presentsAuteur);
            y = commun.Annuler(presentsCommun);
            if (y >= 0 && y / 1000000 != a) ++surprises;
        } else if (action == "REFAIRE") {
            x = parAuteur[a].Refaire(presentsAuteur);
            y = commun.Refaire(presentsCommun);
            if (y >= 0 && y / 1000000 != a) ++surprises;
        }

        std::cout << (i + 1) << ' ' << a << ' ' << action << " AUTEUR " << Touche(x)
                  << " COMMUN " << Touche(y) << '\n';
    }

    AfficherPresents("AUTEUR", presentsAuteur);
    AfficherPresents("COMMUN", presentsCommun);
    std::cout << "SURPRISES " << surprises << '\n';
    return 0;
}
