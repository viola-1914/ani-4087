// Chapitre 17, exercice 1 : la compression des poses.
// Pour chaque schema, on compte les bits d'une pose, les octets, le facteur
// de compression par rapport a 28 octets, et l'erreur de position en
// micrometres. Puis on designe le meilleur schema qui reste sous le seuil.

#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

struct Schema {
    std::string nom;
    std::int64_t octets = 0;
    std::int64_t erreur = 0;
    bool ok = false;
};

int main() {
    std::int64_t R = 0, S = 0;
    std::int64_t K = 0;
    if (!(std::cin >> R >> S)) {
        std::cout << "MEILLEUR AUCUN\n";
        return 0;
    }
    if (!(std::cin >> K)) K = 0;

    std::vector<Schema> schemas;
    for (std::int64_t i = 0; i < K; ++i) {
        std::string nom;
        std::int64_t bp = 0, bq = 0;
        if (!(std::cin >> nom >> bp >> bq)) break;

        // Bits : trois coordonnees de position, puis le quaternion.
        // Un quaternion a 32 bits garde ses 4 composantes ; sinon on en
        // envoie 3, plus 2 bits pour dire laquelle manque.
        std::int64_t bitsQuaternion = (bq == 32) ? 128 : 2 + 3 * bq;
        std::int64_t bits = 3 * bp + bitsQuaternion;

        // Octets, arrondis a l'entier superieur.
        std::int64_t octets = (bits + 7) / 8;

        // Facteur 28 / octets, en centiemes, arrondi, calcule en entiers.
        std::int64_t centiemes = (5600 + octets) / (2 * octets);

        // Erreur : un demi-pas de quantification, en micrometres,
        // arrondi a l'entier superieur. 2^31 ne tient pas dans un int :
        // on calcule en 64 bits.
        std::int64_t erreur = 0;
        if (bp != 32) {
            std::int64_t n = (std::int64_t{1} << bp) - 1;
            std::int64_t numerateur = 1000 * R;
            erreur = (numerateur + n - 1) / n;
        }

        // Verdict : trop gros au-dessus de 9 octets (3 x o > 28), puis
        // perceptible si l'erreur depasse strictement le seuil.
        std::string verdict;
        bool ok = false;
        if (3 * octets > 28) {
            verdict = "TROP_GROS";
        } else if (erreur > S) {
            verdict = "PERCEPTIBLE";
        } else {
            verdict = "OK";
            ok = true;
        }

        std::int64_t unites = centiemes / 100;
        std::int64_t reste = centiemes % 100;
        std::cout << nom << " BITS " << bits << " OCTETS " << octets
                  << " FACTEUR " << unites << '.' << (reste < 10 ? "0" : "") << reste
                  << " ERREUR " << erreur << ' ' << verdict << '\n';

        schemas.push_back({nom, octets, erreur, ok});
    }

    // Le meilleur : le moins d'octets, puis la plus petite erreur,
    // puis le premier dans l'ordre de l'entree.
    const Schema* meilleur = nullptr;
    for (const Schema& s : schemas) {
        if (!s.ok) continue;
        if (meilleur == nullptr || s.octets < meilleur->octets ||
            (s.octets == meilleur->octets && s.erreur < meilleur->erreur)) {
            meilleur = &s;
        }
    }
    std::cout << "MEILLEUR " << (meilleur ? meilleur->nom : std::string("AUCUN")) << '\n';
    return 0;
}
