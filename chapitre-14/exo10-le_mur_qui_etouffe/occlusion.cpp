// Chapitre 14, exercice 10 : le mur qui etouffe.
// Compte, vu de dessus et en centimetres, les rayons qu'un mur coupe entre
// l'auditeur et la source : un rayon seul, puis trois rayons, et en deduit
// le volume et la frequence de coupure du passe-bas, en milliemes.
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <vector>

namespace {

struct Point {
    long long x;
    long long z;
};

struct Segment {
    Point a;
    Point b;
};

// Signe du produit vectoriel (b - a) x (c - a) : -1, 0 ou 1.
int orientation(Point a, Point b, Point c) {
    const long long v = (b.x - a.x) * (c.z - a.z) - (b.z - a.z) * (c.x - a.x);
    return (v > 0) - (v < 0);
}

// c est-il dans la boite de [a, b] ? (utilise quand a, b, c sont alignes)
bool surSegment(Point a, Point b, Point c) {
    return std::min(a.x, b.x) <= c.x && c.x <= std::max(a.x, b.x) &&
           std::min(a.z, b.z) <= c.z && c.z <= std::max(a.z, b.z);
}

// Les segments se coupent ou se touchent, bouts et alignements compris.
bool seCoupent(const Segment& s, const Segment& t) {
    const int o1 = orientation(s.a, s.b, t.a);
    const int o2 = orientation(s.a, s.b, t.b);
    const int o3 = orientation(t.a, t.b, s.a);
    const int o4 = orientation(t.a, t.b, s.b);
    if (o1 != o2 && o3 != o4) {
        return true;
    }
    if (o1 == 0 && surSegment(s.a, s.b, t.a)) return true;
    if (o2 == 0 && surSegment(s.a, s.b, t.b)) return true;
    if (o3 == 0 && surSegment(t.a, t.b, s.a)) return true;
    if (o4 == 0 && surSegment(t.a, t.b, s.b)) return true;
    return false;
}

bool estBloque(const Segment& rayon, const std::vector<Segment>& murs) {
    for (const Segment& mur : murs) {
        if (seCoupent(rayon, mur)) {
            return true;
        }
    }
    return false;
}

}  // namespace

int main() {
    long long e = 0;
    Point source{};
    long long nbMurs = 0;
    if (!(std::cin >> e >> source.x >> source.z >> nbMurs)) {
        return 0;
    }

    std::vector<Segment> murs;
    for (long long i = 0; i < nbMurs; ++i) {
        Segment m{};
        std::cin >> m.a.x >> m.a.z >> m.b.x >> m.b.z;
        murs.push_back(m);
    }

    // Trois cibles : la source, puis decalee de e en x, puis en z.
    const Point cibles[3] = {source, {source.x + e, source.z}, {source.x, source.z + e}};

    long long n = 0;
    std::cin >> n;

    long long sautUn = 0;
    long long sautTrois = 0;
    long long precedentUn = 0;
    long long precedentTrois = 0;

    for (long long i = 1; i <= n; ++i) {
        Point auditeur{};
        std::cin >> auditeur.x >> auditeur.z;

        long long b3 = 0;
        long long b1 = 0;
        for (int r = 0; r < 3; ++r) {
            if (estBloque({auditeur, cibles[r]}, murs)) {
                ++b3;
                if (r == 0) {
                    b1 = 1;
                }
            }
        }

        const long long v1 = 1000 - 700 * b1;
        const long long c1 = 1000 - 900 * b1;
        const long long v3 = std::llround(1000.0 - 700.0 * static_cast<double>(b3) / 3.0);
        const long long c3 = 1000 - 300 * b3;

        if (i > 1) {
            sautUn = std::max(sautUn, std::llabs(v1 - precedentUn));
            sautTrois = std::max(sautTrois, std::llabs(v3 - precedentTrois));
        }
        precedentUn = v1;
        precedentTrois = v3;

        std::printf("%lld UN %lld %lld %lld TROIS %lld %lld %lld\n", i, b1, v1, c1, b3, v3, c3);
    }

    std::printf("SAUT_MAX UN %lld TROIS %lld\n", sautUn, sautTrois);
    return 0;
}
