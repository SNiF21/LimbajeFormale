#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <set>

using namespace std;

struct Regula
{
    string stanga;
    vector<string> dreapta;
};

struct Articol
{
    int idRegula;
    int punct;
};

set<string> N;
set<string> T;
string S;
vector<Regula> P;

map<string, set<string>> PRIM;
map<string, set<string>> URM;

vector<vector<Articol>> colectie;
map<int, map<string, int>> f;

map<int, map<string, string>> TA;
map<int, map<string, int>> TS;

void citesteGramatica(const string& cale)
{
    ifstream fisier(cale);
    P.push_back({ "",{} });

    string linie;
    while (getline(fisier, linie))
    {
        if (linie.find("->") != string::npos)
        {
            istringstream is(linie);
            string stg, sageata;
            if (is >> stg >> sageata && sageata == "->")
            {
                Regula r;
                r.stanga = stg;
                string atom;
                while (is >> atom)
                {
                    r.dreapta.push_back(atom);
                }
                P.push_back(r);
            }
        }
        else if (linie.find('=') != string::npos)
        {
            for (int i = 0; i < linie.size(); i++)
            {
                if (linie[i] == '=' || linie[i] == '{' || linie[i] == '}' || linie[i] == ',')
                {
                    linie[i] = ' ';
                }
            }

            istringstream is(linie);
            string cheie, atom;
            is >> cheie;

            if (cheie == "N")
            {
                while (is >> atom)
                {
                    N.insert(atom);
                }
            }
            else if (cheie == "T")
            {
                while (is >> atom)
                {
                    T.insert(atom);
                }
            }
            else if (cheie == "S")
            {
                is >> S;
            }
        }
    }

    P[0] = { S + "'",{ S } };
}

void CALCPRIM()
{
    for (string t : T)
    {
        PRIM[t].insert(t);
    }

    bool schimbat = true;
    while (schimbat)
    {
        schimbat = false;

        for (int i = 1; i < P.size(); i++)
        {
            string A = P[i].stanga;
            string primul = P[i].dreapta[0];
            int vechi = PRIM[A].size();

            for (string t : PRIM[primul])
            {
                PRIM[A].insert(t);
            }

            if (PRIM[A].size() > vechi)
            {
                schimbat = true;
            }
        }
    }
}

void CALCURM()
{
    URM[S].insert("$");

    bool schimbat = true;
    while (schimbat)
    {
        schimbat = false;

        for (int i = 1; i < P.size(); i++)
        {
            string A = P[i].stanga;
            vector<string> dr = P[i].dreapta;

            for (int j = 0; j < dr.size(); j++)
            {
                string B = dr[j];
                if (!N.count(B))
                {
                    continue;
                }

                int vechi = URM[B].size();

                if (j + 1 < dr.size())
                {
                    string urmator = dr[j + 1];
                    for (string t : PRIM[urmator])
                    {
                        URM[B].insert(t);
                    }
                }
                else
                {
                    for (string t : URM[A])
                    {
                        URM[B].insert(t);
                    }
                }

                if (URM[B].size() > vechi)
                {
                    schimbat = true;
                }
            }
        }
    }
}

vector<Articol> GENINC(vector<Articol> I)
{
    for (int k = 0; k < I.size(); k++)
    {
        int idRegula = I[k].idRegula;
        int punct = I[k].punct;
        vector<string> dr = P[idRegula].dreapta;

        if (punct < dr.size())
        {
            string X = dr[punct];
            if (N.count(X))
            {
                for (int j = 1; j < P.size(); j++)
                {
                    if (P[j].stanga == X)
                    {
                        bool exista = false;
                        for (int m = 0; m < I.size(); m++)
                        {
                            if (I[m].idRegula == j && I[m].punct == 0)
                            {
                                exista = true;
                                break;
                            }
                        }

                        if (!exista)
                        {
                            I.push_back({ j, 0 });
                        }
                    }
                }
            }
        }
    }
    return I;
}

vector<Articol> GENSALT(const vector<Articol>& I, const string& X)
{
    vector<Articol> M;

    for (int k = 0; k < I.size(); k++)
    {
        int idRegula = I[k].idRegula;
        int punct = I[k].punct;
        vector<string> dr = P[idRegula].dreapta;

        if (punct < dr.size() && dr[punct] == X)
        {
            M.push_back({ idRegula, punct + 1 });
        }
    }

    return GENINC(M);
}

