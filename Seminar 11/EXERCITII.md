# Breviar teoretic și exerciții suplimentare – Clase abstracte și interfețe în C++

- **Materia:** Programare Orientată Obiect (POO)
- **Seminar:** Seminarul 11 · Virtualizare, polimorfism, clase abstracte și interfețe
- **Punctaj:** Exerciții suplimentare, fără punctaj

## PARTEA I – Breviar teoretic și practic

### 1. Recapitulare – Moștenirea

Prin moștenire putem construi o clasă nouă pornind de la o clasă deja existentă, reutilizând și extinzând funcționalitățile acesteia.

Considerăm clasele `Livrare` și `LivrareExpress`.

O livrare express este o livrare, deci între cele două clase există o relație de tip **IS-A**.

```mermaid
classDiagram
    Livrare <|-- LivrareExpress
```

```cpp
class Livrare
{
public:

    void pregatesteColet()
    {
        cout << "Coletul este pregatit.\n";
    }

    double calculeazaCost() const
    {
        return 20.0;
    }
};

class LivrareExpress : public Livrare
{
public:

    double calculeazaCost() const
    {
        return 35.0;
    }
};
```

În funcția `main()` putem scrie:

```cpp
LivrareExpress livrare;

livrare.pregatesteColet();

cout << livrare.calculeazaCost() << endl;
```

**Rezultat:**

```text
Coletul este pregatit.
35
```

Observați că metoda `pregatesteColet()` poate fi apelată prin intermediul unui obiect de tip `LivrareExpress`, chiar dacă aceasta a fost implementată în clasa `Livrare`.

---

### 2. Recapitulare – Specificatorii de acces

Specificatorii de acces stabilesc locurile din care putem accesa membrii unei clase.

| Specificator | În propria clasă | În clasa derivată public | Din exteriorul clasei |
|---|---|---|---|
| `private` | Da | Nu | Nu |
| `protected` | Da | Da | Nu |
| `public` | Da | Da | Da |

```cpp
class Livrare
{
private:

    double cost;

protected:

    float greutate;

public:

    string destinatie;
};

class LivrareExpress : public Livrare
{
public:

    void test()
    {
        // cost = 20.0;          // Incorect

        greutate = 5.0f;         // Corect
        destinatie = "Brasov";   // Corect
    }
};
```

> [!NOTE]
> Atributele private ale clasei de bază există și în cadrul obiectului derivat, însă nu pot fi accesate direct din metodele clasei derivate.
>
> Acestea pot fi accesate indirect prin intermediul getterilor și setterilor disponibili.

---

### 3. Recapitulare – Upcasting și object slicing

Deoarece o livrare express este o livrare, putem trata un obiect `LivrareExpress` ca pe un obiect `Livrare`.

```cpp
LivrareExpress livrare;

Livrare* p = &livrare;

Livrare& r = livrare;
```

Acest fenomen se numește **upcasting**.

Atât pointerul `p`, cât și referința `r` permit accesarea subobiectului `Livrare` din cadrul obiectului `livrare`.

Nu este construit niciun obiect nou.

În schimb, dacă scriem:

```cpp
Livrare l = livrare;
```

Este construit un obiect nou, care preia numai partea corespunzătoare clasei `Livrare`.

Acest fenomen se numește **object slicing**.

| Instrucțiune | Se construiește un obiect nou? | Object slicing |
|---|---|---|
| `Livrare* p = &livrare;` | Nu | Nu |
| `Livrare& r = livrare;` | Nu | Nu |
| `Livrare l = livrare;` | Da | Da |

> [!IMPORTANT]
> În cazul upcasting-ului prin pointer sau referință, obiectul derivat continuă să existe în întregime.
>
> În cazul object slicing-ului, obiectul nou construit nu mai conține partea specifică clasei derivate.

---

### 4. Tipul static și tipul dinamic

Considerăm următoarea secvență:

```cpp
LivrareExpress livrare;

Livrare* p = &livrare;
```

Observăm două tipuri diferite:

- **Tipul static** – tipul cunoscut de compilator. Pentru expresia `*p`, acesta este `Livrare`.
- **Tipul dinamic** – tipul real al obiectului accesat. În acest exemplu, acesta este `LivrareExpress`.

```text
Livrare* p = &livrare;
   |             |
   |             +---- Obiect de tip LivrareExpress
   |
   +------------------ Tipul declarat al pointerului
```

Tipul static stabilește ce metode putem apela prin intermediul pointerului.

Tipul dinamic va deveni important atunci când vom utiliza metode virtuale.

---

### 5. Early binding – Legarea statică

Revenim la următoarea implementare:

```cpp
class Livrare
{
public:

    double calculeazaCost() const
    {
        return 20.0;
    }
};

class LivrareExpress : public Livrare
{
public:

    double calculeazaCost() const
    {
        return 35.0;
    }
};
```

În funcția `main()`:

```cpp
LivrareExpress livrare;

Livrare* p = &livrare;

cout << livrare.calculeazaCost() << endl;

cout << p->calculeazaCost() << endl;
```

