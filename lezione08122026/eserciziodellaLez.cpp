#include <queue>
#include <utility>
#include "Grafo.hpp"
#include "GrafoNonOrientato.hpp"

void stampaGrafo(const Grafo& g)
{
    std::cout<< "Numero di nodi: " << g.n() << "\n";
    std::cout<< "Numero di archi: " << g.m() << "\n";
    for (unsigned i=0;i<g.n();++i)
    {
        for (unsigned j=0;j<g.n();++j)
            std::cout << "(" << i << "," << j << ") " << "arco? " << g(i,j) << "\n";
    }   //posso anche fare if(g(i,j)) prima se voglio stampare solo i i nodi collegati fra loro.
}

int getNodoConGradoMassimo(const GrafoNonOrientato& g)
{
    if (g.m()==0) return 0; //se il grafo g non ha archi
    int nodoMax = 0;
    int contatoreMax = 0;
    for (int i=0; i<g.n(); ++i)
    {
        int contatoreAttuale = 0;
        for (int j=0; j<g.n(); ++j)
        {
            if (g(i,j)) contatoreAttuale ++;
        }
        if (contatoreAttuale > contatoreMax)
        {
            nodoMax = i;
            contatoreMax = contatoreAttuale;
        }
    }
    return nodoMax;
}

bool stessoNumeroNodiStessoGrado (const GrafoNonOrientato& g1, const GrafoNonOrientato& g2) 
{
    if (g1.n() != g2.n() || g1.m() || g2.m()) return false;
    unsigned n=g1.n();
    std::vector<unsigned> freq1(n+1,0); //contano quanti nodi con ogni grado ci sono
    std::vector<unsigned> freq2(n+1,0);
    for (unsigned i=0; i<n; ++i)
    {
        unsigned grado1=0;
        unsigned grado2=0;
        for (unsigned j=0;j<n;++j)
        {
            if (g1(i,j)) grado1++;
            if (g2(i,j)) grado2++;
        }
        freq1[grado1]++;
        freq2[grado2]++;
    }
    return freq1==freq2;
}

bool almenoUnNodoAdiacenteATutti(const GrafoNonOrientato& g)
{
    for (unsigned i=0; i<g.n(); ++i)
    {
        unsigned contaQuanti = 0;    //resetto la variabile di count ad ogni nuovo nodo i
        for (unsigned j=0; j<g.n(); ++j)
        {
            if (j==i) continue; //skippa il nodo se è se stesso siccome un ceppo non è contato come nodo adiacente (credo)
            if (!g(i,j)) break;
            contaQuanti++;
        }
        if (contaQuanti == g.n()-1) return true;    //trovato il nodo adiacente a tutti
    }
    return false;   //se alla fine non ha mai fatto return true significa che non c'è alcun nodo adiacente a tutti -> return false
}

bool grafoConnesso(const GrafoNonOrientato& g)  //esercizio "da esame" di gemini Elio con BFS
{
    std::vector<bool> visitati (g.n(),false);
    std::queue<unsigned> q;
    visitati[0] = true; //parto dal nodo 0 (???)
    q.push(0);
    while(!q.empty())
    {
        unsigned u=q.front();
        q.pop();
        for (unsigned j=0; j<g.n();++j)
        {
            if (g(u,j) && !visitati[j])
            {
                visitati[j] = true;
                q.push(j);
            }
        }
    }
    for (bool k : visitati)
        if (!k) return false;
    return true;
}

//sempre con la BFS questo sotto qui, con la DFS esploriamo TUTTI i nodi raggiungibili, non il minimo di nodi
int camminoMinimo(const GrafoNonOrientato& g, unsigned nodoPartenza, unsigned nodoArrivo)
{
    if (nodoPartenza==nodoArrivo) return 0; //ci sei già, 0 passi.
    std::vector<int> distanza(g.n(),-1);    //-1 -> non ancora VISITATO
    std::queue<unsigned> q;
    distanza[nodoPartenza] = 0;
    q.push(nodoPartenza);
    while(!q.empty())
    {
        unsigned u = q.front();
        q.pop();
        for (unsigned j=0; j<g.n();++j)
        {
            if (g(u,j) && distanza[j]==-1)
            {
                distanza[j] = distanza[u] + 1;
                if (j==nodoArrivo) return distanza[j];
                q.push(j);
            }
        }
    }
    return -1;   //se non trova mai il nodo arrivo
}

using CoppiaNodi = std::pair<int, int>;

CoppiaNodi getCoppiaConPiuAdiacenti(const GrafoNonOrientato& g) 
{
    CoppiaNodi risultato(0,0);
    int nodiInComuneMax=-1;
    for (int i=0;i<g.n();++i)
    {
        for (int j=i+1;j<g.n();++j)
        {
            int nodiInComune = 0;
            for (int k=0;k<g.n();++k)
            {
                if (g(i,k) && g(j,k)) nodiInComune++;
            }
            if (nodiInComune>nodiInComuneMax)
            {
                nodiInComuneMax = nodiInComune;
                risultato.first = i;
                risultato.second = j;
            }
        }
    }
    return risultato;
}

bool inUnCiclo(const Grafo& g, int nodo) 
{
    if (g(nodo,nodo)) return true;
    std::vector<bool> visitati(g.n(),false);
    std::queue<int> q;
    q.push(nodo);   //partiamo dal nodo esaminato
    while(!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int j=0;j<g.n();++j)
        {
            if (g(u,j) && !visitati[j])
            {
                if (j==nodo) return true;
                visitati[j]=true;
                q.push(j);
            }
        }
    }
    return false;   //non ha trovato un ciclo dal nodo al nodo
}

bool proprieta1(const Grafo& g, int k)
{
    int numeroCoppieConProp = 0;
    for (unsigned i=0;i<g.n();++i)
    {
        for (unsigned j=i+1; j<g.n(); ++j)
        {
            for (unsigned u=0;u<g.n();++u)
            {
                if (g(i,u) && g(j,u))
                {
                    numeroCoppieConProp++;
                    if (numeroCoppieConProp >=k)
                        return true;
                    break;
                }
            }
        }
    }
    return numeroCoppieConProp >= k;
}