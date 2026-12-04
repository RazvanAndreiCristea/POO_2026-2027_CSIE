#include <string>
#include <iostream>

#pragma warning (disable : 4996)

using namespace std;

// 1. Sa se implemeteze toate metodele si functiile necesare astfel incat clasele EchipamentSportiv si Buzunar sa functioneze corect.
// 2. Sa se stabileasca o legaturile de tip "is-a" si "has-a/has-many" intre clase.
// 3. Sa se adapteze clasa Geaca astfel incat sa se adapteze la cele 2 clase noi introduse.
// 4. Sa se implementeze cativa getteri si setteri pentru a demonstra utilitatea specificatorilor de acces.
// 5. Sa se testeze conceptul de mostenire multipla in functia main.

char* copiazaSir(const char* original)
{
    if (original == nullptr)
    {
        return nullptr;
    }

    char* copie = new char[1 + strlen(original)]; // se aduna 1 pentru ca sirul sa-si puna caracterul '\0' la final
    strcpy(copie, original);

    return copie;
}

class Haina
{
    int marime;
    double pret;
    char* culoare;

public:

    Haina()
    {
        marime = 0;
        pret = 0.0;
        culoare = nullptr;
    }

    Haina(const int marime, const double pret, const char* culoare)
    {
        this->pret = pret;
        this->marime = marime;
        this->culoare = copiazaSir(culoare);
    }

    Haina(const Haina& original)
    {
        this->pret = original.pret;
        this->marime = original.marime;
        this->culoare = copiazaSir(original.culoare);
    }

    Haina& operator=(const Haina& original)
    {
        if (this == &original)
        {
            return *this;
        }

        this->pret = original.pret;
        this->marime = original.marime;

        char* copie = copiazaSir(original.culoare);

        delete[] this->culoare;
        this->culoare = copie;

        return *this;
    }

    ~Haina()
    {
        delete[] this->culoare;
        this->culoare = nullptr;
    }

    int getMarime() const
    {
        return this->marime;
    }

    double getPret() const
    {
        return this->pret;
    }

    const char* getCuloare() const
    {
        return this->culoare;
    }

    friend ostream& operator<<(ostream& out, const Haina& h)
    {
        out << "Marime: " << h.marime << endl;
        out << "Pret: " << h.pret << " ron\n";
        out << "Culoare: " << (h.culoare == nullptr ? "N/A" : h.culoare) << endl;

        return out;
    }
};

class EchipamentSportiv
{
    char* tipSport;
    bool esteImpermeabil;
    float gradIzolareTermica;

public:

    EchipamentSportiv()
    {
        tipSport = nullptr;
        esteImpermeabil = false;
        gradIzolareTermica = -1.0f;
    }

    EchipamentSportiv(const char* tipSport, const bool esteImpermeabil, const float gradIzolareTermica)
    {
        this->tipSport = copiazaSir(tipSport);
        this->esteImpermeabil = esteImpermeabil;
        this->gradIzolareTermica = gradIzolareTermica;
    }

    EchipamentSportiv(const EchipamentSportiv& original)
    {
        this->tipSport = copiazaSir(original.tipSport);
        this->esteImpermeabil = original.esteImpermeabil;
        this->gradIzolareTermica = original.gradIzolareTermica;
    }

    EchipamentSportiv& operator=(const EchipamentSportiv& original)
    {
        if (this == &original)
        {
            return *this;
        }

        char* copie = copiazaSir(original.tipSport);
        delete[] this->tipSport;

        this->tipSport = copie;
        this->esteImpermeabil = original.esteImpermeabil;
        this->gradIzolareTermica = original.gradIzolareTermica;

        return *this;
    }

    ~EchipamentSportiv()
    {
        delete[] tipSport;
        tipSport = nullptr;
    }

    const char* getTipSport() const
    {
        return this->tipSport;
    }

    bool getEsteImpermeabil() const
    {
        return this->esteImpermeabil;
    }

    float getGradIzolareTermica() const
    {
        return this->gradIzolareTermica;
    }

    friend ostream& operator<<(ostream& out, const EchipamentSportiv& e)
    {
        out << "Este impermeabil: " << e.esteImpermeabil << '\n';
        out << "Grad izolare: " << e.gradIzolareTermica << '\n';
        out << "Tip sport: ";

        if (e.tipSport == nullptr)
        {
            out << "N/A\n";
        }
        else
        {
            out << e.tipSport << '\n';
        }

        return out;
    }
};

