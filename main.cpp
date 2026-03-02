#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <queue>
#include <limits>
#include <tuple>
#include <iomanip>
#include <fstream>
#include <cmath>

using namespace std;

class UnionFind {
private:
    vector<int> parent, rang;

public:
    UnionFind(int n) {
        parent.resize(n);
        rang.resize(n, 0);
        for (int i = 0; i < n; i++)
            parent[i] = i;
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);
        return parent[x];
    }

    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX != rootY) {
            if (rang[rootX] < rang[rootY])
                parent[rootX] = rootY;
            else if (rang[rootX] > rang[rootY])
                parent[rootY] = rootX;
            else {
                parent[rootY] = rootX;
                rang[rootX]++;
            }
        }
    }
};


class Graf {
private:
    int n;
    vector<tuple<int, int, int> > muchii;
    vector<vector<pair<int, int> > > adj;

public:
    Graf(int noduri) : n(noduri) {
        adj.resize(n);
    }

    void adaugaMuchie(int u, int v, int cost) {
        muchii.push_back({cost, u, v});
        adj[u].push_back({v, cost});
        adj[v].push_back({u, cost});
    }

    pair<long long, long long> kruskalMST() {
        long long iteratii = 0, costTotal = 0;
        UnionFind uf(n);
        vector<tuple<int, int, int> > rezultat;

        iteratii += muchii.size() * log2(max(1.0, (double) muchii.size()));
        sort(muchii.begin(), muchii.end());

        for (auto &[cost, u, v]: muchii) {
            iteratii++;
            if (uf.find(u) != uf.find(v)) {
                uf.unite(u, v);
                rezultat.push_back({u, v, cost});
                costTotal += cost;
                if (rezultat.size() == n - 1) break;
            }
        }
        return {costTotal, iteratii};
    }

    pair<long long, long long> primMST() {
        long long iteratii = 0, costTotal = 0;
        vector<bool> inAPM(n, false);
        vector<int> cheie(n, numeric_limits<int>::max());
        vector<int> parinte(n, -1);
        priority_queue<pair<int, int>, vector<pair<int, int> >, greater<pair<int, int> > > pq;

        cheie[0] = 0;
        pq.push({0, 0});

        while (!pq.empty()) {
            iteratii++;
            int u = pq.top().second;
            pq.pop();

            if (inAPM[u]) continue;

            inAPM[u] = true;
            if (parinte[u] != -1)
                costTotal += cheie[u];

            for (auto &[v, cost]: adj[u]) {
                iteratii++;
                if (!inAPM[v] && cost < cheie[v]) {
                    cheie[v] = cost;
                    parinte[v] = u;
                    pq.push({cheie[v], v});
                }
            }
        }
        return {costTotal, iteratii};
    }

    int getNumarNoduri() const { return n; }
    int getNumarMuchii() const { return muchii.size(); }

    double getDensitate() const {
        int maxMuchii = n * (n - 1) / 2;
        return static_cast<double>(muchii.size()) / maxMuchii;
    }
};


class GeneratorGraf {
private:
    mt19937 rng;

public:
    GeneratorGraf() : rng(random_device{}()) {
    }

    Graf genereazaCazFavorabil(int n) {
        Graf g(n);
        uniform_int_distribution<int> distCost(1, 100);
        for (int i = 1; i < n; i++) {
            int parinte = uniform_int_distribution<int>(0, i - 1)(rng);
            g.adaugaMuchie(parinte, i, distCost(rng));
        }
        return g;
    }

    Graf genereazaCazDefavorabil(int n) {
        Graf g(n);
        uniform_int_distribution<int> distCost(1, 100);
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                g.adaugaMuchie(i, j, distCost(rng));
        return g;
    }

    Graf genereazaCazMediu(int n, double densitate) {
        Graf g(n);
        uniform_int_distribution<int> distCost(1, 100);
        uniform_int_distribution<int> distNod(0, n - 1);

        for (int i = 1; i < n; i++) {
            int parinte = uniform_int_distribution<int>(0, i - 1)(rng);
            g.adaugaMuchie(parinte, i, distCost(rng));
        }

        int maxMuchiiAditionale = (n * (n - 1) / 2) - (n - 1);
        int target = static_cast<int>(densitate * maxMuchiiAditionale);

        for (int i = 0; i < target; i++) {
            int u = distNod(rng);
            int v = distNod(rng);
            if (u != v)
                g.adaugaMuchie(u, v, distCost(rng));
        }

        return g;
    }
};


void afiseazaTabelHeader() {
    cout << "\n" << string(120, '=') << endl;
    cout << "| " << left << setw(15) << "Caz"
            << " | " << setw(8) << "Noduri"
            << " | " << setw(8) << "Muchii"
            << " | " << setw(10) << "Densitate"
            << " | " << setw(12) << "Cost Kruskal"
            << " | " << setw(12) << "Cost Prim"
            << " | " << setw(15) << "Iteratii Kruskal"
            << " | " << setw(13) << "Iteratii Prim"
            << " |" << endl;
    cout << string(120, '=') << endl;
}

