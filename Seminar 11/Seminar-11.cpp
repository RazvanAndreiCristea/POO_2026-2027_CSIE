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

protected:

    virtual void afisare(ostream& out) const
    {
        out << "Destinatie: ";

        if (this->destinatie == nullptr)
        {
            out << "N/A\n";
        }
        else
        {
            out << this->destinatie << endl;
        }

        out << "Cod bilet: " << this->codBilet << endl;
        out << "Pret de baza: " << this->pretBaza << endl;
    }

public:

    BiletTransport()
    {
        this->destinatie = nullptr;
        this->codBilet = "N/A";
        this->pretBaza = 0.0;
    }

    BiletTransport(const char* destinatie, const string codBilet, const double pretBaza)
    {
        this->destinatie = copiazaSir(destinatie);
        this->codBilet = codBilet;
        this->pretBaza = pretBaza;
    }

    virtual ~BiletTransport()
    {
        delete[] this->destinatie;
        this->destinatie = nullptr;
    }

    virtual double calculeazaPret() const = 0
    {
        return pretBaza;
    }

    friend ostream& operator<<(ostream& out, const BiletTransport& bilet)
    {
        bilet.afisare(out);
        return out;
    }
};

// Pretul final = pretul calculat in clasa de baza
//              + 50 RON daca este clasa I
//              + 100 RON daca are cuseta.

class BiletTren : public BiletTransport
{
    char* tipTren;
    bool areCuseta;
    bool esteClasaIntai;

protected:

    void afisare(ostream& out) const override
    {
        BiletTransport::afisare(out);

        out << "Are cuseta: " << this->areCuseta << endl;
        out << "Este clasa intai: " << this->esteClasaIntai << endl;
        out << "Tip tren: ";

        if (this->tipTren == nullptr)
        {
            out << "N/A\n";
        }
        else
        {
            out << this->tipTren << endl;
        }
    }

public:

    BiletTren() : BiletTransport()
    {
        this->tipTren = nullptr;
        this->esteClasaIntai = false;
        this->areCuseta = false;
    }

    BiletTren(const char* destinatie, const string codBilet, const double pretBaza,
        const char* tipTren, const bool esteClasaIntai, const bool areCuseta)
        : BiletTransport(destinatie, codBilet, pretBaza)
    {
        this->tipTren = copiazaSir(tipTren);
        this->areCuseta = areCuseta;
        this->esteClasaIntai = esteClasaIntai;
    }

    ~BiletTren()
    {
        delete[] this->tipTren;
        this->tipTren = nullptr;
    }

    double calculeazaPret() const override
    {
        double pretFinal = BiletTransport::calculeazaPret();

        if (this->esteClasaIntai == true)
        {
            pretFinal += 50.0;
        }

        if (this->areCuseta == true)
        {
            pretFinal += 100.0;
        }

        return pretFinal;
    }
};

// Pretul final = pretul calculat in clasa de baza
//              + 75 RON pentru fiecare bagaj de cala
//              + 50 RON daca are imbarcare prioritara.

class BiletAvion : public BiletTransport
{
    int numarBagaje;
    char* companieAeriana;
    bool imbarcarePrioritara;

protected:

    void afisare(ostream& out) const override
    {
        BiletTransport::afisare(out);

        out << "Numar bagaje: " << this->numarBagaje << endl;
        out << "Este imbarcare prioritara: " << this->imbarcarePrioritara << endl;
        out << "Companie aeriana: ";

        if (this->companieAeriana == nullptr)
        {
            out << "N/A\n";
        }
        else
        {
            out << this->companieAeriana << endl;
        }
    }

public:

    BiletAvion() : BiletTransport()
    {
        this->numarBagaje = 0;
        this->companieAeriana = nullptr;
        this->imbarcarePrioritara = false;
    }

    BiletAvion(const char* destinatie, const string codBilet, const double pretBaza,
        const char* companieAeriana, const int numarBagaje, const bool imbarcarePrioritara)
        : BiletTransport(destinatie, codBilet, pretBaza)
    {
        this->numarBagaje = numarBagaje;
        this->companieAeriana = copiazaSir(companieAeriana);
        this->imbarcarePrioritara = imbarcarePrioritara;
    }