int gasesteStare(const vector<Articol>& M)
{
    for (int i = 0; i < colectie.size(); i++)
    {
        if (colectie[i].size() != M.size())
        {
            continue;
        }

        bool egale = true;
        for (int k = 0; k < colectie[i].size(); k++)
        {
            bool gasit = false;
            for (int m = 0; m < M.size(); m++)
            {
                if (M[m].idRegula == colectie[i][k].idRegula && M[m].punct == colectie[i][k].punct)
                {
                    gasit = true;
                    break;
                }
            }

            if (!gasit)
            {
                egale = false;
                break;
            }
        }

        if (egale)
        {
            return i;
        }
    }
    return -1;
}

void COLECTIE()
{
    vector<Articol> I0;
    I0.push_back({ 0, 0 });
    colectie.push_back(GENINC(I0));

    vector<string> V;
    for (string nt : N)
    {
        V.push_back(nt);
    }
    for (string t : T)
    {
        V.push_back(t);
    }

    for (int i = 0; i < colectie.size(); i++)
    {
        for (int k = 0; k < V.size(); k++)
        {
            string X = V[k];
            vector<Articol> M = GENSALT(colectie[i], X);

            if (M.empty())
            {
                continue;
            }

            int idx = gasesteStare(M);
            if (idx == -1)
            {
                idx = colectie.size();
                colectie.push_back(M);
            }

            f[i][X] = idx;
        }
    }
}

void construiesteTabele()
{
    for (int i = 0; i < colectie.size(); i++)
    {
        for (int k = 0; k < colectie[i].size(); k++)
        {
            int idRegula = colectie[i][k].idRegula;
            int punct = colectie[i][k].punct;
            Regula r = P[idRegula];

            if (punct < r.dreapta.size())
            {
                string X = r.dreapta[punct];
                int j = f[i][X];

                if (T.count(X))
                {
                    TA[i][X] = "d" + to_string(j);
                }
                else
                {
                    TS[i][X] = j;
                }
            }
            else if (idRegula == 0)
            {
                TA[i]["$"] = "acc";
            }
            else
            {
                for (string t : URM[r.stanga])
                {
                    TA[i][t] = "r" + to_string(idRegula);
                }
            }
        }
    }
}

void afiseazaPRIM()
{
    cout << "PRIM:\n";
    for (string nt : N)
    {
        cout << "  PRIM(" << nt << ") = { ";
        for (string t : PRIM[nt])
        {
            cout << t << " ";
        }
        cout << "}\n";
    }
    cout << "\n";
}

void afiseazaURM()
{
    cout << "URM:\n";
    for (string nt : N)
    {
        cout << "  URM(" << nt << ") = { ";
        for (string t : URM[nt])
        {
            cout << t << " ";
        }
        cout << "}\n";
    }
    cout << "\n";
}

void afiseazaTabele()
{
    vector<string> coloaneTA;
    for (string t : T)
    {
        coloaneTA.push_back(t);
    }
    coloaneTA.push_back("$");

    cout << "Tabela de Actiuni (TA):\n";
    cout << "St\t";
    for (int j = 0; j < coloaneTA.size(); j++)
    {
        cout << coloaneTA[j] << "\t";
    }
    cout << "\n";

    for (int i = 0; i < colectie.size(); i++)
    {
        cout << i << "\t";
        for (int j = 0; j < coloaneTA.size(); j++)
        {
            string col = coloaneTA[j];
            if (TA.count(i) && TA[i].count(col))
            {
                cout << TA[i][col] << "\t";
            }
            else
            {
                cout << "-\t";
            }
        }
        cout << "\n";
    }

    cout << "\nTabela de Salt (TS):\n";
    cout << "St\t";
    for (string nt : N)
    {
        cout << nt << "\t";
    }
    cout << "\n";

    for (int i = 0; i < colectie.size(); i++)
    {
        cout << i << "\t";
        for (string nt : N)
        {
            if (TS.count(i) && TS[i].count(nt))
            {
                cout << TS[i][nt] << "\t";
            }
            else
            {
                cout << "-\t";
            }
        }
        cout << "\n";
    }
}

void salveazaTabele()
{
    ofstream fisierTA("TA.txt");
    ofstream fisierTS("TS.txt");

    for (int i = 0; i < colectie.size(); i++)
    {
        for (string t : T)
        {
            if (TA.count(i) && TA[i].count(t))
            {
                fisierTA << i << " " << t << " " << TA[i][t] << "\n";
            }
        }
        if (TA.count(i) && TA[i].count("$"))
        {
            fisierTA << i << " $ " << TA[i]["$"] << "\n";
        }
    }

    for (int i = 0; i < colectie.size(); i++)
    {
        for (string nt : N)
        {
            if (TS.count(i) && TS[i].count(nt))
            {
                fisierTS << i << " " << nt << " " << TS[i][nt] << "\n";
            }
        }
    }
}