**Rezultat:**

```text
35
20
```

De ce obținem două rezultate diferite, deși lucrăm cu același obiect?

Deoarece metoda `calculeazaCost()` nu este virtuală, compilatorul alege implementarea în funcție de tipul static.

- `livrare.calculeazaCost()` apelează metoda din `LivrareExpress`.
- `p->calculeazaCost()` apelează metoda din `Livrare`.

Acest mecanism se numește **early binding** sau **static binding**.

---

### 6. Late binding – Legarea dinamică

Pentru a permite selectarea metodei în funcție de tipul real al obiectului, utilizăm cuvântul-cheie `virtual`.

Modificăm clasa de bază:

```cpp
class Livrare
{
public:

    virtual double calculeazaCost() const
    {
        return 20.0;
    }
};

class LivrareExpress : public Livrare
{
public:

    double calculeazaCost() const
    {
        return 35.0;
    }
};
```

Executăm din nou:

```cpp
LivrareExpress livrare;

Livrare* p = &livrare;

cout << livrare.calculeazaCost() << endl;

cout << p->calculeazaCost() << endl;
```

**Rezultat:**

```text
35
35
```

De această dată, în cazul apelului prin pointer este selectată implementarea corespunzătoare tipului real al obiectului, adică `LivrareExpress`.

Acest mecanism se numește **late binding** sau **dynamic binding**.

| Early binding | Late binding |
|---|---|
| Legare statică | Legare dinamică |
| Alegerea implementării la compilare | Alegerea implementării în funcție de tipul dinamic |
| Contează tipul static | Contează tipul real al obiectului pentru apelul virtual |

> [!TIP]
> În cazul metodelor nevirtuale, implementarea este aleasă în funcție de tipul static.
>
> În cazul apelurilor virtuale, implementarea este aleasă în funcție de tipul dinamic al obiectului.

---

### 7. Overloading, overriding și specificatorul `override`

#### Supraîncărcarea – Overloading

Presupune existența mai multor funcții sau metode cu același nume, dar cu liste de parametri diferite.

```cpp
class Calculator
{
public:

    int aduna(int a, int b)
    {
        return a + b;
    }

    int aduna(int a, int b, int c)
    {
        return a + b + c;
    }
};
```

Am utilizat deja acest concept atunci când am implementat constructori și operatori supraîncărcați.

#### Suprascrierea – Overriding

Presupune oferirea unei implementări specifice pentru o metodă virtuală moștenită.

```cpp
class Livrare
{
public:

    virtual double calculeazaCost() const
    {
        return 20.0;
    }
};

class LivrareExpress : public Livrare
{
public:

    double calculeazaCost() const override
    {
        return 35.0;
    }
};
```

Specificatorul `override` îi comunică compilatorului că dorim să suprascriem o metodă virtuală moștenită.

Dacă uităm calificatorul `const`, de exemplu:

```cpp
double calculeazaCost() override
{
    return 35.0;
}
```

Compilatorul va semnala o eroare, deoarece metoda nu mai corespunde celei din clasa de bază.

> [!NOTE]
> Specificatorul `override` nu este obligatoriu pentru ca suprascrierea să funcționeze, însă este recomandat pentru identificarea greșelilor de implementare.
>
> O metodă virtuală rămâne virtuală în clasele derivate care o suprascriu, chiar dacă nu mai utilizăm cuvântul-cheie `virtual`.

---

### 8. Destructorul virtual

Considerăm următoarele clase:

```cpp
class Livrare
{
public:

    Livrare()
    {
        cout << "Constructor Livrare\n";
    }

    virtual ~Livrare()
    {
        cout << "Destructor Livrare\n";
    }
};

class LivrareExpress : public Livrare
{
public:

    LivrareExpress() : Livrare()
    {
        cout << "Constructor LivrareExpress\n";
    }

    ~LivrareExpress()
    {
        cout << "Destructor LivrareExpress\n";
    }
};
```

În funcția `main()`:

```cpp
Livrare* p = new LivrareExpress();

delete p;
```

**Rezultat:**

```text
Constructor Livrare
Constructor LivrareExpress
Destructor LivrareExpress
Destructor Livrare
```

La construire, constructorii sunt apelați de la clasa de bază către clasa derivată.

La distrugere, destructorii sunt apelați în ordine inversă.

Dar de ce avem nevoie de `virtual`?

Pointerul `p` este declarat ca fiind de tip `Livrare*`, însă pe HEAP există un obiect de tip `LivrareExpress`.

Destructorul virtual permite distrugerea corectă a obiectului, pornind de la tipul său real.

> [!WARNING]
> Dacă eliminăm cuvântul-cheie `virtual` din destructorul clasei de bază, distrugerea obiectului derivat prin intermediul pointerului `Livrare*` produce comportament nedefinit.
>
> Dacă obiectul derivat gestionează memorie alocată dinamic, există inclusiv riscul apariției scurgerilor de memorie.

