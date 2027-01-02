// Chapitre 17, exercice 10 : la mesure de l'apprentissage.
// Deux groupes apprennent le meme geste, l'un dans un lieu virtuel, l'autre
// avec une notice. On compare leurs notes juste apres la seance, puis une
// semaine plus tard. Une moyenne plus haute ne suffit pas : le verdict
// demande un ecart net sur toutes les paires de notes.

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

static std::vector<int> LireNotes(int n) {
    std::vector<int> notes(static_cast<std::size_t>(n), 0);
    for (int& note : notes) std::cin >> note;
    return notes;
}

// Moyenne en dixiemes, arrondie, calculee en entiers.
static std::string Moyenne(const std::vector<int>& notes) {
    long n = static_cast<long>(notes.size());
    long somme = 0;
    for (int note : notes) somme += note;
    long dixiemes = (20 * somme + n) / (2 * n);
    return std::to_string(dixiemes / 10) + "." + std::to_string(dixiemes % 10);
}

static void Seance(const std::string& titre, const std::vector<int>& lieu, const std::vector<int>& notice) {
    // Chaque note du lieu contre chaque note de la notice.
    long gagne = 0, perd = 0;
    for (int a : lieu) {
        for (int b : notice) {
            if (a > b) ++gagne;
            else if (a < b) ++perd;
        }
    }

    std::string verdict = "INDISTINCT";
    if (gagne > perd && gagne >= 3 * perd) {
        verdict = "LIEU";
    } else if (perd > gagne && perd >= 3 * gagne) {
        verdict = "NOTICE";
    }

    std::cout << titre << " LIEU " << Moyenne(lieu) << " NOTICE " << Moyenne(notice)
              << " GAGNE " << gagne << " PERD " << perd << " VERDICT " << verdict << '\n';
}

int main() {
    int nA = 0, nB = 0;
    if (!(std::cin >> nA >> nB) || nA < 1 || nB < 1) return 0;

    std::vector<int> lieuImmediat = LireNotes(nA);
    std::vector<int> lieuDiffere = LireNotes(nA);
    std::vector<int> noticeImmediat = LireNotes(nB);
    std::vector<int> noticeDiffere = LireNotes(nB);

    Seance("IMMEDIAT", lieuImmediat, noticeImmediat);
    Seance("DIFFERE", lieuDiffere, noticeDiffere);

    int grand = std::max(nA, nB);
    int petit = std::min(nA, nB);
    std::cout << "TAILLES " << nA << ' ' << nB << ' '
              << (2 * grand > 3 * petit ? "DESEQUILIBRE" : "EQUILIBRE") << '\n';
    return 0;
}