class Buzunar
{
    float adancime;
    bool esteInterior;
    string tipInchidere;

public:

    Buzunar()
    {
        this->adancime = 0.0f;
        this->esteInterior = false;
        this->tipInchidere = "N/A";
    }

    Buzunar(const float adancime, const bool esteInterior, const string tipInchidere)
    {
        this->adancime = adancime;
        this->esteInterior = esteInterior;
        this->tipInchidere = tipInchidere;
    }

    float getAdancime() const
    {
        return this->adancime;
    }

    bool getEsteInterior() const
    {
        return this->esteInterior;
    }

    const string getTipInchidere() const
    {
        return this->tipInchidere;
    }
};

ostream& operator<<(ostream& out, const Buzunar& b)
{
    out << "Adancime: " << b.getAdancime() << '\n';
    out << "Este interior: " << b.getEsteInterior() << '\n';
    out << "Tip inchidere: " << b.getTipInchidere() << '\n';
    return out;
}

class Geaca : public Haina, public EchipamentSportiv
{
    char* material;
    float lungimeManeci;

    int numarBuzunare;
    Buzunar* buzunare; // relatia de HAS-A / HAS MANY

    static Buzunar* copiazaBuzunare(const Buzunar* const original, const int& dim)
    {
        if (dim <= 0 || original == nullptr)
        {
            return nullptr;
        }

        Buzunar* copie = new Buzunar[dim];

        for (int i = 0; i < dim; i++)
        {
            copie[i] = original[i];
        }

        return copie;
    }

public:

    Geaca() : Haina(), EchipamentSportiv()
    {
        numarBuzunare = 0;
        lungimeManeci = 0.0f;

        material = nullptr;
        buzunare = nullptr;
    }

    Geaca(const int marime, const double pret, const char* culoare,
        const char* tipSport, const bool esteImpermeabil, const float gradIzolareTermica,
        const char* material, const int numarBuzunare, const float lungimeManeci, const Buzunar* buzunare)
        : Haina(marime, pret, culoare), EchipamentSportiv(tipSport, esteImpermeabil, gradIzolareTermica)
    {
        this->numarBuzunare = numarBuzunare;
        this->lungimeManeci = lungimeManeci;
        this->material = copiazaSir(material);
        this->buzunare = copiazaBuzunare(buzunare, numarBuzunare);
    }

    Geaca(const Geaca& original) : Haina(original), EchipamentSportiv(original)
    {
        this->numarBuzunare = original.numarBuzunare;
        this->lungimeManeci = original.lungimeManeci;
        this->material = copiazaSir(original.material);
        this->buzunare = copiazaBuzunare(original.buzunare, original.numarBuzunare);
    }

    Geaca& operator=(const Geaca& original)
    {
        if (this == &original)
        {
            return *this;
        }

        this->Haina::operator=(original);
        this->EchipamentSportiv::operator=(original);

        this->numarBuzunare = original.numarBuzunare;
        this->lungimeManeci = original.lungimeManeci;

        char* copie = copiazaSir(original.material);

        delete[] this->material;
        this->material = copie;

        Buzunar* copieB = copiazaBuzunare(original.buzunare, original.numarBuzunare);

        delete[] this->buzunare;
        this->buzunare = copieB;

        return *this;
    }

    ~Geaca()
    {
        delete[] this->material;
        this->material = nullptr;

        delete[] this->buzunare;
        this->buzunare = nullptr;
    }

    friend ostream& operator<<(ostream& out, const Geaca& g)
    {
        operator<<(out, (const Haina&)g);
        operator<<(out, (const EchipamentSportiv&)g);

        out << "Lungime maneci: " << g.lungimeManeci << " cm\n";
        out << "Numar buzunare: " << g.numarBuzunare << endl;
        out << "Material: " << (g.material == nullptr ? "N/A" : g.material) << endl;
        out << "Buzunare:\n\n";

        if (g.buzunare == nullptr || g.numarBuzunare <= 0)
        {
            out << "N/A\n";
        }
        else
        {
            for (int i = 0; i < g.numarBuzunare; i++)
            {
                out << g.buzunare[i] << endl;
            }
        }

        return out;
    }
};