void afiseazaRandTabel(const string &caz, const Graf &graf,
                       long long costKruskal, long long costPrim,
                       long long iterKruskal, long long iterPrim,
                       ofstream &fisier) {
    cout << "| " << left << setw(15) << caz
            << " | " << setw(8) << graf.getNumarNoduri()
            << " | " << setw(8) << graf.getNumarMuchii()
            << " | " << setw(10) << fixed << setprecision(3) << graf.getDensitate()
            << " | " << setw(12) << costKruskal
            << " | " << setw(12) << costPrim
            << " | " << setw(15) << iterKruskal
            << " | " << setw(13) << iterPrim
            << " |" << endl;

    fisier << caz << ","
            << graf.getNumarNoduri() << ","
            << graf.getNumarMuchii() << ","
            << fixed << setprecision(3) << graf.getDensitate() << ","
            << costKruskal << ","
            << costPrim << ","
            << iterKruskal << ","
            << iterPrim << "\n";
}


int main() {
    int n;
    cout << "Introduceti numarul de noduri: ";
    cin >> n;

    if (n < 2) {
        cout << "Numarul de noduri trebuie sa fie cel putin 2!\n";
        return 1;
    }

    GeneratorGraf generator;
    Graf grafCurent(n);
    int optiune;
    bool existaGraf = false;

    do {
        cout << "\n===== MENIU PRINCIPAL =====\n";
        cout << "1. Genereaza graf favorabil\n";
        cout << "2. Genereaza graf defavorabil\n";
        cout << "3. Genereaza graf mediu (introdu densitate)\n";
        cout << "4. Aplica Kruskal pe graful curent\n";
        cout << "5. Aplica Prim pe graful curent\n";
        cout << "6. Afiseaza si salveaza comparatia completa (favorabil, mediu, defavorabil)\n";
        cout << "0. Iesire\n";
        cout << "Alegeti o optiune: ";
        cin >> optiune;

        switch (optiune) {
            case 1:
                grafCurent = generator.genereazaCazFavorabil(n);
                existaGraf = true;
                cout << "Graf favorabil generat!\n";
                break;

            case 2:
                grafCurent = generator.genereazaCazDefavorabil(n);
                existaGraf = true;
                cout << "Graf defavorabil generat!\n";
                break;

            case 3: {
                double dens;
                cout << "Introdu densitatea (0 - 1): ";
                cin >> dens;
                grafCurent = generator.genereazaCazMediu(n, dens);
                existaGraf = true;
                cout << "Graf mediu generat cu densitate " << dens << "!\n";
                break;
            }

            case 4:
                if (!existaGraf) cout << "Genereaza mai intai un graf!\n";
                else {
                    auto [cost, it] = grafCurent.kruskalMST();
                    cout << "Rezultat Kruskal:\n  Cost total = " << cost << "\n  Iteratii = " << it << "\n";
                }
                break;

            case 5:
                if (!existaGraf) cout << "Genereaza mai intai un graf!\n";
                else {
                    auto [cost, it] = grafCurent.primMST();
                    cout << "Rezultat Prim:\n  Cost total = " << cost << "\n  Iteratii = " << it << "\n";
                }
                break;

            case 6: {
                ofstream fisier("rezultate_grafuri.txt");
                fisier << "Caz,Noduri,Muchii,Densitate,CostKruskal,CostPrim,IteratiiKruskal,IteratiiPrim\n";

                afiseazaTabelHeader();

                Graf gf = generator.genereazaCazFavorabil(n);
                auto [cfK, itfK] = gf.kruskalMST();
                auto [cfP, itfP] = gf.primMST();
                afiseazaRandTabel("Favorabil", gf, cfK, cfP, itfK, itfP, fisier);

                Graf gm = generator.genereazaCazMediu(n, 0.5);
                auto [cmK, itmK] = gm.kruskalMST();
                auto [cmP, itmP] = gm.primMST();
                afiseazaRandTabel("Mediu", gm, cmK, cmP, itmK, itmP, fisier);

                Graf gd = generator.genereazaCazDefavorabil(n);
                auto [cdK, itdK] = gd.kruskalMST();
                auto [cdP, itdP] = gd.primMST();3
                afiseazaRandTabel("Defavorabil", gd, cdK, cdP, itdK, itdP, fisier);

                fisier.close();
                cout << string(120, '=') << endl;
                cout << "\nRezultatele au fost salvate in fisierul 'rezultate_grafuri.txt'.\n";
                break;
            }

            case 0:
                cout << "Program terminat.\n";
                break;

            default:
                cout << "Optiune invalida! Reincercati.\n";
        }
    } while (optiune != 0);

    return 0;
}
