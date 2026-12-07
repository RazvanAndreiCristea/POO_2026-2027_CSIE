#include <string>
#include <iostream>

#pragma warning (disable : 4996)

using namespace std;

char* copiazaSir(const char* const original)
{
    if (original == nullptr)
    {
        return nullptr;
    }

    char* copie = new char[strlen(original) + 1];
    strcpy(copie, original);

    return copie;
}

// PARTEA I - Clasa Abstracta in C++

// BiletTransport
//
// Pretul final = pretBaza.

class BiletTransport // Clasa Abstracta
{
    char* destinatie;
    string codBilet;
    double pretBaza;

public:

    BiletTransport();

    BiletTransport(const char* destinatie, const string codBilet, const double pretBaza);

    ~BiletTransport();

    double calculeazaPret() const;

    friend ostream& operator<<(ostream& out, const BiletTransport& bilet);
};

// Pretul final = pretul calculat in clasa de baza
//              + 50 RON daca este clasa I
//              + 100 RON daca are cuseta.

class BiletTren : public BiletTransport
{
    char* tipTren;
    bool esteClasaIntai;
    bool areCuseta;

public:

    BiletTren();

    BiletTren(const char* destinatie, const string codBilet, const double pretBaza,
        const char* tipTren, const bool esteClasaIntai, const bool areCuseta);

    ~BiletTren();

    double calculeazaPret() const;
};

// Pretul final = pretul calculat in clasa de baza
//              + 75 RON pentru fiecare bagaj de cala
//              + 50 RON daca are imbarcare prioritara.

class BiletAvion : public BiletTransport
{
    int numarBagaje;
    char* companieAeriana;
    bool imbarcarePrioritara;

public:

    BiletAvion();

    BiletAvion(const char* destinatie, const string codBilet, const double pretBaza,
        const char* companieAeriana, const int numarBagaje, const bool imbarcarePrioritara);

    ~BiletAvion();

    double calculeazaPret() const;
};

// PARTEA II - Interfata in C++

class IIncarcabil // Interfata
{
public:

    void incarca(const int procent);
    int getNivelBaterie() const;

    ~IIncarcabil();

    friend ostream& operator<<(ostream& out, const IIncarcabil& dispozitivIncarcabil);
};

class TelefonMobil : public IIncarcabil
{
    char* model;
    int nivelBaterie;
    int capacitateBaterie;

public:

    TelefonMobil();

    TelefonMobil(const char* model, const int nivelBaterie, const int capacitateBaterie);

    ~TelefonMobil();

    void incarca(const int procent);

    int getNivelBaterie() const;
};

int main()
{
    return 0;
}