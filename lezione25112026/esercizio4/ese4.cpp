#include <iostream>
#include <string>
#include <list>

using std::string;
using std::list;

class Documento
{
    private:
        string proprietario;
        string descrizione;
        int dimensioneFile;
    public:
        Documento(const string& pro, const string& desc, int dim):proprietario(pro),descrizione(desc),
        dimensioneFile(dim){}
        virtual ~Documento() = default;
        const string& getProprietario() const{return proprietario;}
        const string& getDescrizione() const{return descrizione;}
        int getDimensioneFile() const{return dimensioneFile;}
};

class GestoreDocumenti
{
    private:
        list<Documento*> documenti;
    public:
        GestoreDocumenti() = default;
        void aggiungiDocumento(Documento* docu)
        {   
            if (docu==nullptr) return;
            documenti.push_front(docu);
        }
        void rimuoviDocumento(Documento* docu)
        {
            for (auto it = documenti.begin(); it != documenti.end(); ++it)
            {
                if ((*it) == docu) 
                {
                    documenti.erase(it);
                    return;
                }
            }
        }
        void stampaDocumenti() const
        {
            if (documenti.empty()) return;
            std::cout<<"Ecco a voi proprietari e descrizioni dei documenti: \n";
            for (auto n : documenti)
                std::cout << "Proprietario: " << n->getProprietario()
                << "\n Descrizione: " <<  n->getDescrizione() << std::endl;
        }
        void ordinaDocumenti(int valore)
        {
            if (valore<1 || valore>3) return;
            if (valore == 1)
            {
                documenti.sort([](const Documento* a, const Documento* b) {
                    return a->getProprietario() < b->getProprietario();
                });
            }
            if (valore == 2)
            {
                documenti.sort([](const Documento* a, const Documento* b) {
                    return a->getDescrizione() < b->getDescrizione();
            });
            }
            if (valore == 3)
            {
                documenti.sort([](const Documento* a, const Documento* b){
                    return a->getDimensioneFile() < b-> getDimensioneFile();
                });
            }
        }
};

class DocumentoPDF:public Documento
{
    private:
        bool firma;
    public:
        DocumentoPDF(const string& pro, const string& desc, int dim, bool f)
        :Documento(pro,desc,dim),firma(f){}
        bool getFirma() const {return firma;}
};

class DocumentoMP3:public Documento
{
    private:
        float durata;
    public:
        DocumentoMP3(const string& pro, const string& desc, int dim, float d)
        :Documento(pro,desc,dim),durata(d){}
        float getDurata() const {return durata;}
};

int main()
{
    DocumentoPDF* doc1 = new DocumentoPDF("Sergio","alalal",4,true);
    DocumentoPDF* doc2 = new DocumentoPDF("Antonio","bl;blblb",9,false);
    DocumentoPDF* doc3 = new DocumentoPDF("Mazzacurrubbe","ckckck",6,true);
    DocumentoMP3* doc4 = new DocumentoMP3("Alessandrox","czjzik",6,3.8f);
    DocumentoMP3* doc5 = new DocumentoMP3("Giacoma","xnfhjjhn",8,8.5f);
    DocumentoMP3* doc6 = new DocumentoMP3("Simona","jnhzijk",1,7.89f);
    GestoreDocumenti g; //creo un oggetto gestoredocumenti con una list vuota (costruttore default c++)
    g.aggiungiDocumento(doc1);  //siccome doc1 è un puntatore a "figlio" di documento va bene? sì!
    g.aggiungiDocumento(doc2);
    g.aggiungiDocumento(doc3);
    g.aggiungiDocumento(doc4);
    g.aggiungiDocumento(doc5);
    g.aggiungiDocumento(doc6);
    g.stampaDocumenti();
    g.ordinaDocumenti(1);
    g.stampaDocumenti();
    g.rimuoviDocumento(doc2);
    g.stampaDocumenti();
    delete doc1;
    delete doc2;
    delete doc3;
    delete doc4;
    delete doc5;
    delete doc6;
    return 0;
}