#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

class Carta
{
    friend ostream& operator<<(ostream& o, const Carta& c);
    private:
        string nome;
        int attacco;
        int difesa;
        int costoMana;
    public:
        Carta(const string& n, int a, int d, int cm):nome(n),attacco(a),difesa(d),costoMana(cm){}
        const string& getNome() const {return nome;}
        int getAttacco() const {return attacco;}
        int getDifesa() const {return difesa;}
        int getCostoM() const {return costoMana;}
        bool operator<(const Carta& other) const
        {
            if (attacco != other.attacco) return attacco < other.attacco;
            return difesa < other.difesa;
        }
        bool operator==(const Carta& other) const
        {
            return (nome == other.nome && costoMana == other.costoMana);
        }
        bool operator!=(const Carta& other) const
        {
            return (nome !=other.nome || costoMana != other.costoMana);
        }
};

ostream& operator<<(ostream& o, const Carta& c)
{
    o << "[" << c.nome << " | ATK: " << c.attacco << " , DEF: " << c.difesa << " , Mana: " << c.costoMana
    << "]  \n";
    return o;
}

bool confrontaPerDifesa(const Carta& c1, const Carta& c2)
{
    if (c1.getDifesa() != c2.getDifesa()) return c1.getDifesa() < c2.getDifesa();
    return c1.getCostoM() < c2.getCostoM();
}

int main()
{
    Carta c1 {"sesso",10,30,2};
    Carta c2 {"sesso",6,20,6};
    Carta c3 {"giamma",79,50,10};
    Carta c4 {"AIslop",3,5,0};
    Carta c5 {"ahjahah",40,87,101};
    vector <Carta> mazzo {c1,c5,c3};
    for (const auto& c : mazzo)
    {
        cout << c << "\n";
    }
    sort(mazzo.begin(),mazzo.end());
    for (const auto& c : mazzo)
    {
        cout << c << "\n";
    }
    sort(mazzo.begin(),mazzo.end(),confrontaPerDifesa);
    for (const auto& c : mazzo)
    {
        cout << c << "\n";
    }
    auto it = find(mazzo.begin(),mazzo.end(),c3);
    if (it != mazzo.end()) cout << *it << endl;
    else cout << "Carta non trovata nel mazzo \n";
    it = find(mazzo.begin(),mazzo.end(),c4);
    if (it != mazzo.end()) cout << *it << endl;
    else cout << "Carta non trovata nel mazzo \n";
    it = find(mazzo.begin(),mazzo.end(),c2);
    if (it != mazzo.end()) cout << *it << endl;
    else cout << "Carta non trovata nel mazzo \n";
    auto massima = max({c1,c2,c3,c4,c5});
    cout << massima << endl;
    massima = max({c1,c2,c3,c4,c5},confrontaPerDifesa);
    cout << massima << endl;
    return 0;
}