int main()
{
    // 1. Testarea relatiei de tip HAS-MANY

    Buzunar buzunare[] =
    {
        Buzunar(2.5f, true, "Nasture"),
        Buzunar(4.5f, false, "Fermoar")
    };

    // Un obiect de tip Geaca contine mai multe obiecte de tip Buzunar.
    // Vectorul de buzunare este copiat profund in constructor.

    // La construirea obiectului g1 sunt apelati constructorii
    // claselor de baza in ordinea declararii mostenirii,
    // indiferent de ordinea specificata in lista de initializare:
    // Haina -> EchipamentSportiv -> Geaca.

    Geaca g1(5, 99.99, "Albastru", "Fotbal", true, 4.5f,
        "Poliester", 2, 60.0f, buzunare);

    cout << "=== Obiectul initial ===\n\n";
    cout << g1 << endl;

    // 2. Accesarea metodelor publice mostenite

    // Desi atributele claselor de baza sunt private si nu pot fi
    // accesate direct din clasa derivata, metodele publice ale
    // acestora pot fi apelate printr-un obiect de tip Geaca,
    // datorita mostenirii publice.

    // Apelarea getterilor mosteniti de la clasa Haina.

    cout << "=== Getteri mosteniti de la Haina ===\n\n";

    cout << "Marime: " << g1.getMarime() << '\n';
    cout << "Pret: " << g1.getPret() << " ron\n";
    cout << "Culoare: " << g1.getCuloare() << "\n\n";

    // Apelarea getterilor mosteniti de la clasa EchipamentSportiv.

    cout << "=== Getteri mosteniti de la EchipamentSportiv ===\n\n";

    cout << "Tip sport: " << g1.getTipSport() << '\n';
    cout << "Este impermeabil: " << g1.getEsteImpermeabil() << '\n';
    cout << "Grad izolare termica: " << g1.getGradIzolareTermica() << "\n\n";

    // Putem specifica explicit clasa de baza din care dorim
    // sa apelam o metoda, folosind operatorul de rezolutie
    // a domeniului (::).
    //
    // Aceasta sintaxa este utila in contextul mostenirii multiple,
    // atunci cand clasele de baza contin metode cu acelasi nume,
    // iar apelarea directa a acestora ar fi ambigua.

    cout << "=== Apelarea explicita a metodelor mostenite ===\n\n";

    cout << g1.Haina::getPret() << '\n';
    cout << g1.EchipamentSportiv::getTipSport() << "\n\n";

    // 3. Verificarea copierii profunde a vectorului de obiecte

    // Modificarea unui element din vectorul initial nu trebuie
    // sa afecteze vectorul de buzunare detinut de obiectul g1.

    buzunare[0] = Buzunar(8.0f, false, "Scai");

    cout << "=== Buzunarul modificat ===\n\n";
    cout << buzunare[0] << endl;

    cout << "=== Geaca ramane neschimbata ===\n\n";
    cout << g1 << endl;

    // 4. Constructorul de copiere in contextul mostenirii multiple

    // Constructorul de copiere al clasei Geaca apeleaza
    // constructorii de copiere ai ambelor clase de baza.
    // Ulterior sunt copiate atributele specifice clasei Geaca.
    //
    // Fiecare obiect va detine propriile zone de memorie
    // pentru sirurile de caractere si vectorul de buzunare.

    Geaca g2(g1);

    cout << "=== Constructorul de copiere ===\n\n";
    cout << g2 << endl;

    // 5. Operatorul de asignare in contextul mostenirii multiple

    // Operatorul de asignare al clasei Geaca apeleaza explicit
    // operatorii de asignare ai ambelor clase de baza.
    // Ulterior sunt actualizate atributele specifice clasei Geaca.

    Geaca g3;
    g3 = g1;

    // Verificarea autoasignarii.

    g3 = g3;

    cout << "=== Operatorul de asignare ===\n\n";
    cout << g3 << endl;

    // 6. Upcasting prin referinta

    // Deoarece Geaca mosteneste public ambele clase de baza,
    // acelasi obiect poate fi tratat atat ca un obiect Haina,
    // cat si ca un obiect EchipamentSportiv.
    //
    // Nu sunt create obiecte noi, nu sunt copiate atributele
    // si nu apare fenomenul de object slicing.

    Haina& h = g1;
    EchipamentSportiv& e = g1;

    // Operatorul de afisare este ales in functie de tipul static
    // al expresiei, nu de tipul efectiv al obiectului.

    cout << "=== Upcasting prin referinta ===\n\n";

    cout << h << endl;
    cout << e << endl;

    // Prin fiecare referinta putem accesa metodele publice
    // ale clasei de baza corespunzatoare.

    cout << "Pret: " << h.getPret() << '\n';
    cout << "Tip sport: " << e.getTipSport() << "\n\n";

    // Urmatoarele apeluri nu sunt permise, deoarece metodele
    // respective nu apartin claselor de baza corespunzatoare.

    // h.getTipSport();
    // e.getPret();

    // 7. Upcasting prin pointer

    // Pointerii indica subobiectele corespunzatoare
    // celor doua clase de baza din cadrul obiectului g1.
    //
    // Nici in aceasta situatie nu apare object slicing,
    // deoarece nu se construieste un obiect nou.

    Haina* ph = &g1;
    EchipamentSportiv* pe = &g1;

    cout << "=== Upcasting prin pointer ===\n\n";

    cout << *ph << endl;
    cout << *pe << endl;

    // Accesarea metodelor publice prin intermediul pointerilor.

    cout << "Marime: " << ph->getMarime() << '\n';
    cout << "Este impermeabil: " << pe->getEsteImpermeabil() << "\n\n";

    // 8. Object slicing in contextul mostenirii multiple

    // Sunt construite doua obiecte noi, fiecare preluand
    // doar partea corespunzatoare uneia dintre clasele de baza.
    //
    // Spre deosebire de upcasting-ul prin pointer sau referinta,
    // in aceasta situatie are loc o copiere efectiva.
    //
    // Atributele specifice clasei Geaca nu sunt copiate.

    Haina h2 = g1;
    EchipamentSportiv e2 = g1;

    cout << "=== Object slicing ===\n\n";

    cout << h2 << endl;
    cout << e2 << endl;

    // Obiectele h2 si e2 sunt independente de obiectul g1.

    // 9. Asignarea unui obiect derivat catre obiecte de baza

    // Operatorii de asignare ai claselor de baza primesc
    // un obiect de tip Geaca, prin conversie implicita.
    //
    // Fiecare operator copiaza doar atributele corespunzatoare
    // propriei clase.

    Haina h3;
    EchipamentSportiv e3;

    h3 = g1;
    e3 = g1;

    cout << "=== Asignare din clasa derivata in clasele de baza ===\n\n";

    cout << h3 << endl;
    cout << e3 << endl;

    // 10. Verificarea independentei obiectelor copiate

    // Inlocuim continutul obiectului initial cu cel al unui
    // obiect temporar construit fara parametri.
    //
    // Memoria detinuta anterior de g1 este eliberata prin
    // intermediul operatorilor de asignare.

    g1 = Geaca();

    cout << "=== Obiectul initial dupa resetare ===\n\n";
    cout << g1 << endl;

    // Referintele si pointerii declarati anterior continua
    // sa indice subobiectele claselor de baza din g1.
    //
    // Acestia nu detin copii independente ale obiectului.

    cout << "=== Accesarea obiectului resetat prin referinte ===\n\n";

    cout << h << endl;
    cout << e << endl;

    cout << "=== Accesarea obiectului resetat prin pointeri ===\n\n";

    cout << *ph << endl;
    cout << *pe << endl;

    // Obiectele g2 si g3 trebuie sa isi pastreze toate
    // valorile initiale, inclusiv vectorii de buzunare.
    //
    // Astfel demonstram independenta obiectelor obtinute
    // prin constructorul de copiere si operatorul de asignare.

    cout << "=== Obiectele Geaca copiate ===\n\n";

    cout << g2 << endl;
    cout << g3 << endl;

    // Si obiectele obtinute prin object slicing sunt independente
    // de obiectul initial si isi pastreaza valorile copiate.

    cout << "=== Obiectele obtinute prin object slicing ===\n\n";

    cout << h2 << endl;
    cout << e2 << endl;

    // 11. Distrugerea obiectelor

    // La iesirea din main(), obiectele locale sunt distruse
    // in ordinea inversa construirii lor.
    //
    // Pentru fiecare obiect Geaca, ordinea destructorilor este:
    // Geaca -> EchipamentSportiv -> Haina.
    //
    // Destructorul clasei Geaca elibereaza inclusiv vectorul
    // de obiecte Buzunar, prin intermediul operatorului delete[].
    // Destructorii elementelor vectorului sunt apelati automat.
    //
    // Pointerii ph si pe nu detin memoria obiectului g1,
    // astfel incat nu trebuie sa folosim delete asupra lor.
    //
    // In plus, destructorii claselor de baza nu sunt virtuali,
    // aspect pe care il vom aborda la studiul polimorfismului.

    return 0;
}