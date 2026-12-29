// Chapitre 16, exercice 8 : deux configurations.
// On compare les temps d'image de la version de mise au point (Debug) et de la
// version livrable (Release) au budget d'une fréquence F, en entiers, et on
// compte les fausses alertes : les scènes qui ne dépassent qu'en Debug.
#include <iostream>
#include <string>

// Une image de t dixièmes de milliseconde tient si t × F <= 10000.
static bool tient(long long t, long long frequence) {
    return t * frequence <= 10000;
}

// a / b avec deux chiffres après le point, arrondi au plus proche, en entiers.
static std::string rapport(long long a, long long b) {
    if (b <= 0) {
        return "0.00";
    }
    long long centiemes = (a * 200 + b) / (2 * b);  // round(a * 100 / b)
    std::string decimales = std::to_string(centiemes % 100);
    if (decimales.size() < 2) {
        decimales = "0" + decimales;
    }
    return std::to_string(centiemes / 100) + "." + decimales;
}

int main() {
    long long frequence = 0;
    long long tailleDebug = 0;
    long long tailleRelease = 0;
    long long demarrageDebug = 0;
    long long demarrageRelease = 0;
    long long nombre = 0;
    std::cin >> frequence >> tailleDebug >> tailleRelease >> demarrageDebug >> demarrageRelease
        >> nombre;

    long long sommeDebug = 0;
    long long sommeRelease = 0;
    long long faussesAlertes = 0;
    long long vraisProblemes = 0;

    for (long long i = 1; i <= nombre; ++i) {
        long long d = 0;
        long long r = 0;
        if (!(std::cin >> d >> r)) {
            break;
        }
        sommeDebug += d;
        sommeRelease += r;

        bool debugTient = tient(d, frequence);
        bool releaseTient = tient(r, frequence);

        std::string verdict;
        if (debugTient && releaseTient) {
            verdict = "RIEN";
        } else if (!debugTient && releaseTient) {
            verdict = "FAUSSE_ALERTE";  // on aurait optimisé pour rien
            ++faussesAlertes;
        } else if (!debugTient && !releaseTient) {
            verdict = "VRAI_PROBLEME";
        } else {
            verdict = "A_VERIFIER";
        }
        if (!releaseTient) {
            ++vraisProblemes;  // la version livrée dépasse le budget
        }

        std::cout << i << ' ' << (debugTient ? "OK" : "TROP") << ' '
                  << (releaseTient ? "OK" : "TROP") << ' ' << verdict << '\n';
    }

    std::cout << "TAILLE " << rapport(tailleDebug, tailleRelease) << '\n';
    std::cout << "DEMARRAGE " << rapport(demarrageDebug, demarrageRelease) << '\n';
    if (nombre > 0) {
        // Sur les sommes, pas en moyenne de rapports.
        std::cout << "IMAGE " << rapport(sommeDebug, sommeRelease) << '\n';
    }
    std::cout << "FAUSSES_ALERTES " << faussesAlertes << " VRAIS_PROBLEMES " << vraisProblemes
              << '\n';
    return 0;
}