Constructorii nu pot fi virtuali. Destructorii, în schimb, pot fi virtuali.

---

### 9. Polimorfismul dinamic

Polimorfismul ne permite să lucrăm cu obiecte de tipuri diferite prin intermediul unui tip comun.

```cpp
class Livrare
{
public:

    virtual double calculeazaCost() const
    {
        return 20.0;
    }

    virtual ~Livrare()
    {
    }
};

class LivrareStandard : public Livrare
{
public:

    double calculeazaCost() const override
    {
        return 25.0;
    }
};

class LivrareExpress : public Livrare
{
public:

    double calculeazaCost() const override
    {
        return 35.0;
    }
};
```

Ierarhia claselor:

```mermaid
classDiagram
    Livrare <|-- LivrareStandard
    Livrare <|-- LivrareExpress
```

Putem construi un vector de pointeri alocat dinamic, folosind un dublu pointer:

```cpp
Livrare** livrari = new Livrare*[3];

livrari[0] = new Livrare();
livrari[1] = new LivrareStandard();
livrari[2] = new LivrareExpress();

for (int i = 0; i < 3; i++)
{
    cout << livrari[i]->calculeazaCost() << endl;
}

for (int i = 0; i < 3; i++)
{
    delete livrari[i];
}

delete[] livrari;
```

**Rezultat:**

```text
20
25
35
```

Deși toate elementele vectorului sunt de tip `Livrare*`, acestea indică obiecte de tipuri diferite.

Nu trebuie să verificăm manual tipul fiecărui obiect. Mecanismul de virtualizare selectează automat implementarea corespunzătoare.

> [!IMPORTANT]
> Vectorul conține pointeri către obiecte, nu obiectele propriu-zise.
>
> Atât vectorul de pointeri, cât și obiectele sunt alocate pe HEAP.
>
> Mai întâi eliberăm fiecare obiect folosind `delete`, apoi vectorul de pointeri folosind `delete[]`.

---

### 10. Afișarea polimorfică

În seminarele precedente am supraîncărcat operatorul `<<` pentru afișarea obiectelor.

Totuși, un operator `<<` implementat ca funcție `friend` nemembră nu poate fi virtual.

Pentru a obține un comportament polimorfic, putem introduce o metodă membră virtuală, pe care operatorul de afișare o va apela.

```cpp
class Livrare
{
    string destinatie;

protected:

    virtual void afisare(ostream& out) const
    {
        out << "Destinatie: " << this->destinatie << endl;
    }

public:

    Livrare(const string destinatie)
    {
        this->destinatie = destinatie;
    }

    virtual ~Livrare()
    {
    }

    friend ostream& operator<<(ostream& out, const Livrare& l)
    {
        l.afisare(out);

        return out;
    }
};

class LivrareExpress : public Livrare
{
    int durataOre;

protected:

    void afisare(ostream& out) const override
    {
        Livrare::afisare(out);

        out << "Durata: " << this->durataOre << " ore\n";
    }

public:

    LivrareExpress(const string destinatie, const int durataOre)
        : Livrare(destinatie)
    {
        this->durataOre = durataOre;
    }
};
```

Testăm în funcția `main()`:

```cpp
Livrare* p = new LivrareExpress("Brasov", 6);

cout << *p;

delete p;
```

**Rezultat:**

```text
Destinatie: Brasov
Durata: 6 ore
```

Cum funcționează?

```mermaid
%%{init: {"flowchart": {"padding": 30}}}%%
flowchart TD
    A["cout << *p"] --> B["operator<<"]
    B --> C["Apel virtual al metodei afisare"]
    C --> D["LivrareExpress::afisare"]
    D --> E["Livrare::afisare"]
    E --> F["Afisarea atributelor proprii clasei LivrareExpress"]
```

Operatorul `<<` a fost implementat o singură dată, în clasa de bază.

Metoda virtuală `afisare()` este cea care permite selectarea comportamentului corespunzător tipului real al obiectului.

> [!NOTE]
> Am declarat metoda `afisare()` în zona `protected`, deoarece dorim să o utilizăm în clasele derivate, dar nu dorim să o apelăm direct din `main()`.

---

### 11. Metodele virtuale pure

O metodă virtuală obișnuită poate fi suprascrisă în clasele derivate, dar acest lucru nu este obligatoriu.

Dacă dorim să impunem existența unui comportament specific în clasele concrete (derivate), putem utiliza o metodă virtuală pură.

```cpp
class Livrare
{
public:

    virtual double calculeazaCost() const = 0;

    virtual ~Livrare()
    {
    }
};
```

Observați sintaxa `= 0`.

Aceasta nu reprezintă o atribuire și nu înseamnă că metoda returnează valoarea `0`.

Prin această sintaxă declarăm metoda ca fiind **virtuală pură**.

Clasa derivată trebuie să ofere sau să moștenească o suprascriere nepură pentru a putea fi instanțiată.

