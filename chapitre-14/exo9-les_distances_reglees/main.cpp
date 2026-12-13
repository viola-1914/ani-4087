// Chapitre 14, exercice 9 : les distances reglees.
// Gain d'une source selon sa distance, pour quatre modeles d'attenuation.
// Selon le modele, la distance maximale coupe le son ou etire la courbe.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Configuration {
    std::string modele;
    double min;
    double max;
    double chute;  // c = r / 100, sans division entiere
};

double borner(double g) { return std::min(1.0, std::max(0.0, g)); }

double gain(const Configuration& cfg, double dist) {
    if (cfg.modele == "INVERSE") {
        if (dist < cfg.min) {
            return 1.0;
        }
        if (dist > cfg.max) {  // a max exactement, on ne coupe pas encore
            return 0.0;
        }
        return cfg.min / (cfg.min + cfg.chute * (dist - cfg.min));
    }
    if (cfg.modele == "LINEAIRE") {
        return borner(1.0 - cfg.chute * (dist - cfg.min) / (cfg.max - cfg.min));
    }
    if (cfg.modele == "EXPONENTIEL") {
        if (dist < cfg.min) {
            return 1.0;
        }
        return borner(std::pow(dist / cfg.min, -cfg.chute));  // pas de coupure apres max
    }
    return 1.0;  // AUCUN
}

// Affiche une valeur en milliemes avec trois chiffres apres le point.
void afficherMilliemes(long long m) {
    std::printf("%lld.%03lld", m / 1000, m % 1000);
}

}  // namespace

int main() {
    int k = 0;
    if (!(std::cin >> k)) {
        return 0;
    }

    std::vector<Configuration> configs;
    for (int i = 0; i < k; ++i) {
        Configuration cfg;
        long long mn = 0, mx = 0, r = 0;
        std::cin >> cfg.modele >> mn >> mx >> r;
        cfg.min = static_cast<double>(mn);
        cfg.max = static_cast<double>(mx);
        cfg.chute = static_cast<double>(r) / 100.0;
        configs.push_back(cfg);
    }

    int n = 0;
    std::cin >> n;
    std::vector<long long> distances(n > 0 ? n : 0);
    for (int j = 0; j < n; ++j) {
        std::cin >> distances[j];
    }

    for (int i = 0; i < k; ++i) {
        long long plusGrand = 0;
        long long plusPetit = 0;
        for (int j = 0; j < n; ++j) {
            // Gain arrondi au millieme ; l'ecart se calcule sur ces valeurs.
            const long long m = std::llround(gain(configs[i], static_cast<double>(distances[j])) * 1000.0);
            if (j == 0 || m > plusGrand) {
                plusGrand = m;
            }
            if (j == 0 || m < plusPetit) {
                plusPetit = m;
            }
            std::printf("%d %lld ", i + 1, distances[j]);
            afficherMilliemes(m);
            std::printf("\n");
        }
        std::printf("%d ECART ", i + 1);
        afficherMilliemes(n > 0 ? plusGrand - plusPetit : 0);
        std::printf("\n");
    }
    return 0;
}
