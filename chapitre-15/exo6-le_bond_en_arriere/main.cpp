// Chapitre 15, exercice 6 : le bond en arrière.
// Deux récepteurs de poses : SANS applique tout, AVEC jette les paquets
// dont le numéro est inférieur au dernier appliqué.
#include <iostream>

// Ce que retient un récepteur des paquets qu'il a appliqués.
struct Recepteur {
    bool aApplique = false;
    long long dernierNumero = 0;
    long long dernierePosition = 0;
    long long bonds = 0;
    long long reculMax = 0;

    void appliquer(long long numero, long long position) {
        if (aApplique) {
            if (numero < dernierNumero) ++bonds;
            if (dernierePosition - position > reculMax) reculMax = dernierePosition - position;
        }
        aApplique = true;
        dernierNumero = numero;
        dernierePosition = position;
    }
};

int main() {
    long long n = 0;
    std::cin >> n;

    Recepteur sans;
    Recepteur avec;
    long long plusGrandRecu = 0;
    long long desordre = 0;
    long long jetes = 0;

    for (long long i = 1; i <= n; ++i) {
        long long numero = 0;
        long long position = 0;
        std::cin >> numero >> position;

        if (i > 1 && numero < plusGrandRecu) ++desordre;
        if (i == 1 || numero > plusGrandRecu) plusGrandRecu = numero;

        sans.appliquer(numero, position);
        std::cout << i << ' ' << numero << " SANS " << position << " AVEC ";

        if (avec.aApplique && numero < avec.dernierNumero) {
            std::cout << "JETE\n";
            ++jetes;
        } else {
            avec.appliquer(numero, position);
            std::cout << position << '\n';
        }
    }

    std::cout << "BONDS SANS " << sans.bonds << " AVEC " << avec.bonds << '\n';
    std::cout << "RECUL_MAX SANS " << sans.reculMax << " AVEC " << avec.reculMax << '\n';
    std::cout << "DESORDRE " << desordre << " SUR " << n << '\n';
    std::cout << "JETES " << jetes << '\n';
    return 0;
}
