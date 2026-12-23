#ifndef GRAFONONORIENTATO_H
#define GRAFONONORIENTATO_H
#include <cassert>
#include <vector>
#include <iostream>
using boolVec = std::vector<bool>;
using std::iostream;
// grafo NON orientato
// (i,j) == (j,i)
class GrafoNonOrientato {
    protected:
        unsigned vn = 0, vm = 0;    // numero di nodi, numero di archi
        std::vector<boolVec> archi; // matrice di adiacenza
        // vector<vector<bool>> (i,j) == true => esiste un arco da i verso j
        void init(unsigned n)   // inizializza la matrice di adiacenza
        {
            this->vn = n;
            this->vm = 0;
            this->archi = std::vector<boolVec>(n);
            for (unsigned i = 0; i < n; i++)
                this->archi[i] = boolVec(n, false);
        }
    public:
        GrafoNonOrientato(unsigned n)
        {
            assert(n >= 1);
            this->init(n);
        }
        unsigned n() const { return vn; }
        unsigned m() const { return vm; }
        // inserisce o elimina l'arco (i,j) (a seconda del valore di b)
        void operator()(unsigned i, unsigned j, bool b)
        {
            assert(i < n() && j < n());
            bool esisteArco = this->archi[i][j];
            if ((!esisteArco && b) || (esisteArco && !b))   //serve a non ++/-- vm se non esiste e lo stiamo rimuovendo (o viceversa)
            {
                this->archi[i][j] = b; // arco i->j
                this->archi[j][i] = b; // arco j->i (siccome il grafo non è orientato)
                if (b)
                    vm++;
                else
                    vm--;
            }
        }
        void svuota()   // elimina tutti gli archi
        {
            for (unsigned i = 0; i < this->n(); i++)
                for (unsigned j = 0; j < this->n(); j++) 
                {
                    archi[i][j] = false;
                    //archi[j][i] = false;
                }
            vm = 0;
        }
        GrafoNonOrientato(const GrafoNonOrientato&) = default;
        GrafoNonOrientato& operator=(const GrafoNonOrientato& g)
        {
            if (this == &g)
                return *this;
            this->init(g.n());
            for (unsigned i = 0; i < this->n(); i++)
                for (unsigned j = 0; j < this->n(); j++)
                    if (g(i,j))
                        this->archi[i][j] = true;
                    else
                        this->archi[i][j] = false;
            this->vm = g.m(); // copia anche m
            return *this;
        }
        // true se l'arco (i,j) esiste, altrimenti false
        bool operator()(unsigned i, unsigned j) const
        {
            assert(i < n() && j < n());
            return this->archi[i][j];
        }
        void stampa()
        {
            for (unsigned i = 0; i < n(); ++i)
            {
                for (unsigned j = 0; j < n(); ++j)
                    std::cout << "(" << i << " " << j << ") = " << archi[i][j] << " ";
                std::cout << "\n";
            }
        }

};

#endif