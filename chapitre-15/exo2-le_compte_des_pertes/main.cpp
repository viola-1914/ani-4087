// Chapitre 15, exercice 2 : le compte des pertes.
// Compter, côté réception, les paquets perdus d'après leur numéro,
// et la plus longue rafale de pertes.
#include <iostream>
#include <set>

int main() {
    unsigned long long intervalle = 0;
    unsigned long long borne = 0;
    long long n = 0;
    std::cin >> intervalle >> borne >> n;

    std::set<unsigned long long> numeros;   // chaque numéro une seule fois, triés
    for (long long k = 0; k < n; ++k) {
        unsigned long long numero = 0;
        std::cin >> numero;
        numeros.insert(numero);
    }

    unsigned long long recus = 0, doublons = 0, attendus = 0, perdus = 0;
    unsigned long long rafale = 0, silence = 0, tauxCentiemes = 0;

    if (n > 0) {
        recus = numeros.size();
        doublons = static_cast<unsigned long long>(n) - recus;
        attendus = *numeros.rbegin() - *numeros.begin() + 1;
        perdus = attendus - recus;

        // La plus longue suite de numéros absents entre deux numéros reçus voisins.
        unsigned long long precedent = *numeros.begin();
        for (unsigned long long numero : numeros) {
            if (numero > precedent + 1 && numero - precedent - 1 > rafale) {
                rafale = numero - precedent - 1;
            }
            precedent = numero;
        }
        silence = (rafale + 1) * intervalle;

        // Taux en centièmes de pour cent, arrondi au plus proche (moitié vers le haut),
        // calculé en entiers : (2 * perdus * 10000 + attendus) / (2 * attendus).
        unsigned __int128 numerateur =
            static_cast<unsigned __int128>(perdus) * 20000u + attendus;
        unsigned __int128 denominateur = static_cast<unsigned __int128>(attendus) * 2u;
        tauxCentiemes = static_cast<unsigned long long>(numerateur / denominateur);
    }

    std::cout << "RECUS " << recus << '\n';
    std::cout << "DOUBLONS " << doublons << '\n';
    std::cout << "ATTENDUS " << attendus << '\n';
    std::cout << "PERDUS " << perdus << '\n';
    std::cout << "TAUX " << tauxCentiemes / 100 << '.'
              << (tauxCentiemes % 100 < 10 ? "0" : "") << tauxCentiemes % 100 << '\n';
    std::cout << "RAFALE " << rafale << '\n';
    std::cout << "SILENCE " << silence << '\n';
    std::cout << "VERDICT " << (silence > borne ? "FIGE" : "FLUIDE") << '\n';
    return 0;
}