/*
struct ElementStiva
{
    string simbol;
    int stare;
};

vector<ElementStiva> stiva;

void push(string simbol, int stare)
{
    stiva.push_back({ simbol, stare });
}

void pop(int count)
{
    for (int i = 0; i < count; i++)
    {
        if (!stiva.empty())
        {
            stiva.pop_back();
        }
    }
}

int iaNumar(const string& text)
{
    int nr = 0;
    for (int i = 0; i < text.size(); i++)
    {
        if (text[i] >= '0' && text[i] <= '9')
            nr = nr * 10 + (text[i] - '0');
    }
    return nr;
}

vector<string> imparteInTokeni(const string& intrare)
{
    vector<string> tokeni;
    int i = 0;

    while (i < intrare.size())
    {
        if (intrare[i] == ' ' || intrare[i] == '\t')
        {
            i++;
            continue;
        }

        string celMaiLung = "";
        for (string t : T)
        {
            if (i + t.size() <= intrare.size() &&
                intrare.substr(i, t.size()) == t &&
                t.size() > celMaiLung.size())
            {
                celMaiLung = t;
            }
        }

        if (!celMaiLung.empty())
        {
            tokeni.push_back(celMaiLung);
            i += celMaiLung.size();
        }
        else
        {
            string c(1, intrare[i]);
            tokeni.push_back(c);
            i++;
        }
    }

    if (tokeni.empty() || tokeni.back() != "$")
    {
        tokeni.push_back("$");
    }
    return tokeni;
}

void ruleazaAPD(const string& sirIntrare)
{
    stiva.clear();
    push("$", 0);

    vector<string> tokeni = imparteInTokeni(sirIntrare);
    int cursor = 0;
    int pas = 0;

    cout << "\n";

    while (true)
    {
        int stareCurenta = stiva.back().stare;

        string simbolCurent = "$";
        if (cursor < tokeni.size())
        {
            simbolCurent = tokeni[cursor];
        }

        if (!TA.count(stareCurenta) || !TA[stareCurenta].count(simbolCurent))
        {
            cout << "Respins\n";
            return;
        }

        string actiune = TA[stareCurenta][simbolCurent];

        cout << "Pas " << pas++ << " | Stiva: ";
        for (int i = 0; i < stiva.size(); i++)
        {
            cout << stiva[i].simbol << stiva[i].stare << " ";
        }

        cout << "| Intrare: ";
        for (int i = cursor; i < tokeni.size(); i++)
        {
            cout << tokeni[i] << " ";
        }

        cout << "| Actiune: ";

        if (actiune == "acc")
        {
            cout << "acceptare\nAcceptat\n";
            return;
        }
        else if (actiune[0] == 'd')
        {
            int stareNoua = iaNumar(actiune);
            cout << "deplasare " << stareNoua << "\n";
            push(simbolCurent, stareNoua);
            cursor++;
        }
        else if (actiune[0] == 'r')
        {
            int idProd = iaNumar(actiune);
            Regula r = P[idProd];

            cout << "reducere r" << idProd << " (" << r.stanga << " -> ";
            for (int i = 0; i < r.dreapta.size(); i++)
            {
                cout << r.dreapta[i];
            }
            cout << ")\n";

            pop(r.dreapta.size());

            int stareRamasa = stiva.back().stare;
            if (!TS.count(stareRamasa) || !TS[stareRamasa].count(r.stanga))
            {
                cout << "Respins\n";
                return;
            }

            int stareSalt = TS[stareRamasa][r.stanga];
            push(r.stanga, stareSalt);
        }
        else
        {
            cout << "Respins\n";
            return;
        }
    }
}
*/

int main()
{
    citesteGramatica("file.txt");

    CALCPRIM();
    CALCURM();
    COLECTIE();
    construiesteTabele();

    afiseazaPRIM();
    afiseazaURM();
    afiseazaTabele();
    salveazaTabele();

    /*
    string sirIntrare;
    cout << "\nIntrodu sir de intrare (ex: id+id*id $): ";
    getline(cin, sirIntrare);

    if (sirIntrare.empty())
    {
        sirIntrare = "id+id*id $";
    }

    ruleazaAPD(sirIntrare);
    */

    return 0;
}