```cpp
class LivrareExpress : public Livrare
{
public:

    double calculeazaCost() const override
    {
        return 35.0;
    }
};
```

---

### 12. Clasele abstracte

O clasă abstractă este o clasă care are cel puțin o metodă virtuală pură rămasă fără o suprascriere finală nepură.

Nu putem construi direct obiecte ale unei clase abstracte.

```cpp
// Livrare l;                  // Incorect

// Livrare* p = new Livrare(); // Incorect

LivrareExpress le;            // Corect

Livrare* p = new LivrareExpress(); // Corect

delete p;
```

Putem însă utiliza pointeri și referințe către clasa abstractă pentru a accesa obiectele claselor derivate concrete.

O clasă abstractă poate conține:

- atribute;
- constructori și destructori;
- getteri și setteri;
- metode obișnuite;
- metode virtuale;
- metode virtuale pure;
- operatori supraîncărcați;
- funcții statice și funcții `friend`.

> [!IMPORTANT]
> Faptul că o clasă este abstractă nu înseamnă că aceasta nu poate avea constructori sau implementări.
>
> Constructorii săi sunt utilizați pentru construirea părții moștenite din cadrul obiectelor claselor derivate.

---

### 13. Metode virtuale pure cu implementare

În C++, o metodă virtuală pură poate avea și o implementare.

Considerăm următorul exemplu:

```cpp
class Livrare
{
    double costBaza;

public:

    Livrare(const double costBaza)
    {
        this->costBaza = costBaza;
    }

    virtual double calculeazaCost() const = 0
    {
        return this->costBaza;
    }

    virtual ~Livrare()
    {
    }
};

class LivrareExpress : public Livrare
{
    double taxaUrgenta;

public:

    LivrareExpress(const double costBaza, const double taxaUrgenta)
        : Livrare(costBaza)
    {
        this->taxaUrgenta = taxaUrgenta;
    }

    double calculeazaCost() const override
    {
        return Livrare::calculeazaCost() + this->taxaUrgenta;
    }
};
```

Testăm:

```cpp
Livrare* p = new LivrareExpress(20.0, 15.0);

cout << p->calculeazaCost() << endl;

delete p;
```

**Rezultat:**

```text
35
```

Metoda din clasa derivată reutilizează implementarea metodei virtuale pure din clasa de bază, apoi adaugă taxa specifică livrării express.

```text
Cost final = Cost de baza + Taxa de urgenta

Cost final = 20 + 15

Cost final = 35
```

Apelul explicit:

```cpp
Livrare::calculeazaCost()
```

permite utilizarea implementării din clasa `Livrare`, fără selectarea virtuală a metodei.

> [!IMPORTANT]
> Existența unei implementări nu elimină caracterul virtual pur al metodei.
>
> Clasa `Livrare` rămâne abstractă și nu poate fi instanțiată direct.

> [!NOTE]
> În cadrul seminarului utilizăm sintaxa acceptată de compilatorul Microsoft Visual C++ (MSVC), care permite implementarea metodelor virtuale pure direct în interiorul clasei.
>
> În C++ standard, implementarea unei metode virtuale pure trebuie scrisă în exteriorul clasei. Dacă utilizați GCC sau Clang, va trebui să adaptați această sintaxă.

---

### 14. Interfețele în C++

O interfață reprezintă un contract care stabilește ce operații trebuie să ofere o clasă, fără să stabilească modul în care acestea sunt implementate.

În C++ standard nu există un cuvânt-cheie dedicat pentru definirea interfețelor. Acestea sunt reprezentate prin clase abstracte.

În cadrul acestui seminar, vom considera că o interfață este o clasă abstractă care nu conține atribute de instanță și ale cărei metode sunt toate virtuale pure, inclusiv destructorul.

Considerăm interfața `IReducereAplicabila`, care descrie obiectele pentru care poate fi calculată o reducere de preț.

```cpp
class IReducereAplicabila
{
public:

    virtual double calculeazaReducere() const = 0;

    virtual double calculeazaPretFinal() const = 0;

    virtual ~IReducereAplicabila() = 0
    {
    }
};
```

O carte comercializată cu reducere poate implementa această interfață.

```cpp
class Carte : public IReducereAplicabila
{
    double pret;

public:

    Carte(const double pret)
    {
        this->pret = pret;
    }

    double calculeazaReducere() const override
    {
        return this->pret * 0.10;
    }

    double calculeazaPretFinal() const override
    {
        return this->pret - this->calculeazaReducere();
    }
};
```

Testăm:

```cpp
IReducereAplicabila* p = new Carte(100.0);

cout << p->calculeazaReducere() << endl;

cout << p->calculeazaPretFinal() << endl;

delete p;
```

**Rezultat:**

```text
10
90
```

Interfața nu conține atributul `pret` și nu stabilește procentul reducerii.

Aceste detalii aparțin clasei care implementează interfața.

În cadrul seminarului vom utiliza următoarea convenție pentru interfețe:

