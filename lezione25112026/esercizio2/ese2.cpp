#include <list>

using std::list;

enum codice{VERDE,GIALLO,ROSSO};    //0,1,2

class Paziente
{
    private:
        static int contID;  //serve perchè ID deve essere univoco e così facendo si creano oggetti TUTTI con ID univoci
        int ID;
        codice cod; //codice diventa un datatype completo
        int eta;
    public:
        Paziente() = delete;
        Paziente(codice c, int e):cod(c),eta(e),ID(contID++){}
        int getEta() const{return eta;}
        codice getCod() const{return cod;}
        int getID() const{return ID;}
};

class CodaProntoSoccorso
{
    private:
        list <Paziente*> pazienti;
    public:
        bool arrivo(Paziente* p)
        {
            if (p == nullptr) return false;
            for (auto it=pazienti.begin();it!=pazienti.end();++it)
                {
                    if ((*it)->getID()==p->getID()) return false;
                }
            auto it = pazienti.begin();
            while (it != pazienti.end()) 
            {
                if((*it)->getCod() > p->getCod()) ++it;
                else if((*it)->getCod() == p->getCod() && (*it)->getEta() > p->getEta()) ++it;
                else break;
            }
            pazienti.insert(it,p);  //inseriesce ad "it-1"
            return true;
        }
        Paziente* visitaProssimo()
        {
            if (pazienti.empty()) return nullptr;
            Paziente* prox = pazienti.front();
            pazienti.pop_front();
            return prox;
        }
        Paziente* checkProssimo() const
        {
            if (pazienti.empty()) return nullptr;
            return pazienti.front();
        }
        /*bool operator>(const CodaProntoSoccorso& other) const va bene ma è ottimizzata come lo schifo
        {
            auto it1=pazienti.begin();
            auto it2=other.pazienti.begin();
            int rossi1=0, gialli1=0, verdi1=0;
            int rossi2=0, gialli2=0, verdi2=0;
            while(it1!=pazienti.end())
            {
                if ((*it1)->getCod() == ROSSO)
                    rossi1++;
                else if ((*it1)->getCod() == GIALLO)
                    gialli1++;
                else verdi1++;
                ++it1;
            }
            while(it2!=pazienti.end())
            {
                if ((*it2)->getCod() == ROSSO)
                    rossi2++;
                else if ((*it2)->getCod() == GIALLO)
                    gialli2++;
                else verdi2++;
                ++it2;
            }
            if (rossi1 != rossi2) return rossi1>rossi2;
            if (gialli1 != gialli2) return gialli1>gialli2;
            return verdi1>verdi2; 
        }*/
        bool operator>(const CodaProntoSoccorso& other) const
        {
            auto it1 = pazienti.begin();
            auto it2 = other.pazienti.begin();
        
            while (it1 != pazienti.end() && it2 != other.pazienti.end())
            {
                if ((*it1)->getCod() != (*it2)->getCod())
                {
                    return (*it1)->getCod() > (*it2)->getCod();
                }
                ++it1;
                ++it2;
            }
            // Se arrivo qui, una delle due liste è finita e fino a questo punto avevano gli stessi codici:
            // vince 'this' solo se ha ancora pazienti rimasti.
            return it1 != pazienti.end();
        }
};

int Paziente::contID = 0;