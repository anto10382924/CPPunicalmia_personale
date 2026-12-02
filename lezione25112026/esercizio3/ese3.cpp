#include <iostream>
#include <string>

using std::string;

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

class Prenotazione
{
    private:
        Camera* c;
        string nome;
        string cognome;
        int codiceCC;
        bool richiestaCol;
};