- numele începe cu litera `I`;
- nu conțin atribute de instanță și nu definesc explicit constructori;
- toate metodele sunt virtuale pure, inclusiv destructorul;
- metodele virtuale pure nu au implementări, cu excepția destructorului;
- metodele care definesc contractul sunt publice, însă metodele auxiliare destinate afișării polimorfice pot fi protejate;
- destructorul este public.

> [!IMPORTANT]
> Destructorul virtual pur trebuie să aibă obligatoriu o implementare, deoarece acesta este apelat automat în timpul distrugerii obiectelor claselor derivate.

---

### 15. Clasă concretă, clasă abstractă și interfață

| Caracteristică | Clasă concretă | Clasă abstractă | Interfață |
|---|---|---|---|
| Poate fi instanțiată direct | Da | Nu | Nu |
| Poate conține atribute de instanță | Da | Da | Nu |
| Poate conține metode nevirtuale | Da | Da | Nu |
| Poate conține metode virtuale nepure | Da | Da | Nu |
| Poate declara metode virtuale pure proprii | Nu | Da | Da |
| Poate defini metode virtuale pure proprii | Nu | Da | Doar destructorul |
| Poate avea destructor virtual | Da | Da | Da, obligatoriu virtual pur |
| Poate fi utilizată prin pointeri și referințe | Da | Da | Da |

*Pentru interfețe, tabelul respectă convenția de proiectare utilizată în cadrul seminarului.*

> [!TIP]
> O clasă abstractă poate oferi atât informații și implementări comune, cât și operații care trebuie suprascrise.
>
> O interfață stabilește în principal ce operații trebuie să ofere clasele care o implementează.

---

## PARTEA II – Exerciții suplimentare

> [!NOTE]
> Exercițiile sunt **opționale și nu se punctează**. Toate formulele și tarifele prezentate sunt simplificate, în scop didactic.

### Exercițiul 1 – Clase abstracte: Abonamente

#### 1. Context

O companie comercializează mai multe tipuri de abonamente: abonamente pentru fitness, telefonie și internet.

Toate abonamentele au un cost lunar de bază și o taxă de activare, însă costurile finale diferă în funcție de serviciile oferite.

Vom construi o ierarhie formată din cinci clase.

#### 2. Ierarhia de clase

```mermaid
classDiagram
    class Abonament {
        <<abstract>>
    }

    Abonament <|-- AbonamentFitness
    Abonament <|-- AbonamentTelefonie
    Abonament <|-- AbonamentInternet
    AbonamentInternet <|-- AbonamentFibraOptica
```

Relațiile dintre clase sunt de tip **IS-A**:

- Un abonament de fitness este un abonament.
- Un abonament de telefonie este un abonament.
- Un abonament de internet este un abonament.
- Un abonament de fibră optică este un tip de abonament de internet.

#### 3. Definirea claselor

Porniți de la următoarele clase, păstrând numele și tipurile atributelor:

```cpp
class Abonament
{
    char* titular;
    double tarifLunar;
    double taxaActivare;

public:

    virtual double calculeazaCostLunar() const = 0;

    virtual double calculeazaTaxaActivare() const = 0;
};

class AbonamentFitness : public Abonament
{
    char* denumireSala;
    int numarSedinteAntrenor;
    bool areCardAcces;

public:

    // Implementati metodele necesare.
};

class AbonamentTelefonie : public Abonament
{
    char* operatorTelefonie;
    int numarGBSuplimentari;
    bool areSIMFizic;

public:

    // Implementati metodele necesare.
};

class AbonamentInternet : public Abonament
{
    char* furnizor;
    int vitezaMbps;
    bool routerInchiriat;

public:

    // Implementati metodele necesare.
};

class AbonamentFibraOptica : public AbonamentInternet
{
    char* tipEchipament;
    bool instalareUrgenta;

public:

    // Implementati metodele necesare.
};
```

Semnificația unor atribute:

| Atribut | Semnificație |
|---|---|
| `tarifLunar` | Costul lunar de bază al abonamentului |
| `taxaActivare` | Taxa de bază pentru activarea abonamentului |
| `numarSedinteAntrenor` | Numărul ședințelor lunare cu antrenor personal |
| `areCardAcces` | Indică emiterea unui card fizic de acces |
| `numarGBSuplimentari` | Numărul de GB suplimentari incluși lunar |
| `areSIMFizic` | Indică emiterea unei cartele SIM fizice |
| `vitezaMbps` | Viteza abonamentului de internet |
| `routerInchiriat` | Indică închirierea lunară a unui router |
| `tipEchipament` | Tipul echipamentului utilizat pentru conexiunea prin fibră optică |
| `instalareUrgenta` | Indică solicitarea instalării în regim de urgență |

#### 4. Constructori și destructori

Implementați pentru toate cele cinci clase:

- constructorul fără parametri;
- constructorul cu toți parametrii;
- destructorul.

Constructorii fără parametri vor inițializa:

- pointerii cu `nullptr`;
- atributele numerice cu `0`;
- atributele de tip `bool` cu `false`.

