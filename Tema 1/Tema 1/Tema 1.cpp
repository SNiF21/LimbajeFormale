#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <cstdlib>
#include <ctime>

using namespace std;

struct Productie {
    string stanga;
    vector<string> dreapta;
};

struct Gramatica {
    vector<string> neterminale;
    vector<string> terminale;
    string simbolStart;
    vector<Productie> productii;
};

int alegeStrategie() {
    cout << "Alege tipul de derivare:\n";
    cout << " 1. Derivare extrem stanga\n";
    cout << " 2. Derivare extrem dreapta\n";
    int optiune;
    cin >> optiune;

    if (optiune == 2) {
        return 2;
    }
    return 1;
}

bool esteNeterminal(const Gramatica& G, const string& simbol) {
    for (int i = 0; i < G.neterminale.size(); i++) {
        if (G.neterminale[i] == simbol) {
            return true;
        }
    }
    return false;
}

Gramatica citesteGramatica(const string& numeFisier) {
    ifstream fin(numeFisier);
    if (!fin) {
        cout << "Eroare la deschiderea fisierului!\n";
        exit(1);
    }

    Gramatica G;
    string linie, simbol;

    getline(fin, linie);
    istringstream ssN(linie.substr(3));
    while (ssN >> simbol) {
        G.neterminale.push_back(simbol);
    }

    getline(fin, linie);
    istringstream ssT(linie.substr(3));
    while (ssT >> simbol) {
        G.terminale.push_back(simbol);
    }

    getline(fin, linie);
    istringstream ssS(linie.substr(3));
    ssS >> G.simbolStart;

    getline(fin, linie);
    int nrProductii = stoi(linie.substr(3));

    for (int i = 0; i < nrProductii; i++) {
        getline(fin, linie);

        int pozSageata = linie.find("->");
        string parteaStanga;
        istringstream ssStanga(linie.substr(0, pozSageata));
        ssStanga >> parteaStanga;

        string parteaDreapta = linie.substr(pozSageata + 2);
        istringstream ssDreapta(parteaDreapta);
        string alternativa;

        while (getline(ssDreapta, alternativa, '|')) {
            Productie p;
            p.stanga = parteaStanga;

            istringstream ssSimboluri(alternativa);
            while (ssSimboluri >> simbol) {
                p.dreapta.push_back(simbol);
            }

            G.productii.push_back(p);
        }
    }

    return G;
}

int gasesteNeterminal(const vector<string>& secventa, const Gramatica& G, int strategie) {
    if (strategie == 1) {
        for (int i = 0; i < secventa.size(); i++) {
            if (esteNeterminal(G, secventa[i])) {
                return i;
            }
        }
    }
    else {
        for (int i = secventa.size() - 1; i >= 0; i--) {
            if (esteNeterminal(G, secventa[i])) {
                return i;
            }
        }
    }
    return -1;
}

string genereazaSecventa(const Gramatica& G, int strategie, int lungimeMaxima = 60) {
    vector<string> secventa;
    secventa.push_back(G.simbolStart);

    cout << secventa[0];

    while (secventa.size() <= lungimeMaxima) {
        int poz = gasesteNeterminal(secventa, G, strategie);
        if (poz == -1) {
            break;
        }

        string neterminalCurent = secventa[poz];

        vector<Productie> potrivite;
        for (int i = 0; i < G.productii.size(); i++) {
            if (G.productii[i].stanga == neterminalCurent) {
                potrivite.push_back(G.productii[i]);
            }
        }

        int ales = rand() % potrivite.size();
        Productie P = potrivite[ales];

        vector<string> secventaNoua;
        for (int i = 0; i < poz; i++) {
            secventaNoua.push_back(secventa[i]);
        }
        for (int i = 0; i < P.dreapta.size(); i++) {
            secventaNoua.push_back(P.dreapta[i]);
        }
        for (int i = poz + 1; i < secventa.size(); i++) {
            secventaNoua.push_back(secventa[i]);
        }
        secventa = secventaNoua;

        cout << " -> ";
        for (int i = 0; i < secventa.size(); i++) {
            cout << secventa[i];
        }
    }

    cout << endl;

    string rezultat = "";
    for (int i = 0; i < secventa.size(); i++) {
        rezultat += secventa[i];
    }
    return rezultat;
}

int main() {
    srand(time(0));

    Gramatica G = citesteGramatica("file.txt");
    int strategie = alegeStrategie();

    int nrSecvente;
    cout << "Introdu numarul de siruri: ";
    cin >> nrSecvente;

    for (int i = 1; i <= nrSecvente; i++) {
        string rezultat = genereazaSecventa(G, strategie);
        cout << "Sir " << i << ": " << rezultat << endl;
    }

    return 0;
}