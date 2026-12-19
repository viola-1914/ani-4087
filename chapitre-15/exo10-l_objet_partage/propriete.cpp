// Chapitre 15, exercice 10 : l'objet partagé.
// L'hôte arbitre la propriété d'un objet que deux personnes veulent saisir.
// Il tranche dans l'ordre où les demandes lui arrivent.
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Message {
    long long arrivee;
    long long id;
    std::string action;
};

int main() {
    long long n = 0;
    std::cin >> n;

    std::vector<Message> messages;
    for (long long k = 0; k < n; ++k) {
        long long envoi = 0, id = 0, latence = 0;
        std::string action;
        std::cin >> envoi >> id >> action >> latence;
        messages.push_back({envoi + latence, id, action});
    }

    // Seul l'ordre d'arrivée chez l'hôte compte ; à égalité, l'ordre de l'entrée (tri stable).
    std::stable_sort(messages.begin(), messages.end(),
                     [](const Message& a, const Message& b) { return a.arrivee < b.arrivee; });

    long long proprietaire = 0;   // 0 : l'objet est libre, il appartient à l'hôte
    long long accordes = 0, refuses = 0, ignores = 0;

    for (const Message& m : messages) {
        std::string resultat;
        if (m.action == "PRENDRE") {
            if (proprietaire == 0) {
                proprietaire = m.id;
                resultat = "ACCORDE";
                ++accordes;
            } else {
                resultat = "REFUSE";
                ++refuses;
            }
        } else {
            if (proprietaire == m.id) {
                proprietaire = 0;
                resultat = "RENDU";
            } else {
                resultat = "IGNORE";
                ++ignores;
            }
        }
        std::cout << m.arrivee << ' ' << m.id << ' ' << m.action << ' ' << resultat << '\n';
    }

    std::cout << "ACCORDES " << accordes << " REFUSES " << refuses << " IGNORES " << ignores << '\n';
    std::cout << "PROPRIETAIRE " << proprietaire << '\n';
    return 0;
}