Realizați copiere profundă pentru toate șirurile de caractere primite în constructori.

Utilizați lista de inițializare pentru apelarea constructorilor claselor de bază.

> [!IMPORTANT]
> Destructorul clasei `Abonament` trebuie să fie virtual.
>
> Fiecare clasă trebuie să elibereze numai memoria pe care o deține.

---

#### 5. Implementarea metodelor virtuale pure

Ambele metode virtuale pure din clasa `Abonament` trebuie să aibă și implementări.

Clasele derivate vor reutiliza implementările claselor părinte și vor adăuga costurile specifice.

Toate costurile sunt exprimate în lei.

##### Clasa `Abonament`

```text
Cost lunar = tarifLunar

Taxa de activare = taxaActivare
```

##### Clasa `AbonamentFitness`

```text
Cost lunar = Cost lunar calculat in Abonament
           + numarSedinteAntrenor * 30

Taxa de activare = Taxa calculata in Abonament
                + 20 daca areCardAcces este true
```

##### Clasa `AbonamentTelefonie`

```text
Cost lunar = Cost lunar calculat in Abonament
           + numarGBSuplimentari * 5

Taxa de activare = Taxa calculata in Abonament
                + 10 daca areSIMFizic este true
```

##### Clasa `AbonamentInternet`

```text
Cost lunar = Cost lunar calculat in Abonament
           + 15 daca routerInchiriat este true

Taxa de activare = Taxa calculata in Abonament
                + 50
```

##### Clasa `AbonamentFibraOptica`

```text
Cost lunar = Cost lunar calculat in AbonamentInternet
           + 20

Taxa de activare = Taxa calculata in AbonamentInternet
                + 50 daca instalareUrgenta este true
```

**Exemple de rezultate:**

Considerăm pentru toate abonamentele un tarif lunar de bază de `100` lei și o taxă de activare de bază de `30` lei.

| Abonament | Caracteristici suplimentare | Cost lunar | Taxă de activare |
|---|---|---:|---:|
| Fitness | 2 ședințe, card de acces | 160 | 50 |
| Telefonie | 4 GB suplimentari, SIM fizic | 120 | 40 |
| Internet | Router închiriat | 115 | 80 |
| Fibră optică | Router închiriat, instalare urgentă | 135 | 130 |

> [!IMPORTANT]
> Reutilizați implementările metodelor virtuale din clasele părinte.
>
> În clasa `AbonamentFibraOptica`, reutilizați implementările din `AbonamentInternet`, nu direct pe cele din `Abonament`.
>
> Utilizați specificatorul `override` pentru toate metodele suprascrise.

---

#### 6. Afișarea polimorfică

Implementați în clasa `Abonament`:

- metoda virtuală `afisare(ostream& out) const`, în zona `protected`;
- operatorul `<<`, ca funcție `friend`, pentru afișarea unui obiect primit prin referință constantă.

Operatorul trebuie să utilizeze metoda virtuală `afisare()`.

Suprascrieți metoda `afisare()` în toate clasele derivate, reutilizând implementările claselor părinte.

Fiecare obiect trebuie să afișeze atât atributele moștenite, cât și atributele proprii.

Nu implementați separat operatorul `<<` pentru fiecare clasă derivată.

---

#### 7. Testarea în funcția `main()`

Construiți un vector de patru pointeri alocat dinamic, folosind un dublu pointer:

```cpp
Abonament** abonamente = new Abonament*[4];
```

Alocați dinamic:

- un obiect de tip `AbonamentFitness`;
- un obiect de tip `AbonamentTelefonie`;
- un obiect de tip `AbonamentInternet`;
- un obiect de tip `AbonamentFibraOptica`.

Inițializați obiectele cu valori alese de voi.

Parcurgeți vectorul și afișați pentru fiecare obiect:

- toate atributele sale, folosind operatorul `<<`;
- costul lunar;
- taxa de activare.

Calculați suma costurilor lunare ale celor patru abonamente.

Calculați și suma taxelor de activare.

Eliberați memoria tuturor obiectelor folosind `delete`, apoi eliberați vectorul de pointeri folosind `delete[]`.

Testați separat și următoarea relație:

```cpp
AbonamentInternet* internet;

// Alocati un obiect de tip AbonamentFibraOptica.
```

Apelați metodele de calcul și operatorul de afișare prin intermediul acestui pointer, apoi eliberați obiectul alocat folosind `delete`.

**Întrebări:**

- De ce nu putem construi un obiect de tip `Abonament`?
- De ce putem declara un pointer de tip `Abonament*`?
- De ce clasa `Abonament` rămâne abstractă, chiar dacă metodele virtuale pure au implementări?
- Ce implementare este apelată pentru un abonament de fibră optică?
- Cum sunt reutilizate implementările claselor părinte?
- În ce ordine sunt apelați constructorii și destructorii pentru un obiect de tip `AbonamentFibraOptica`?
- Ce s-ar întâmpla dacă destructorul clasei `Abonament` nu ar fi virtual?

