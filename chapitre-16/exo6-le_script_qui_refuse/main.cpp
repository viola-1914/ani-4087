// Chapitre 16, exercice 6 : le script qui refuse.
// Un script de livraison vérifie du plus grave au plus bénin et s'arrête au
// premier défaut. Par défaut (VERIFIER), il ne fait rien : il montre seulement
// ce qu'il ferait. Le mode qui agit s'écrit en toutes lettres : POUR_DE_VRAI.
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

// Normalise un chemin pour le comparer : \ devient /, tout en minuscules,
// sans / à la fin.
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

// La clé est dans le dépôt si son chemin commence par « dépôt/ ».
static bool cleDansLeDepot(const std::string& cle, const std::string& depot) {
    std::string prefixe = normaliser(depot) + "/";
    std::string chemin = normaliser(cle);
    return chemin.compare(0, prefixe.size(), prefixe) == 0;
}

// Déroule un scénario lu sur flux. Chaque ligne affichée est précédée de s.
// Tout le scénario est lu avant de vérifier, pour ne pas décaler le suivant.
static void deroulerScenario(long long s, std::istream& flux) {
    std::string configuration;
    std::string depot;
    std::string cle;
    std::string journal;
    long long nombreAppareils = 0;
    flux >> configuration >> depot >> cle >> journal >> nombreAppareils;

    std::vector<Appareil> appareils;
    for (long long i = 0; i < nombreAppareils; ++i) {
        Appareil appareil;
        flux >> appareil.serie >> appareil.etat >> appareil.abi;
        appareils.push_back(appareil);
    }

    std::string mode;
    flux >> mode;
    std::vector<long long> codes;
    if (mode == "POUR_DE_VRAI") {
        for (int i = 0; i < 4; ++i) {
            long long code = 0;
            flux >> code;
            codes.push_back(code);
        }
    }

    // 1. Configuration.
    if (configuration != "Release") {
        std::cout << s << " ARRET CONFIGURATION\n";
        return;
    }
    std::cout << s << " OK CONFIGURATION\n";

    // 2. Clé de signature : présente, et hors du dépôt.
    if (cle == "AUCUNE") {
        std::cout << s << " ARRET CLE_ABSENTE\n";
        return;
    }
    if (cleDansLeDepot(cle, depot)) {
        std::cout << s << " ARRET CLE_DANS_LE_DEPOT\n";
        return;
    }
    std::cout << s << " OK CLE\n";

    // 3. Journal de bord : une remarque n'arrête rien.
    if (journal == "OUI") {
        std::cout << s << " OK JOURNAL\n";
    } else {
        std::cout << s << " REMARQUE JOURNAL\n";
    }

    // 4. Appareils prêts.
    std::vector<Appareil> prets;
    bool nonAutorise = false;
    bool horsLigne = false;
    for (const Appareil& appareil : appareils) {
        if (appareil.etat == "device") {
            prets.push_back(appareil);
        } else if (appareil.etat == "unauthorized") {
            nonAutorise = true;
        } else if (appareil.etat == "offline") {
            horsLigne = true;
        }
    }
    if (prets.empty()) {
        if (nonAutorise) {
            std::cout << s << " ARRET NON_AUTORISE\n";
        } else if (horsLigne) {
            std::cout << s << " ARRET HORS_LIGNE\n";
        } else {
            std::cout << s << " ARRET AUCUN_APPAREIL\n";
        }
        return;
    }
    std::cout << s << " OK APPAREILS " << prets.size() << '\n';

    // 5. Architecture : seuls les appareils prêts comptent.
    const std::string& abi = prets.front().abi;
    for (const Appareil& appareil : prets) {
        if (appareil.abi != abi) {
            std::cout << s << " ARRET ABI_MELANGEES\n";
            return;
        }
    }
    std::cout << s << " OK ABI " << abi << '\n';

    std::cout << s << " TOUT_PASSE\n";

    // Par défaut, le script ne fait rien.
    if (mode != "POUR_DE_VRAI") {
        std::cout << s << " RIEN_FAIT\n";
        return;
    }

    const char* etapes[4] = {"CONSTRUIRE", "EMPAQUETER", "SIGNER", "INSTALLER"};
    for (int i = 0; i < 4; ++i) {
        if (codes[static_cast<std::size_t>(i)] != 0) {
            std::cout << s << " ECHEC " << etapes[i] << '\n';
            return;  // les étapes suivantes ne sont pas lancées
        }
        std::cout << s << " FAIT " << etapes[i] << '\n';
    }
    std::cout << s << " LIVRE\n";
}

int main() {
    long long nombreScenarios = 0;
    if (!(std::cin >> nombreScenarios) || nombreScenarios <= 0) {
        std::cout << "AUCUN\n";
        return 0;
    }
    for (long long s = 1; s <= nombreScenarios; ++s) {
        deroulerScenario(s, std::cin);
    }
    return 0;
}
