// Chapitre 17, exercice 4 : le backend OpenXR.
// L'application ne parle qu'a l'interface Backend. Au demarrage, on cherche
// un runtime (ENV, puis LOADER, puis DIRECT), on tente de lier la session,
// et si cela echoue on redescend vers le simulateur, puis vers le rendu
// logiciel. Le programme ne s'arrete jamais faute de casque.

#include <iostream>
#include <memory>
#include <string>

// L'interface : tout ce que l'application a le droit de connaitre.
class Backend {
public:
    virtual ~Backend() = default;
    virtual std::string Nom() const = 0;
    virtual int Niveau() const = 0;
    virtual int Cadence() const = 0;
};

class Casque : public Backend {
public:
    explicit Casque(int hz) : mHz(hz) {}
    std::string Nom() const override { return "CASQUE"; }
    int Niveau() const override { return 1; }
    int Cadence() const override { return mHz; }

private:
    int mHz;
};

class Simulateur : public Backend {
public:
    std::string Nom() const override { return "SIMULATEUR"; }
    int Niveau() const override { return 2; }
    int Cadence() const override { return 72; }
};

class Logiciel : public Backend {
public:
    std::string Nom() const override { return "LOGICIEL"; }
    int Niveau() const override { return 3; }
    int Cadence() const override { return 72; }
};

// L'application : elle ne recoit que l'interface et ne teste jamais le nom
// du backend pour decider quoi faire.
void Application(const Backend& b, const std::string& scenario, std::ostream& sortie) {
    sortie << scenario << " NIVEAU " << b.Niveau() << " BACKEND " << b.Nom()
           << " CADENCE " << b.Cadence() << '\n';
}

int main() {
    int N = 0;
    if (!(std::cin >> N)) N = 0;

    int parNiveau[4] = {0, 0, 0, 0};

    for (int i = 0; i < N; ++i) {
        std::string nom, ordre;
        int env = 0, loader = 0, direct = 0, liaison = 0, carte = 0, hz = 0;
        if (!(std::cin >> nom >> env >> loader >> direct >> liaison >> carte >> ordre >> hz)) break;

        // 1. Trouver le runtime : le premier drapeau a 1 gagne.
        std::string runtime = "AUCUN";
        if (env == 1) {
            runtime = "ENV";
        } else if (loader == 1) {
            runtime = "LOADER";
        } else if (direct == 1) {
            runtime = "DIRECT";
        }
        std::cout << nom << " RUNTIME " << runtime << '\n';

        // 2. Lier la session : il faut la liaison ET le bon ordre
        //    (session creee avant le peripherique graphique).
        bool lie = false;
        if (runtime != "AUCUN") {
            if (liaison == 1 && ordre == "S") {
                lie = true;
                std::cout << nom << " LIAISON REUSSIE\n";
            } else if (liaison == 1) {
                std::cout << nom << " LIAISON ECHEC_ORDRE\n";
            } else {
                std::cout << nom << " LIAISON ECHEC\n";
            }
        }

        // 3. Choisir le backend, en redescendant si besoin.
        std::unique_ptr<Backend> backend;
        if (lie) {
            backend = std::make_unique<Casque>(hz);
        } else if (carte == 1) {
            backend = std::make_unique<Simulateur>();
        } else {
            backend = std::make_unique<Logiciel>();
        }

        Application(*backend, nom, std::cout);
        ++parNiveau[backend->Niveau()];
    }

    std::cout << "CASQUE " << parNiveau[1] << " SIMULATEUR " << parNiveau[2]
              << " LOGICIEL " << parNiveau[3] << '\n';
    return 0;
}
