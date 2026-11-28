#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>

using namespace std;

struct Regula
{
    int id;
    string stanga;
    vector<string> dreapta;
};

vector<Regula> P;
map<int, map<string, string>> TA;
map<int, map<string, int>> TS;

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

bool citesteGramatica(const string& cale)
{
    ifstream fisier(cale);
    if (!fisier.is_open())
    {
        return false;
    }

    P.clear();
    P.push_back({ 0, "",{} });

    string linie;
    int idRegula = 1;

    while (getline(fisier, linie))
    {
        istringstream is(linie);
        string stg, sageata;
        if (is >> stg >> sageata && sageata == "->")
        {
            Regula r;
            r.id = idRegula++;
            r.stanga = stg;
            string atom;
            while (is >> atom)
            {
                r.dreapta.push_back(atom);
            }
            P.push_back(r);
        }
    }
    return true;
}

bool citesteTA(const string& cale)
{
    ifstream fisier(cale);
    if (!fisier.is_open())
    {
        return false;
    }

    TA.clear();
    int stare;
    string simbol, actiune;
    while (fisier >> stare >> simbol >> actiune)
    {
        TA[stare][simbol] = actiune;
    }
    return true;
}

bool citesteTS(const string& cale)
{
    ifstream fisier(cale);
    if (!fisier.is_open())
    {
        return false;
    }

    TS.clear();
    int stare, salt;
    string neterminal;
    while (fisier >> stare >> neterminal >> salt)
    {
        TS[stare][neterminal] = salt;
    }
    return true;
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
        if (i + 1 < intrare.size() && intrare[i] == 'i' && intrare[i + 1] == 'd')
        {
            tokeni.push_back("id");
            i += 2;
            continue;
        }
        string c(1, intrare[i]);
        tokeni.push_back(c);
        i++;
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
            const Regula& r = P[idProd];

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

int main()
{
    citesteGramatica("file.txt");
    citesteTA("TA.txt");
    citesteTS("TS.txt");

    string sirIntrare;
    cout << "Introdu sir de intrare (ex: id+id*id $): ";
    getline(cin, sirIntrare);

    if (sirIntrare.empty())
    {
        sirIntrare = "id+id*id $";
    }

    ruleazaAPD(sirIntrare);
    return 0;
}