---

### Exercițiul 2 – Interfețe: Consumatori de energie electrică

#### 1. Context

Dorim să construim o aplicație care calculează consumul zilnic de energie electrică pentru diferite dispozitive dintr-o locuință.

Vom considera un bec, un televizor, o mașină de spălat și un televizor inteligent.

Deși dispozitivele au caracteristici diferite, toate consumă energie electrică și permit calcularea costului aferent consumului.

#### 2. Ierarhia de clase

```mermaid
classDiagram
    class IConsumatorElectric {
        <<interface>>
    }

    IConsumatorElectric <|.. Bec
    IConsumatorElectric <|.. Televizor
    IConsumatorElectric <|.. MasinaSpalat
    Televizor <|-- TelevizorSmart
```

Relațiile dintre clase sunt justificate astfel:

- Un bec electric este un consumator de energie electrică.
- Un televizor este un consumator de energie electrică.
- O mașină de spălat electrică este un consumator de energie electrică.
- Un televizor inteligent este un televizor.

Clasa `TelevizorSmart` respectă implicit contractul interfeței, datorită moștenirii clasei `Televizor`.

#### 3. Definirea claselor

```cpp
class IConsumatorElectric
{
public:

    virtual double calculeazaConsum() const = 0;

    virtual double calculeazaCost(const double tarifKWh) const = 0;

    virtual ~IConsumatorElectric() = 0 
    {
    }
};

class Bec : public IConsumatorElectric
{
    char* tipBec;
    double putereW;
    double oreFunctionare;

public:

    // Implementati metodele necesare.
};

class Televizor : public IConsumatorElectric
{
    char* model;
    double putereW;
    double oreFunctionare;

public:

    // Implementati metodele necesare.
};

class MasinaSpalat : public IConsumatorElectric
{
    char* model;
    double consumPerCiclu;
    int numarCicluri;

public:

    // Implementati metodele necesare.
};

class TelevizorSmart : public Televizor
{
    char* sistemOperare;
    double putereStandbyW;
    double oreStandby;

public:

    // Implementati metodele necesare.
};
```

Semnificația atributelor:

| Atribut | Semnificație |
|---|---|
| `putereW` | Puterea electrică exprimată în wați |
| `oreFunctionare` | Numărul zilnic de ore de funcționare |
| `consumPerCiclu` | Consumul unui ciclu de spălare, exprimat în kWh |
| `numarCicluri` | Numărul de cicluri de spălare efectuate într-o zi |
| `sistemOperare` | Sistemul de operare al televizorului inteligent |
| `putereStandbyW` | Puterea consumată în modul standby, exprimată în wați |
| `oreStandby` | Numărul zilnic de ore petrecute în modul standby |
| `tarifKWh` | Prețul unui kWh de energie electrică |

> [!NOTE]
> Considerăm că toate valorile numerice primite sunt valide și nenegative.
>
> Pentru televizorul inteligent, orele de funcționare și orele de standby sunt perioade distincte.

---

#### 4. Constructori și destructori

Implementați pentru cele patru clase concrete:

- constructorul fără parametri;
- constructorul cu toți parametrii;
- destructorul.

Realizați copiere profundă pentru atributele de tip `char*`.

Inițializați pointerii cu `nullptr` și atributele numerice cu `0` în constructorii fără parametri.

În clasa `TelevizorSmart`, utilizați lista de inițializare pentru apelarea constructorului clasei `Televizor`.

> [!IMPORTANT]
> Interfața nu trebuie să conțină atribute de instanță.
>
> Toate metodele interfeței trebuie să fie virtuale pure, inclusiv destructorul.
>
> Singura metodă virtuală pură a interfeței care trebuie să aibă o implementare este destructorul.

---

#### 5. Implementarea metodelor virtuale pure

Consumul zilnic va fi exprimat în kWh, iar costul zilnic în lei.

##### Clasa `Bec`

```text
Consum = putereW * oreFunctionare / 1000

Cost = Consum * tarifKWh
```

##### Clasa `Televizor`

```text
Consum = putereW * oreFunctionare / 1000

Cost = Consum * tarifKWh
```

##### Clasa `MasinaSpalat`

```text
Consum = consumPerCiclu * numarCicluri

Cost = Consum * tarifKWh
```

##### Clasa `TelevizorSmart`

```text
Consum = Consumul calculat in Televizor
       + putereStandbyW * oreStandby / 1000
```

Pentru calcularea costului, reutilizați metoda moștenită din clasa `Televizor`.

Implementați metoda `calculeazaCost()` din `Televizor` astfel încât aceasta să apeleze virtual metoda `calculeazaConsum()`.

Astfel, clasa `TelevizorSmart` nu va trebui să suprascrie metoda `calculeazaCost()` pentru a obține costul corect.

**Exemple de rezultate:**

Considerăm un tarif de `1.5` lei/kWh.

