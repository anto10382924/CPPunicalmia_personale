#include "alberoB.hpp"
#include <vector>
#include <iostream>

using std::vector;

bool isHeap(const AlberoB<int>& a)
{
    if (a.nullo() || a.foglia()) return true;
    if (!a.figlio(SIN).nullo() && a.radice() < a.figlio(SIN).radice()) return false;
    if (!a.figlio(DES).nullo() && a.radice() < a.figlio(DES).radice()) return false;
    return isHeap(a.figlio(SIN)) && isHeap(a.figlio(DES));
}

bool ogniPercorsoRadiceFoglia(const AlberoB<int>& a, int max)
{
    if (a.nullo()) return true;
    if (a.foglia()) return a.radice() <= max;
    return ogniPercorsoRadiceFoglia(a.figlio(SIN),max-a.radice())
    && ogniPercorsoRadiceFoglia(a.figlio(DES),max-a.radice());
}

bool pariEDispariAus(const AlberoB<int>& a, int livello)
{
    if (a.nullo()) return true;
    if ((livello%2==0 && a.radice()%2==0) || (livello%2!=0 && a.radice()%2!=0))
    {
    return pariEDispariAus(a.figlio(SIN),livello+1) && pariEDispariAus(a.figlio(DES),livello+1);
    }
    return false;
}


bool pariEDispari(const AlberoB<int>& a)
{
    return pariEDispariAus(a,1);
}

bool vocaliEConsonantiAus(const AlberoB<char>& a, int vocali, int consonanti)
{
    if (a.nullo()) return true;
    char c = a.radice();
    if (c=='a' || c=='e' || c=='i' || c=='o' || c=='u') vocali ++;
    else consonanti ++;
    if (a.foglia()) return (vocali <= (consonanti+1) || consonanti <= (vocali+1));
    return vocaliEConsonantiAus(a.figlio(SIN),vocali,consonanti) && 
    vocaliEConsonantiAus(a.figlio(DES),vocali,consonanti);
}

bool vocaliEConsonanti(const AlberoB<char>& a)
{
    return vocaliEConsonantiAus(a,0,0);
}

void fogliePosEqfoglieNegCount(const AlberoB<int>& a, int& strett_neg, int& pos)
{
    if (a.nullo()) return;
    if (a.foglia())
    {
        if (a.radice() < 0) strett_neg ++;
        else pos ++;
        return;
    }
    fogliePosEqfoglieNegCount(a.figlio(SIN), strett_neg, pos); 
    fogliePosEqfoglieNegCount(a.figlio(DES), strett_neg, pos);
}

bool fogliePosEqfoglieNeg(const AlberoB<int>& a)
{
    int strettamente_negativo = 0, positivo = 0;
    fogliePosEqfoglieNegCount(a,strettamente_negativo,positivo);
    return strettamente_negativo == positivo;
}

int sommaPathAus(const AlberoB<int>& a, int numeroAttuale)
{
    if (a.nullo()) return 0;
    numeroAttuale = numeroAttuale * 10 + a.radice();
    if (a.foglia()) return numeroAttuale;
    return sommaPathAus(a.figlio(SIN),numeroAttuale) + sommaPathAus(a.figlio(DES),numeroAttuale);
}

int sommaPath(const AlberoB<int>& a)
{
    return sommaPathAus(a,0);
}

AlberoB<int> vecToAlberoAus(const vector<int>& vettore, int i)
{
    if (i>=vettore.size()) return AlberoB<int>();
    AlberoB<int> nodo (vettore[i]);
    AlberoB<int> nodosin = vecToAlberoAus(vettore,2*i+1);
    AlberoB<int> nododes = vecToAlberoAus(vettore,2*i+2);
    nodo.insFiglio(SIN,nodosin);
    nodo.insFiglio(DES,nododes);
    return nodo;
}

AlberoB<int> vecToAlbero(vector<int> vettore)
{
    return vecToAlberoAus(vettore,0);
}