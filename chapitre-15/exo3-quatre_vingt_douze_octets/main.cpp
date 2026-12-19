// Chapitre 15, exercice 3 : quatre-vingt-douze octets.
// Taille réelle d'une structure décrite par ses champs (avec l'alignement),
// puis le débit qu'elle coûte.
#include <iostream>
#include <string>

struct Type {
    unsigned long long taille;
    unsigned long long alignement;
};

static Type decrire(const std::string& nom) {
    if (nom == "U8" || nom == "BOOL") return {1, 1};
    if (nom == "U16") return {2, 2};
    if (nom == "U32" || nom == "F32") return {4, 4};
    if (nom == "F64") return {8, 8};
    if (nom == "VEC3") return {12, 4};
    if (nom == "QUAT") return {16, 4};
    if (nom == "POSE") return {28, 4};
    return {0, 1};
}

// Premier multiple de alignement qui vaut au moins valeur.
static unsigned long long arrondir(unsigned long long valeur, unsigned long long alignement) {
    return (valeur + alignement - 1) / alignement * alignement;
}

int main() {
    long long k = 0;
    std::cin >> k;

    unsigned long long fin = 0;           // fin du dernier champ rangé
    unsigned long long brut = 0;          // somme des tailles, sans remplissage
    unsigned long long plusGrandAlignement = 1;

    for (long long i = 1; i <= k; ++i) {
        std::string nom;
        std::cin >> nom;
        const Type type = decrire(nom);

        const unsigned long long decalage = arrondir(fin, type.alignement);
        std::cout << i << ' ' << nom << ' ' << decalage << '\n';

        fin = decalage + type.taille;
        brut += type.taille;
        if (type.alignement > plusGrandAlignement) plusGrandAlignement = type.alignement;
    }

    const unsigned long long structure = arrondir(fin, plusGrandAlignement);
    std::cout << "BRUT " << brut << '\n';
    std::cout << "STRUCTURE " << structure << '\n';
    std::cout << "DATAGRAMME " << structure + 28 << '\n';

    long long l = 0;
    std::cin >> l;
    for (long long j = 0; j < l; ++j) {
        unsigned long long personnes = 0;
        unsigned long long cadence = 0;
        std::cin >> personnes >> cadence;

        const unsigned long long octets = structure * personnes * cadence;
        const unsigned long long dixiemes = (octets * 10 + 512) / 1024;
        std::cout << personnes << ' ' << cadence << ' ' << octets << ' '
                  << dixiemes / 10 << '.' << dixiemes % 10 << '\n';
    }
    return 0;
}