    ~BiletAvion()
    {
        delete[] this->companieAeriana;
        this->companieAeriana = nullptr;
    }

    double calculeazaPret() const override
    {
        double pretFinal = BiletTransport::calculeazaPret();

        if (imbarcarePrioritara == true)
        {
            pretFinal += 50.0;
        }

        pretFinal = pretFinal + this->numarBagaje * 75.0;

        return pretFinal;
    }
};

// PARTEA II - Interfata in C++

class IIncarcabil // Interfata - este o clasa abstracta care are absolut toate metodele virtual pure
{
protected:

    virtual void afisare(ostream& out) const = 0;

public:

    virtual void incarca(const int procent) = 0;
    virtual int getNivelBaterie() const = 0;

    virtual ~IIncarcabil() = 0
    {

    }

    friend ostream& operator<<(ostream& out, const IIncarcabil& dispozitivIncarcabil)
    {
        dispozitivIncarcabil.afisare(out);
        return out;
    }
};

class TelefonMobil : public IIncarcabil
{
    char* model;
    int nivelBaterie;
    int capacitateBaterie;

protected:

    void afisare(ostream& out) const override
    {
        out << "Nivel baterie: " << this->nivelBaterie << "%\n";
        out << "Capacitate baterie: " << this->capacitateBaterie << " mAh\n";
        out << "Model telefon: ";

        if (this->model == nullptr)
        {
            out << "N/A\n";
        }
        else
        {
            out << this->model << endl;
        }
    }

public:

    TelefonMobil()
    {
        this->model = nullptr;
        this->nivelBaterie = 0;
        this->capacitateBaterie = 0;
    }

    TelefonMobil(const char* model, const int nivelBaterie, const int capacitateBaterie)
    {
        this->model = copiazaSir(model);
        this->nivelBaterie = nivelBaterie;
        this->capacitateBaterie = capacitateBaterie;
    }

    ~TelefonMobil()
    {
        delete[] this->model;
        this->model = nullptr;
    }

    void incarca(const int procent) override
    {
        if (procent < 0)
        {
            return;
        }

        this->nivelBaterie += procent;

        if (this->nivelBaterie > 100)
        {
            this->nivelBaterie = 100;
        }
    }

    int getNivelBaterie() const override
    {
        return this->nivelBaterie;
    }
};

int main()
{
    //BiletTransport* b1 = new BiletTransport("Paris", "1234545", 450.0); // nu se poate instantia pe HEAP pentru ca e o clasa abstracta

    BiletTransport* bt1 = new BiletTren("Viena", "7236590", 700.0, "IRN", false, true);
    BiletTransport* ba1 = new BiletAvion("Maldive", "985629304", 2200.0, "Turkish Airlines", 2, true);

    //cout << "Pretul pentru bilet transport este: " << b1->calculeazaPret() << " ron\n";

    cout << "Pretul pentru bilet tren este: " << bt1->calculeazaPret() << " ron\n"; // apare fenomenul de late binding
    cout << "Pretul pentru bilet avion este: " << ba1->calculeazaPret() << " ron\n\n"; // apare fenomenul de late binding

    cout << *bt1 << '\n';
    cout << *ba1 << '\n';

    //delete b1;
    delete bt1;
    delete ba1;

    IIncarcabil* t = new TelefonMobil("Samsung", 35, 10000);

    t->incarca(35); // late binding
    cout << *t << '\n';

    delete t;

    // sa se construiasca un vector neomogen de obiecte de tip BiletTransport cu minimum 4 elemente

    int nrBilete = 4;
    BiletTransport** bilete = new BiletTransport * [nrBilete];

    bilete[0] = new BiletTren();
    bilete[1] = new BiletAvion("Cluj", "34589763", 1000, "Tarom", 1, false);
    bilete[2] = new BiletAvion();
    bilete[3] = new BiletTren("Constanta", "5967498", 300.0, "IC", true, false);

    for (int i = 0; i < nrBilete; i++)
    {
        cout << *bilete[i]; // late binding
        cout << "Pretul total al biletului este: " << bilete[i]->calculeazaPret() << " ron\n\n"; // late binding
    }

    for (int i = 0; i < nrBilete; i++)
    {
        delete bilete[i];
    }

    delete[] bilete;
    return 0;
}