| Dispozitiv | Caracteristici | Consum zilnic | Cost zilnic |
|---|---|---:|---:|
| Bec | 10 W, 5 ore | 0.05 kWh | 0.075 lei |
| Televizor | 100 W, 4 ore | 0.4 kWh | 0.6 lei |
| Mașină de spălat | 0.8 kWh/ciclu, 2 cicluri | 1.6 kWh | 2.4 lei |
| Televizor smart | 100 W, 4 ore; standby 5 W, 20 ore | 0.5 kWh | 0.75 lei |

> [!TIP]
> Nu este necesar ca o clasă derivată să suprascrie toate metodele virtuale moștenite.
>
> Dacă implementarea moștenită este potrivită, aceasta poate fi reutilizată fără modificări.

---

#### 6. Afișarea polimorfică

Extindeți interfața prin adăugarea următoarei metode virtuale pure în zona `protected`:

```cpp
virtual void afisare(ostream& out) const = 0;
```

Supraîncărcați operatorul `<<` ca funcție `friend` în cadrul interfeței `IConsumatorElectric`.

Operatorul trebuie să apeleze metoda virtuală `afisare()` și să returneze fluxul primit.

Implementați metoda `afisare()` în toate clasele concrete.

În clasa `TelevizorSmart`, reutilizați implementarea metodei din clasa `Televizor` și afișați suplimentar atributele proprii.

> [!NOTE]
> Funcția `friend` asociată operatorului `<<` este o funcție nemembră. Aceasta nu modifică natura contractului definit prin metodele virtuale pure ale interfeței.

---

#### 7. Testarea în funcția `main()`

Construiți un vector de patru pointeri către interfață, alocat dinamic, folosind un dublu pointer:

```cpp
IConsumatorElectric** dispozitive = new IConsumatorElectric*[4];
```

Alocați dinamic:

- un obiect de tip `Bec`;
- un obiect de tip `Televizor`;
- un obiect de tip `MasinaSpalat`;
- un obiect de tip `TelevizorSmart`.

Parcurgeți vectorul și afișați:

- toate atributele fiecărui dispozitiv;
- consumul zilnic;
- costul zilnic.

Calculați consumul total al celor patru dispozitive.

Calculați costul total al energiei consumate.

Eliberați memoria tuturor obiectelor prin intermediul pointerilor către interfață, folosind `delete`, apoi eliberați vectorul de pointeri folosind `delete[]`.

Testați separat și accesarea unui televizor inteligent alocat dinamic printr-un pointer de tip `Televizor*`, apoi eliberați obiectul folosind `delete`.

**Întrebări:**

- De ce interfața nu conține atributele `putereW` și `oreFunctionare`?
- De ce metodele virtuale pure de calcul ale interfeței nu au implementări?
- De ce destructorul virtual pur al interfeței trebuie să aibă o implementare?
- De ce nu putem instanția direct o interfață?
- De ce putem utiliza același tip de pointer pentru toate cele patru dispozitive?
- De ce clasa `TelevizorSmart` nu trebuie să moștenească direct și interfața `IConsumatorElectric`?
- Ce implementare a metodei `calculeazaConsum()` este apelată pentru un obiect de tip `TelevizorSmart`?
- De ce metoda `calculeazaCost()` moștenită din `Televizor` poate calcula corect costul unui televizor inteligent?

---

## PARTEA III – Recomandări și observații finale

- Rezolvați fiecare dintre cele două exerciții într-un fișier `.cpp` separat (adică 2 programe separate, unul pentru clasa abstractă și unul pentru interfață).
- Includeți bibliotecile necesare, precum `<iostream>`, `<string>` și `<cstring>`.
- Păstrați atributele în zona `private`.
- Utilizați `new[]` și `delete[]` pentru gestionarea șirurilor de caractere alocate dinamic.
- Nu înlocuiți atributele `char*` cu `string`.
- Nu este necesară implementarea constructorilor de copiere și a operatorilor de asignare pentru aceste exerciții. În lipsa acestora, evitați copierea și asignarea obiectelor care dețin memorie alocată dinamic.
- Reutilizați constructorii și metodele claselor părinte.
- Utilizați specificatorul `override` pentru metodele suprascrise.
- Nu utilizați verificări manuale ale tipurilor obiectelor pentru a înlocui polimorfismul.
- Verificați dacă destructorii sunt apelați corect și dacă întreaga memorie alocată dinamic este eliberată.

> [!IMPORTANT]
> Nu confundați o metodă virtuală cu o metodă virtuală pură.
>
>
> Nu confundați suprascrierea cu supraîncărcarea.
>
> Nu confundați upcasting-ul cu object slicing-ul.
>
> Încercați să înțelegeți diferențele dintre aceste concepte, nu doar să memorați sintaxa lor.

**Obiectivul principal este să înțelegeți cum putem lucra cu obiecte de tipuri diferite prin intermediul unei clase de bază comune, fără să cunoaștem în prealabil tipul concret al fiecărui obiect.**

**Exercițiile sunt suplimentare, opționale și nu influențează nota finală.**
