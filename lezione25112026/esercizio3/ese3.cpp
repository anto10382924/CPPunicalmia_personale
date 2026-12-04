#include <iostream>
#include <string>
#include <list>

using std::string;
using std::list;

class Camera
{
    private:
        static int contID;
        int ID;
    public:
        Camera():ID(contID++){}
        virtual ~Camera() = default;
        virtual Camera* clone() const = 0;
        virtual int tipologia() const = 0;
        virtual int calcolaCosto() const = 0;
        int getID() const{return ID;}
};

int Camera::contID = 0;

class Singola:public Camera
{
    public:
        using Camera::Camera;
        int tipologia() const override{return 1;}
        int calcolaCosto() const override{return 30;}
        Camera* clone() const override{return new Singola(*this);}
};

class Doppia:public Camera
{
    public:
        using Camera::Camera;
        int tipologia() const override{return 2;}
        int calcolaCosto() const override{return 50;}
        Camera* clone() const override{return new Doppia(*this);}
};

class Tripla:public Camera
{
    public:
        using Camera::Camera;
        int tipologia() const override{return 3;}
        int calcolaCosto() const override{return 75;}
        Camera* clone() const override{return new Tripla(*this);}
};

const int COSTOAGGIUNTIVO = 10;

//OH se uso il polimorfismo/classi astratte devo implementare SEMPRE LA REGOLA DEI 3, sennò il distruttore qua mi fa crushare il codice!!!

class Prenotazione
{
    private:
        Camera* camer;
        string nome;
        string cognome;
        string codiceCC;
        bool richiestaCol;
    public:
        Prenotazione(const Camera* ca ,const string& n, const string& co, const string& code, bool rC)
        :camer(ca->clone()),nome(n),cognome(co),codiceCC(code),richiestaCol(rC){}
        Prenotazione(const Prenotazione& other):camer(other.camer->clone()),nome(other.nome)
        ,cognome(other.cognome),codiceCC(other.codiceCC),richiestaCol(other.richiestaCol){}
        Prenotazione& operator=(const Prenotazione& other)
        {   
            if (this != &other)
            {
                delete camer;
                camer = other.camer->clone();                   //richiesta per il prof a ricevimento, qui il programma va in crush se other.camer è nullptr???
                nome = other.nome;
                cognome = other.cognome;
                codiceCC = other.codiceCC;
                richiestaCol = other.richiestaCol;
            }
            return *this;
        }
        //~Prenotazione(){delete camer;} non serve finchè le camere le allochiamo nel main tutte.
        Camera* getCamera() const {return camer;}
        string getNome() const {return nome;}
        string getCognome() const {return cognome;}
        string getCodiceCC() const {return codiceCC;}
        bool getColazione() const {return richiestaCol;}
        int calcolaCosto() const
        {
            if (!richiestaCol)
                return camer -> calcolaCosto();
            return camer -> calcolaCosto() + COSTOAGGIUNTIVO;
        }
};

class GestoreHotel
{
    private:
        list <Camera*> camere;  //lista di camere disponibili
        list <Prenotazione> prenotazioni;   //lista di camere già prenotate
    public:
        GestoreHotel()=default;
        void aggiungiCamera(Camera* nuova)
        {
            if (nuova != nullptr)
                camere.push_back(nuova);
        }
        void rimuoviCamera(int IDcamera)
        {
            // if (!camere.empty())
            for (auto it=camere.begin(); it !=camere.end(); ++it)
            {
                if ((*it)->getID()==IDcamera) 
                {
                    camere.erase(it);
                    return ;
                }
            }
        }
        void aggiungiPrenotazione(const string& tipo, const string &nome, const string& cognome, const string& codiceCC, bool richiestaCol)
        {
            int codiceTipo = 0;
            if (tipo == "singola") codiceTipo = 1;
            else if (tipo == "doppia") codiceTipo = 2;
            else if (tipo == "tripla") codiceTipo = 3;
            else return;
            for (auto it=camere.begin();it!=camere.end();++it)
            {
                if ((*it)->tipologia()==codiceTipo)
                {
                    Prenotazione nuova(*it,nome,cognome,codiceCC,richiestaCol);
                    prenotazioni.push_back(nuova);
                    camere.erase(it);
                    return ;
                }
            }
        }
        void rimuoviPrenotazioneCliente(const string& nome, const string& codiceCC)
        {
            for (auto it=prenotazioni.begin();it!=prenotazioni.end();++it)
            {
                if ((*it).getCodiceCC()==codiceCC && (*it).getNome()==nome)
                {
                    camere.push_back((*it).getCamera());
                    prenotazioni.erase(it);
                    return;
                }
            }
        }
        int CalcolaCostoPrenotazione(const string& nome, const string& codiceCC) const
        {
            for (const Prenotazione& p : prenotazioni)
            {
                if (p.getNome()==nome && p.getCodiceCC()==codiceCC)
                    return p.calcolaCosto();
            }
            return 0;   //prenotazione non trovata
        }
        long int calcolaTotaleImportiPrenotazioni() const
        {
            long int totale = 0;
            for (const Prenotazione& p : prenotazioni)
            {
                totale += p.calcolaCosto();
            }
            return totale;
        }
        void visualizzaTUTTO() const
        {
            std::cout<<"|||CAMERE DISPONIBILI: "<<camere.size()<<" ||| \n";
            for (const Camera* c : camere)
            {
                std::cout << "ID Camera: " << c->getID() << std::endl;
                std::cout<<"Tipologia camera: " << c->tipologia() << std::endl;
                std::cout<<"Costo di base camera: " << c->calcolaCosto() << std::endl;
                std::cout<<"Se si vuole aggiungere la colazione sono 10 euro in più! \n";
            }
            std::cout<<"|||NUMERO CAMERE GIÀ PRENOTATE: "<<prenotazioni.size()<<" ||| \n";
            for (const Prenotazione& p : prenotazioni)
            {
                std::cout << "Cliente: " << p.getNome() << " " << p.getCognome() << std::endl;
                std::cout<< "Camera ID: " << p.getCamera()->getID() << std::endl;
                std::cout<< "Colazione: " << p.getColazione() << std::endl;
                std::cout<< "Importo: " << p.calcolaCosto() << " euro" << std::endl;
            }
        }
};

int main()
{
    GestoreHotel hotel;

    // Creazione dinamica delle camere nel main
    Camera* c1 = new Singola();
    Camera* c2 = new Doppia();
    Camera* c3 = new Tripla();

    hotel.aggiungiCamera(c1);
    hotel.aggiungiCamera(c2);
    hotel.aggiungiCamera(c3);

    hotel.aggiungiPrenotazione("singola", "Mario", "Rossi", "1111222233334444", true);
    hotel.aggiungiPrenotazione("tripla", "Laura", "Bianchi", "5555666677778888", false);

    hotel.visualizzaTUTTO();
    std::cout << "\nTotale incassi: " << hotel.calcolaTotaleImportiPrenotazioni() << " euro\n" << std::endl;

    // Disdetta: la singola torna disponibile
    hotel.rimuoviPrenotazioneCliente("Mario", "1111222233334444");
    hotel.visualizzaTUTTO();

    // Il main si occupa della de-allocazione della memoria dinamica
    delete c1;
    delete c2;
    delete c3;
    return 0;
}