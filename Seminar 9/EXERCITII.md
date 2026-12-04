# Exerciții suplimentare – Moștenirea multiplă și compoziția în C++

- **Materia:** Programare Orientată Obiect (POO)
- **Seminar:** Seminarul 9 · Moștenirea multiplă și relațiile dintre clase
- **Punctaj:** Exerciții suplimentare, fără punctaj

### 1. Scopul exercițiilor

Aceste exerciții sunt destinate aprofundării noțiunilor prezentate la seminar, în special a conceptului de **moștenire multiplă** și a relațiilor care pot exista între clase.

Vom construi un sistem simplificat pentru reprezentarea unei autorulote, care poate fi considerată atât un vehicul rutier, cât și un spațiu locuibil, având în componența sa un rezervor de apă și mai multe paturi.

Prin rezolvarea exercițiilor veți exersa:

- identificarea relațiilor de tip **IS-A**, **HAS-A** și **HAS-MANY**;
- moștenirea publică a mai multor clase de bază;
- apelarea constructorilor claselor de bază din constructorii clasei derivate;
- utilizarea obiectelor ca atribute ale unei clase;
- gestionarea unui vector de obiecte alocat dinamic;
- implementarea constructorului de copiere și a operatorului de asignare în contextul moștenirii multiple și al compoziției;
- gestionarea corectă a memoriei alocate dinamic;
- implementarea getterilor și setterilor;
- apelarea metodelor publice ale claselor de bază prin intermediul unui obiect al clasei derivate;
- rezolvarea ambiguităților care pot apărea în contextul moștenirii multiple;
- reutilizarea operatorilor de afișare;
- conversia implicită către fiecare dintre clasele de bază (*upcasting*);
- înțelegerea fenomenului de *object slicing*;
- identificarea ordinii în care sunt apelați constructorii și destructorii.

> [!NOTE]
> Exercițiile sunt **opționale și nu se punctează**. Le puteți rezolva pentru a exersa suplimentar noțiunile discutate la seminar.

---

### 2. Organizarea programului

Toate cerințele vor fi rezolvate într-un **singur fișier `.cpp`**, în care se va afla și funcția `main()`.

Vom utiliza următoarele cinci clase:

- `VehiculRutier`;
- `SpatiuLocuibil`;
- `RezervorApa`;
- `Pat`;
- `Autorulota`.

O autorulotă este un vehicul rutier, deoarece poate circula pe drumurile publice, dar reprezintă și un spațiu locuibil, deoarece oferă condițiile necesare pentru cazare.

În cadrul acestor exerciții, considerăm că o autorulotă conține un singur rezervor de apă și poate avea mai multe paturi.

Relațiile dintre clase sunt următoarele:

| Clasa | Clasa asociată | Tipul relației |
|---|---|---|
| `Autorulota` | `VehiculRutier` | IS-A |
| `Autorulota` | `SpatiuLocuibil` | IS-A |
| `Autorulota` | `RezervorApa` | HAS-A |
| `Autorulota` | `Pat` | HAS-MANY |

Relațiile dintre cele cinci clase pot fi reprezentate astfel:

```mermaid
classDiagram
    VehiculRutier <|-- Autorulota
    SpatiuLocuibil <|-- Autorulota
    Autorulota "1" *-- "1" RezervorApa
    Autorulota "1" *-- "0..*" Pat
```

Clasa `Autorulota` va moșteni public clasele `VehiculRutier` și `SpatiuLocuibil`.

Relația cu clasa `RezervorApa` va fi implementată prin intermediul unui obiect membru, iar relația cu clasa `Pat` va fi implementată prin intermediul unui vector de obiecte alocat dinamic.

> [!IMPORTANT]
> Înainte de a începe implementarea, analizați semnificația fiecărei relații.
>
> O autorulotă **este** un vehicul rutier și **este** un spațiu locuibil, dar **are** un rezervor de apă și **conține** mai multe paturi.
>
> Nu orice relație dintre două clase trebuie implementată prin moștenire. În anumite situații, compoziția reprezintă o alegere mai potrivită.

---

### 3. Definirea claselor

Porniți de la următoarele clase, păstrând **numele și tipurile atributelor**:

```cpp
class VehiculRutier
{
    char* marca;
    int numarLocuri;
    float lungime;
};

class SpatiuLocuibil
{
    char* tipIncalzire;
    double suprafata;
    float lungime;
};

class RezervorApa
{
    float capacitate;
    float cantitateCurenta;
    bool estePentruApaPotabila;
};

class Pat
{
    string tip;
    float latime;
    float lungime;
};

class Autorulota : public VehiculRutier, public SpatiuLocuibil
{
    char* model;
    double pret;

    RezervorApa rezervor;

    int numarPaturi;
    Pat* paturi;
};
```

#### Atributele clasei `VehiculRutier`

- **`marca`** (`char*`) – marca vehiculului, memorată într-un șir de caractere alocat dinamic;
- **`numarLocuri`** (`int`) – numărul de locuri disponibile pentru pasageri în timpul deplasării;
- **`lungime`** (`float`) – lungimea totală a vehiculului, exprimată în metri.

#### Atributele clasei `SpatiuLocuibil`

- **`tipIncalzire`** (`char*`) – tipul sistemului de încălzire, de exemplu `"Electric"`, `"Gaz"` sau `"Diesel"`;
- **`suprafata`** (`double`) – suprafața spațiului locuibil, exprimată în metri pătrați;
- **`lungime`** (`float`) – lungimea interioară a spațiului locuibil, exprimată în metri.

#### Atributele clasei `RezervorApa`

- **`capacitate`** (`float`) – capacitatea maximă a rezervorului, exprimată în litri;
- **`cantitateCurenta`** (`float`) – cantitatea de apă disponibilă în rezervor;
- **`estePentruApaPotabila`** (`bool`) – indică dacă rezervorul este destinat stocării apei potabile.

#### Atributele clasei `Pat`

- **`tip`** (`string`) – tipul patului, de exemplu `"Individual"`, `"Dublu"` sau `"Rab atabil"` fără spațiu, respectiv `"Rabatabil"`;
- **`latime`** (`float`) – lățimea patului, exprimată în centimetri;
- **`lungime`** (`float`) – lungimea patului, exprimată în centimetri.

#### Atributele clasei `Autorulota`

- **`model`** (`char*`) – modelul autorulotei, memorat într-un șir de caractere alocat dinamic;
- **`pret`** (`double`) – prețul autorulotei, exprimat în lei;
- **`rezervor`** (`RezervorApa`) – obiectul care reprezintă rezervorul de apă al autorulotei;
- **`numarPaturi`** (`int`) – numărul de paturi disponibile;
- **`paturi`** (`Pat*`) – pointer către un vector de obiecte de tip `Pat`, alocat dinamic.

> [!NOTE]
> Observați că atât clasa `VehiculRutier`, cât și clasa `SpatiuLocuibil` conțin un atribut numit `lungime`.
>
> Cele două atribute au semnificații diferite: unul reprezintă lungimea totală a vehiculului, iar celălalt lungimea interioară a spațiului locuibil.
>
> Vom utiliza această particularitate pentru a analiza ambiguitățile care pot apărea în contextul moștenirii multiple.

> [!IMPORTANT]
> Atributele tuturor claselor trebuie să rămână în zona `private`.
>
> Adăugați zona `public` pentru constructori, destructori și metodele necesare.
>
> Nu înlocuiți atributele de tip `char*` cu `string` și nu utilizați `std::vector` sau alte containere STL pentru memorarea paturilor.
>
> Pentru gestionarea memoriei utilizați operatorii `new[]` și `delete[]`.

---

### 4. Valorile implicite ale atributelor

Constructorii fără parametri vor utiliza următoarele valori implicite:

| Clasa | Atribut | Valoare implicită |
|---|---|---|
| `VehiculRutier` | `marca` | `nullptr` |
| `VehiculRutier` | `numarLocuri` | `0` |
| `VehiculRutier` | `lungime` | `0.0f` |
| `SpatiuLocuibil` | `tipIncalzire` | `nullptr` |
| `SpatiuLocuibil` | `suprafata` | `0.0` |
| `SpatiuLocuibil` | `lungime` | `0.0f` |
| `RezervorApa` | `capacitate` | `0.0f` |
| `RezervorApa` | `cantitateCurenta` | `0.0f` |
| `RezervorApa` | `estePentruApaPotabila` | `false` |
| `Pat` | `tip` | `"N/A"` |
| `Pat` | `latime` | `0.0f` |
| `Pat` | `lungime` | `0.0f` |
| `Autorulota` | `model` | `nullptr` |
| `Autorulota` | `pret` | `0.0` |
| `Autorulota` | `rezervor` | Obiect construit fără parametri |
| `Autorulota` | `numarPaturi` | `0` |
| `Autorulota` | `paturi` | `nullptr` |

> [!NOTE]
> Nu este necesară alocarea dinamică explicită a memoriei în constructorii fără parametri.
>
> Atributul `rezervor` reprezintă un obiect, nu un pointer, motiv pentru care acesta trebuie construit chiar dacă autorulota este inițializată folosind constructorul fără parametri.

---

### 5. Exerciții ușoare – 10 exerciții

#### Exercițiul 1 – Stabilirea relațiilor dintre clase

Definiți cele cinci clase folosind atributele prezentate anterior.

**Cerințe:**

1. Declarați toate atributele în zona `private`.
2. Stabiliți relația de moștenire publică dintre clasa `Autorulota` și clasa `VehiculRutier`.
3. Stabiliți relația de moștenire publică dintre clasa `Autorulota` și clasa `SpatiuLocuibil`.
4. Utilizați un obiect de tip `RezervorApa` ca atribut al clasei `Autorulota`.
5. Utilizați un pointer către obiecte de tip `Pat` pentru memorarea paturilor.
6. Explicați, prin comentarii, tipul fiecărei relații.

**Întrebări:**

- Orice autorulotă poate fi considerată un vehicul rutier?
- Orice vehicul rutier poate fi considerat o autorulotă?
- Orice spațiu locuibil este și un vehicul rutier?
- De ce clasa `Autorulota` nu trebuie să moștenească clasele `RezervorApa` și `Pat`?
- Care este diferența dintre relațiile HAS-A și HAS-MANY?

---

#### Exercițiul 2 – Implementarea funcțiilor auxiliare

Implementați o funcție numită **`copiazaSir()`**, care primește un șir de caractere și returnează un pointer către o copie profundă a acestuia.

Funcția trebuie:

1. Să verifice dacă pointerul primit este `nullptr`.
2. Să determine lungimea șirului de caractere.
3. Să aloce dinamic memoria necesară, inclusiv pentru caracterul terminator `'\0'`.
4. Să copieze conținutul șirului primit.
5. Să returneze pointerul către noua zonă de memorie.

Dacă pointerul primit este `nullptr`, funcția trebuie să returneze `nullptr`.

**Exemplu de utilizare:**

```cpp
char* copie = copiazaSir("Fiat");

cout << copie << endl;

delete[] copie;
```

Funcția va fi utilizată ulterior în clasele `VehiculRutier`, `SpatiuLocuibil` și `Autorulota`.

> [!TIP]
> Întrucât clasele `VehiculRutier` și `SpatiuLocuibil` sunt independente și ambele gestionează șiruri de caractere alocate dinamic, puteți implementa funcția `copiazaSir()` în exteriorul claselor.
>
> Astfel, evitați duplicarea aceleiași funcționalități.

Implementați și o funcție statică numită **`copiazaPaturi()`**, în zona `private` a clasei `Autorulota`.

Aceasta trebuie:

- să primească un vector de obiecte de tip `Pat` și numărul de elemente;
- să aloce dinamic un vector nou de obiecte;
- să copieze fiecare element din vectorul sursă;
- să returneze pointerul către vectorul nou alocat.

Dacă vectorul primit este `nullptr` sau numărul de elemente este mai mic sau egal cu `0`, funcția trebuie să returneze `nullptr`.

> [!IMPORTANT]
> Stabiliți singuri semnăturile celor două funcții.
>
> Alegeți tipurile parametrilor astfel încât datele sursă să nu poată fi modificate prin intermediul acestora.

---

#### Exercițiul 3 – Implementarea clasei `RezervorApa`

Implementați următoarele funcționalități pentru clasa `RezervorApa`:

- constructorul fără parametri;
- constructorul cu toți parametrii;
- getterii pentru toate atributele;
- setterul pentru cantitatea curentă de apă;
- setterul pentru atributul `estePentruApaPotabila`.

Metoda `setCantitateCurenta()` trebuie să permită modificarea cantității de apă doar dacă valoarea primită este cuprinsă între `0` și capacitatea maximă a rezervorului.

În cazul unei valori invalide, atributul nu va fi modificat.

În constructorul cu toți parametrii, considerați capacitatea negativă invalidă și inițializați-o cu `0`. Dacă valoarea cantității curente este invalidă, inițializați-o cu `0`.

**Exemplu de utilizare:**

```cpp
RezervorApa r1(100.0f, 75.0f, true);

cout << r1.getCapacitate() << endl;
cout << r1.getCantitateCurenta() << endl;
cout << r1.getEstePentruApaPotabila() << endl;

r1.setCantitateCurenta(50.0f);
r1.setCantitateCurenta(150.0f);
```

După executarea celor două apeluri ale setterului, rezervorul trebuie să conțină `50` de litri de apă.

Testați și următoarele operații:

```cpp
RezervorApa r2(r1);

RezervorApa r3;
r3 = r1;
```

**Întrebări:**

- Este necesară implementarea explicită a constructorului de copiere?
- Putem utiliza operatorul de asignare fără să îl supraîncărcăm?
- Este necesară implementarea explicită a destructorului?

---

#### Exercițiul 4 – Implementarea clasei `Pat`

Implementați pentru clasa `Pat`:

- constructorul fără parametri;
- constructorul cu toți parametrii;
- getterii pentru toate cele trei atribute;
- setterii pentru toate cele trei atribute.

Setterii pentru dimensiunile patului nu trebuie să accepte valori negative.

**Exemplu de utilizare:**

```cpp
Pat p1("Individual", 90.0f, 200.0f);
Pat p2("Dublu", 160.0f, 200.0f);

p1.setLatime(100.0f);
p2.setTip("Rabatabil");

cout << p1.getTip() << endl;
cout << p1.getLatime() << endl;
cout << p1.getLungime() << endl;
```

Testați constructorul de copiere și operatorul de asignare:

```cpp
Pat p3(p1);

Pat p4;
p4 = p2;

p1.setTip("Rabatabil");

cout << p1.getTip() << endl;
cout << p3.getTip() << endl;
```

Modificarea obiectului `p1` nu trebuie să afecteze obiectul `p3`.

**Întrebări:**

- Cine gestionează memoria utilizată intern de atributul de tip `string`?
- Care este diferența dintre un atribut de tip `string` și un atribut de tip `char*` care deține memorie alocată dinamic?
- De ce nu este necesară implementarea explicită a constructorului de copiere, a operatorului de asignare și a destructorului pentru clasa `Pat`?

> [!NOTE]
> Nu toate clasele necesită implementarea explicită a constructorului de copiere, a operatorului de asignare și a destructorului.
>
> Analizați tipurile atributelor înainte de a decide dacă funcționalitățile generate implicit de compilator sunt suficiente.

---

#### Exercițiul 5 – Implementarea claselor de bază

Implementați pentru clasele `VehiculRutier` și `SpatiuLocuibil`:

1. Constructorul fără parametri.
2. Constructorul cu toți parametrii.
3. Constructorul de copiere.
4. Operatorul de asignare.
5. Destructorul.

Utilizați funcția `copiazaSir()` pentru gestionarea atributelor de tip `char*`.

**Cerințe:**

- inițializați toate atributele în constructori;
- realizați copiere profundă pentru șirurile de caractere;
- verificați autoasignarea;
- realizați copia noilor date înainte de eliberarea memoriei vechi;
- returnați o referință la obiectul curent în operatorul de asignare;
- utilizați `delete[]` pentru eliberarea șirurilor alocate dinamic.

**Exemplu de utilizare:**

```cpp
VehiculRutier v1("Fiat", 4, 7.4f);
VehiculRutier v2(v1);

VehiculRutier v3;
v3 = v1;

SpatiuLocuibil s1("Diesel", 14.5, 5.8f);
SpatiuLocuibil s2(s1);

SpatiuLocuibil s3;
s3 = s1;
```

Testați și autoasignarea:

```cpp
v1 = v1;
s1 = s1;
```

Testați și situațiile în care atributele `marca` și `tipIncalzire` au valoarea `nullptr`.

> [!IMPORTANT]
> Fiecare obiect trebuie să dețină propria zonă de memorie pentru șirul de caractere pe care îl gestionează.
>
> Modificarea sau distrugerea unui obiect nu trebuie să afecteze obiectele obținute prin copiere.

---

#### Exercițiul 6 – Getterii și setterii claselor de bază

Implementați următoarele metode în clasa `VehiculRutier`:

- `getMarca()`;
- `getNumarLocuri()`;
- `getLungime()`;
- `setMarca()`;
- `setNumarLocuri()`;
- `setLungime()`.

Implementați următoarele metode în clasa `SpatiuLocuibil`:

- `getTipIncalzire()`;
- `getSuprafata()`;
- `getLungime()`;
- `setTipIncalzire()`;
- `setSuprafata()`;
- `setLungime()`.

**Precizări:**

- getterii nu trebuie să modifice obiectul curent;
- setterii pentru atributele de tip `char*` trebuie să realizeze copiere profundă;
- setterii pentru atributele numerice nu trebuie să accepte valori negative;
- în cazul valorilor numerice invalide, atributele nu vor fi modificate.

**Exemplu de utilizare:**

```cpp
VehiculRutier v1("Fiat", 4, 7.4f);

v1.setMarca("Mercedes-Benz");
v1.setNumarLocuri(6);
v1.setLungime(8.0f);

cout << v1.getMarca() << endl;
cout << v1.getNumarLocuri() << endl;
cout << v1.getLungime() << endl;
```

Testați și metodele clasei `SpatiuLocuibil`:

```cpp
SpatiuLocuibil s1("Diesel", 14.5, 5.8f);

s1.setTipIncalzire("Electric");
s1.setSuprafata(16.0);
s1.setLungime(6.2f);

cout << s1.getTipIncalzire() << endl;
cout << s1.getSuprafata() << endl;
cout << s1.getLungime() << endl;
```

> [!IMPORTANT]
> Getterii trebuie marcați cu `const` după lista parametrilor.
>
> Pentru getterii care returnează șiruri de caractere, alegeți un tip returnat care să nu permită modificarea directă a șirului deținut de obiect.
>
> Tratați corespunzător situațiile în care șirurile au valoarea `nullptr`, înainte de a le afișa.

> [!WARNING]
> Luați în considerare și următoarele apeluri:
>
> ```cpp
> v1.setMarca(v1.getMarca());
> s1.setTipIncalzire(s1.getTipIncalzire());
> ```
>
> Setterii trebuie să funcționeze corect și atunci când parametrul primit indică zona de memorie deținută deja de obiect.
>
> Nu eliberați memoria sursă înainte de a realiza copia.

---

#### Exercițiul 7 – Constructorii clasei `Autorulota`

Implementați constructorul fără parametri și constructorul cu toți parametrii pentru clasa `Autorulota`.

**Constructorul fără parametri**

Acesta trebuie:

1. Să apeleze constructorul fără parametri al clasei `VehiculRutier`.
2. Să apeleze constructorul fără parametri al clasei `SpatiuLocuibil`.
3. Să construiască obiectul membru `rezervor` folosind constructorul fără parametri.
4. Să inițializeze celelalte atribute cu valorile implicite prezentate anterior.

**Constructorul cu toți parametrii**

Acesta trebuie să primească:

- valorile atributelor clasei `VehiculRutier`;
- valorile atributelor clasei `SpatiuLocuibil`;
- modelul autorulotei;
- prețul autorulotei;
- un obiect de tip `RezervorApa`;
- numărul de paturi;
- vectorul de obiecte de tip `Pat`.

Utilizați lista de inițializare pentru apelarea constructorilor celor două clase de bază și pentru construirea obiectului membru `rezervor`.

Pentru atributul `model`, utilizați funcția `copiazaSir()`.

Pentru vectorul `paturi`, utilizați funcția `copiazaPaturi()`.

Dacă numărul de paturi este mai mic sau egal cu `0` ori vectorul primit este `nullptr`, inițializați `numarPaturi` cu `0` și `paturi` cu `nullptr`.

**Exemplu de utilizare:**

```cpp
RezervorApa rezervor(100.0f, 75.0f, true);

Pat paturi[] =
{
    Pat("Individual", 90.0f, 200.0f),
    Pat("Dublu", 160.0f, 200.0f),
    Pat("Rabatabil", 120.0f, 190.0f)
};

Autorulota a1(
    "Fiat", 4, 7.4f,
    "Diesel", 14.5, 5.8f,
    "Ducato Camper", 350000.0,
    rezervor,
    3, paturi
);

Autorulota a2;
```

**Întrebări:**

- În ce ordine sunt apelați constructorii celor două clase de bază?
- Când este construit obiectul membru `rezervor`?
- Ce constructor al clasei `RezervorApa` poate fi utilizat pentru inițializarea acestui atribut?
- Ce constructori sunt apelați atunci când se execută instrucțiunea `new Pat[3]`?
- Care este diferența dintre construirea obiectului `rezervor` și construirea elementelor vectorului `paturi`?

> [!IMPORTANT]
> Ordinea construirii claselor de bază este determinată de ordinea în care acestea apar în declarația moștenirii.
>
> După construirea claselor de bază, sunt inițializate atributele clasei derivate, în ordinea declarării lor.
>
> Abia ulterior este executat corpul constructorului clasei derivate.

---

#### Exercițiul 8 – Constructorul de copiere și operatorul de asignare

Implementați constructorul de copiere și supraîncărcați operatorul `=` pentru clasa `Autorulota`.

**Constructorul de copiere**

Acesta trebuie:

1. Să apeleze constructorul de copiere al clasei `VehiculRutier`.
2. Să apeleze constructorul de copiere al clasei `SpatiuLocuibil`.
3. Să inițializeze obiectul membru `rezervor` prin copiere.
4. Să realizeze o copie profundă a atributului `model`.
5. Să copieze atributul `pret`.
6. Să copieze numărul de paturi.
7. Să realizeze o copie profundă a vectorului de obiecte `Pat`, dacă acesta conține elemente.

**Operatorul de asignare**

Acesta trebuie:

1. Să verifice autoasignarea.
2. Să apeleze explicit operatorul de asignare al clasei `VehiculRutier`.
3. Să apeleze explicit operatorul de asignare al clasei `SpatiuLocuibil`.
4. Să copieze obiectul membru `rezervor` prin intermediul operatorului său de asignare.
5. Să copieze atributele proprii ale clasei.
6. Să gestioneze corect memoria asociată atributului `model`.
7. Să gestioneze corect memoria asociată vectorului `paturi`.
8. Să returneze o referință la obiectul curent.

**Exemplu de utilizare:**

```cpp
RezervorApa rezervor(120.0f, 80.0f, true);

Pat paturi[] =
{
    Pat("Individual", 90.0f, 200.0f),
    Pat("Dublu", 160.0f, 200.0f)
};

Autorulota a1(
    "Mercedes-Benz", 4, 8.0f,
    "Electric", 16.0, 6.2f,
    "Sprinter Camper", 420000.0,
    rezervor,
    2, paturi
);

Autorulota a2(a1);

Autorulota a3;
a3 = a1;

a3 = a3;
```

După executarea acestor instrucțiuni, cele trei obiecte trebuie să conțină aceleași valori, dar să gestioneze independent memoria alocată dinamic.

Testați și următoarea instrucțiune:

```cpp
a3 = Autorulota();
```

Obiectul `a3` trebuie să conțină valorile implicite, iar memoria asociată datelor anterioare trebuie să fie eliberată.

**Întrebări:**

- Care este diferența dintre apelarea constructorilor de copiere ai claselor de bază și apelarea operatorilor lor de asignare?
- Este necesară alocarea dinamică a memoriei pentru copierea atributului `rezervor`?
- De ce trebuie alocat un vector nou pentru copierea atributului `paturi`?
- Ce s-ar întâmpla dacă am copia doar adresa vectorului `paturi`?

> [!TIP]
> Utilizați operatorul de rezoluție a domeniului `::` pentru apelarea explicită a operatorilor de asignare ai claselor de bază.
>
> Fiecare clasă trebuie să gestioneze propriile atribute, fără a duplica funcționalitățile deja implementate în celelalte clase.

---

#### Exercițiul 9 – Destructorul clasei `Autorulota`

Implementați destructorul clasei `Autorulota`.

Acesta trebuie să elibereze:

- memoria alocată dinamic pentru atributul `model`;
- memoria alocată dinamic pentru vectorul `paturi`.

Nu apelați manual destructorii celor două clase de bază și nici destructorul obiectului membru `rezervor`.

Nu apelați manual nici destructorii elementelor vectorului `paturi`.

**Exemplu de utilizare:**

```cpp
{
    RezervorApa rezervor(100.0f, 50.0f, true);

    Pat paturi[] =
    {
        Pat("Dublu", 160.0f, 200.0f)
    };

    Autorulota a1(
        "Fiat", 2, 6.0f,
        "Gaz", 10.5, 4.5f,
        "Camper Compact", 250000.0,
        rezervor,
        1, paturi
    );
}

// Obiectele sunt distruse la iesirea din bloc.
```

**Întrebări:**

- În ce ordine sunt apelați destructorii pentru obiectul `a1`?
- Când este distrus obiectul membru `rezervor`?
- Ce se întâmplă cu elementele vectorului `paturi` atunci când este utilizat operatorul `delete[]`?
- De ce nu eliberăm în destructorul clasei `Autorulota` memoria asociată atributelor `marca` și `tipIncalzire`?

> [!IMPORTANT]
> Fiecare clasă trebuie să elibereze memoria pe care o deține.
>
> Obiectele membre și subobiectele corespunzătoare claselor de bază sunt distruse automat. Nu este necesară apelarea explicită a destructorilor acestora.

---

#### Exercițiul 10 – Supraîncărcarea operatorului de afișare

Supraîncărcați operatorul `<<` pentru toate cele cinci clase.

Pentru clasele `VehiculRutier`, `SpatiuLocuibil` și `Autorulota`, implementați operatorul de afișare ca funcție `friend`.

Pentru clasele `RezervorApa` și `Pat`, implementați operatorul de afișare în exteriorul claselor, fără a-l declara `friend`.

Pentru accesarea atributelor acestor două clase utilizați getterii implementați anterior.

**Cerințe pentru operatorul clasei `Autorulota`:**

1. Reutilizați operatorul de afișare al clasei `VehiculRutier`.
2. Reutilizați operatorul de afișare al clasei `SpatiuLocuibil`.
3. Afișați modelul și prețul autorulotei.
4. Afișați obiectul membru `rezervor`, folosind operatorul `<<` al clasei `RezervorApa`.
5. Afișați numărul de paturi.
6. Parcurgeți vectorul `paturi` și afișați fiecare obiect folosind operatorul `<<` al clasei `Pat`.
7. Tratați situațiile în care pointerii au valoarea `nullptr`.

**Exemplu de utilizare:**

```cpp
RezervorApa rezervor(100.0f, 75.0f, true);

Pat paturi[] =
{
    Pat("Individual", 90.0f, 200.0f),
    Pat("Dublu", 160.0f, 200.0f)
};

Autorulota a1(
    "Fiat", 4, 7.4f,
    "Diesel", 14.5, 5.8f,
    "Ducato Camper", 350000.0,
    rezervor,
    2, paturi
);

cout << a1 << endl;
```

**Exemplu orientativ de afișare:**

```text
Caracteristici vehicul rutier:
Marca: Fiat
Numar locuri: 4
Lungime vehicul: 7.4 m

Caracteristici spatiu locuibil:
Tip incalzire: Diesel
Suprafata: 14.5 mp
Lungime interioara: 5.8 m

Caracteristici autorulota:
Model: Ducato Camper
Pret: 350000 lei

Rezervor apa:
Capacitate: 100 litri
Cantitate curenta: 75 litri
Destinat apei potabile: Da

Numar paturi: 2

Patul 1:
Tip: Individual
Latime: 90 cm
Lungime: 200 cm

Patul 2:
Tip: Dublu
Latime: 160 cm
Lungime: 200 cm
```

Modul de afișare este la alegerea voastră, cu condiția ca toate informațiile să fie afișate corect și ușor de urmărit.

**Întrebări:**

- De ce putem implementa operatorul `<<` fără să îl declarăm `friend` pentru clasele `RezervorApa` și `Pat`?
- Cum putem reutiliza operatorii de afișare ai celor două clase de bază?
- De ce trebuie să afișăm fiecare element al vectorului și nu doar adresa acestuia?

> [!IMPORTANT]
> Nu duplicați în operatorul de afișare al clasei derivate instrucțiunile deja implementate în operatorii celorlalte clase.
>
> Nu utilizați direct `cout` în interiorul operatorilor de afișare. Folosiți fluxul de ieșire primit ca parametru și returnați o referință la acesta.

---

### 6. Exerciții de dificultate medie – 6 exerciții

#### Exercițiul 11 – Apelarea getterilor și setterilor moșteniți

Folosind un obiect de tip `Autorulota`, testați metodele publice implementate în cele două clase de bază.

**Cerințe:**

1. Construiți un obiect de tip `Autorulota`.
2. Apelați direct getterii moșteniți din clasa `VehiculRutier`.
3. Apelați direct getterii moșteniți din clasa `SpatiuLocuibil`.
4. Modificați atributele celor două clase de bază folosind setterii corespunzători.
5. Afișați obiectul după efectuarea modificărilor.

**Exemplu de utilizare:**

```cpp
Autorulota a1;

// Metode mostenite din clasa VehiculRutier.

a1.setMarca("Fiat");
a1.setNumarLocuri(4);

// Metode mostenite din clasa SpatiuLocuibil.

a1.setTipIncalzire("Diesel");
a1.setSuprafata(14.5);

cout << a1.getMarca() << endl;
cout << a1.getNumarLocuri() << endl;

cout << a1.getTipIncalzire() << endl;
cout << a1.getSuprafata() << endl;

cout << a1 << endl;
```

Observați că metodele apelate nu au fost implementate în clasa `Autorulota`.

Cu toate acestea, ele pot fi utilizate direct prin intermediul unui obiect al clasei derivate.

Încercați să executați temporar și următoarele instrucțiuni:

```cpp
// a1.marca = nullptr;
// a1.suprafata = 20.0;
```

Observați mesajele generate de compilator și explicați de ce instrucțiunile respective nu sunt permise.

Păstrați aceste instrucțiuni sub formă de comentarii în varianta finală a programului.

**Întrebări:**

- De ce putem apela metodele publice ale ambelor clase de bază printr-un obiect de tip `Autorulota`?
- De ce nu putem accesa direct atributele private?
- Este necesară redefinirea getterilor și setterilor în clasa derivată?
- Ce s-ar schimba dacă moștenirea ar fi privată în loc de publică?
- Ar putea metodele clasei derivate să acceseze direct atributele claselor de bază dacă acestea ar fi declarate în zona `protected`?
- Ar putea fi accesate aceste atribute direct din funcția `main()` dacă ar fi declarate `protected`?

> [!NOTE]
> Moștenirea publică permite reutilizarea interfeței publice a claselor de bază.
>
> Faptul că o clasă derivată moștenește o clasă de bază nu înseamnă că aceasta poate accesa direct atributele private ale clasei respective.

---

#### Exercițiul 12 – Rezolvarea ambiguităților în contextul moștenirii multiple

Ambele clase de bază conțin metodele `getLungime()` și `setLungime()`.

În clasa `VehiculRutier`, aceste metode sunt utilizate pentru accesarea și modificarea lungimii totale a vehiculului.

În clasa `SpatiuLocuibil`, metodele sunt utilizate pentru accesarea și modificarea lungimii interioare a spațiului locuibil.

Analizați următoarea secvență de cod:

```cpp
Autorulota a1;

// a1.setLungime(7.4f);
// cout << a1.getLungime() << endl;
```

Încercați temporar să decomentați instrucțiunile și observați mesajele generate de compilator.

**Cerințe:**

1. Explicați de ce apelurile sunt ambigue.
2. Identificați o modalitate prin care putem specifica explicit clasa de bază din care dorim să apelăm metoda.
3. Modificați independent lungimea vehiculului și lungimea spațiului locuibil.
4. Afișați separat cele două valori.

**Exemplu de utilizare:**

```cpp
a1.VehiculRutier::setLungime(7.4f);
a1.SpatiuLocuibil::setLungime(5.8f);

cout << "Lungime vehicul: "
     << a1.VehiculRutier::getLungime() << endl;

cout << "Lungime spatiu locuibil: "
     << a1.SpatiuLocuibil::getLungime() << endl;
```

**Rezultat așteptat:**

```text
Lungime vehicul: 7.4
Lungime spatiu locuibil: 5.8
```

**Întrebări:**

- Câte atribute numite `lungime` există în cele două subobiecte corespunzătoare claselor de bază?
- De ce compilatorul nu poate decide singur ce metodă `getLungime()` să apeleze?
- Ce rol are operatorul de rezoluție a domeniului `::`?
- Modificarea lungimii vehiculului afectează automat lungimea spațiului locuibil?
- Atributul `lungime` al clasei `Pat` contribuie la ambiguitatea apelului `a1.getLungime()`? Justificați răspunsul.

> [!IMPORTANT]
> Nu redenumiți metodele `getLungime()` și `setLungime()` pentru a elimina ambiguitatea.
>
> Scopul exercițiului este să înțelegeți cum poate fi rezolvată o astfel de situație în contextul moștenirii multiple.

---

#### Exercițiul 13 – Getterii și setterii clasei `Autorulota`

Extindeți clasa `Autorulota` prin implementarea următoarelor metode:

- `getModel()`;
- `getPret()`;
- `getRezervor()`;
- `getNumarPaturi()`;
- `setModel()`;
- `setPret()`;
- `setRezervor()`;
- `setPaturi()`;
- `setPat()`.

Metoda `setModel()` trebuie să realizeze copiere profundă pentru șirul de caractere primit.

Metoda `setPret()` trebuie să permită modificarea prețului doar dacă valoarea primită este mai mare sau egală cu `0`.

**Metodele `getRezervor()` și `setRezervor()`**

Getterul trebuie să permită consultarea obiectului membru `rezervor`, fără a permite modificarea acestuia prin rezultatul returnat.

Setterul trebuie să permită înlocuirea rezervorului existent cu un alt obiect de tip `RezervorApa`.

**Exemplu de utilizare:**

```cpp
Autorulota a1;

RezervorApa r1(120.0f, 90.0f, true);

a1.setRezervor(r1);

cout << a1.getRezervor() << endl;
cout << a1.getRezervor().getCapacitate() << endl;
cout << a1.getRezervor().getCantitateCurenta() << endl;
```

Modificați ulterior obiectul `r1`:

```cpp
r1.setCantitateCurenta(30.0f);

cout << r1 << endl;
cout << a1.getRezervor() << endl;
```

Rezervorul deținut de autorulotă trebuie să păstreze cantitatea de `90` de litri.

**Metoda `setPaturi()`**

Aceasta trebuie să primească numărul de paturi și un vector de obiecte de tip `Pat`.

Metoda trebuie:

1. Să realizeze o copie profundă a noului vector.
2. Să elibereze memoria asociată vectorului vechi.
3. Să actualizeze pointerul `paturi`.
4. Să actualizeze atributul `numarPaturi`.

Dacă vectorul primit este `nullptr` sau numărul de paturi este mai mic sau egal cu `0`, eliminați paturile existente și inițializați corespunzător cele două atribute.

**Exemplu de utilizare:**

```cpp
Pat paturiNoi[] =
{
    Pat("Individual", 90.0f, 200.0f),
    Pat("Dublu", 160.0f, 200.0f),
    Pat("Rabatabil", 120.0f, 190.0f)
};

a1.setPaturi(3, paturiNoi);

cout << a1.getNumarPaturi() << endl;
cout << a1 << endl;
```

Testați și eliminarea tuturor paturilor:

```cpp
a1.setPaturi(0, nullptr);

cout << a1.getNumarPaturi() << endl;
```

**Metoda `setPat()`**

Aceasta trebuie să permită înlocuirea unui singur pat din vector.

Metoda va primi:

- indexul elementului care trebuie modificat;
- un obiect de tip `Pat`, care reprezintă noul pat.

Verificați dacă vectorul există și dacă indexul primit este valid înainte de efectuarea operației.

În cazul unui index invalid, obiectul nu va fi modificat.

**Exemplu de utilizare:**

```cpp
a1.setPaturi(3, paturiNoi);

a1.setPat(0, Pat("Dublu", 180.0f, 210.0f));

cout << a1 << endl;

// Apeluri cu indecsi invalizi.

a1.setPat(-1, Pat("Individual", 90.0f, 200.0f));
a1.setPat(10, Pat("Individual", 90.0f, 200.0f));
```

> [!TIP]
> Pentru înlocuirea unui singur pat nu este necesară realocarea întregului vector.
>
> Gândiți-vă cum puteți utiliza operatorul de asignare disponibil pentru obiectele de tip `Pat`.

---

#### Exercițiul 14 – Verificarea independenței obiectelor copiate

Construiți un obiect de tip `Autorulota`, apoi creați alte două obiecte pornind de la acesta:

- unul folosind constructorul de copiere;
- unul folosind operatorul de asignare.

Modificați ulterior atributele moștenite și atributele proprii ale obiectului inițial.

**Exemplu orientativ:**

```cpp
RezervorApa rezervor(100.0f, 75.0f, true);

Pat paturi[] =
{
    Pat("Individual", 90.0f, 200.0f),
    Pat("Dublu", 160.0f, 200.0f)
};

Autorulota a1(
    "Fiat", 4, 7.4f,
    "Diesel", 14.5, 5.8f,
    "Ducato Camper", 350000.0,
    rezervor,
    2, paturi
);

Autorulota a2(a1);

Autorulota a3;
a3 = a1;

// Modificarea atributelor mostenite din VehiculRutier.

a1.setMarca("Mercedes-Benz");
a1.setNumarLocuri(6);
a1.VehiculRutier::setLungime(8.0f);

// Modificarea atributelor mostenite din SpatiuLocuibil.

a1.setTipIncalzire("Electric");
a1.setSuprafata(16.0);
a1.SpatiuLocuibil::setLungime(6.2f);

// Modificarea atributelor proprii.

a1.setModel("Sprinter Camper");
a1.setPret(420000.0);

// Modificarea obiectului membru.

a1.setRezervor(RezervorApa(150.0f, 100.0f, true));

// Modificarea unui element din vector.

a1.setPat(0, Pat("Dublu", 180.0f, 210.0f));

cout << a1 << endl;
cout << a2 << endl;
cout << a3 << endl;
```

**Rezultat așteptat:**

Obiectele `a2` și `a3` trebuie să păstreze toate valorile inițiale, inclusiv:

- marca vehiculului;
- numărul de locuri;
- lungimea vehiculului;
- tipul de încălzire;
- suprafața spațiului locuibil;
- lungimea spațiului locuibil;
- modelul și prețul;
- caracteristicile rezervorului de apă;
- caracteristicile tuturor paturilor.

Testați și modificarea obiectelor care au fost transmise inițial constructorului:

```cpp
rezervor.setCantitateCurenta(20.0f);
paturi[0].setTip("Rabatabil");

cout << rezervor << endl;
cout << paturi[0] << endl;

cout << a2 << endl;
cout << a3 << endl;
```

Modificarea acestor obiecte nu trebuie să afecteze obiectele de tip `Autorulota`.

La final, înlocuiți conținutul obiectului inițial:

```cpp
a1 = Autorulota();

cout << a1 << endl;
cout << a2 << endl;
cout << a3 << endl;
```

Verificați dacă obiectele `a2` și `a3` își păstrează în continuare toate valorile.

> [!WARNING]
> Nu este suficient ca programul să afișeze corect datele imediat după copiere.
>
> Asigurați-vă că obiectele obținute prin constructorul de copiere și operatorul de asignare gestionează independent memoria, inclusiv memoria asociată atributelor moștenite.

---

#### Exercițiul 15 – Upcasting și object slicing în contextul moștenirii multiple

Construiți un obiect de tip `Autorulota` și testați conversia implicită către fiecare dintre cele două clase de bază.

**Upcasting prin referință**

Declarați două referințe către același obiect, fiecare având tipul uneia dintre clasele de bază.

```cpp
Autorulota a1;

a1.setMarca("Fiat");
a1.setNumarLocuri(4);
a1.setTipIncalzire("Diesel");
a1.setSuprafata(14.5);

VehiculRutier& v = a1;
SpatiuLocuibil& s = a1;

cout << v << endl;
cout << s << endl;
```

Apelați getterii și setterii prin intermediul referințelor:

```cpp
v.setNumarLocuri(6);
s.setSuprafata(16.0);

cout << v.getNumarLocuri() << endl;
cout << s.getSuprafata() << endl;

cout << a1 << endl;
```

Observați dacă modificările efectuate prin intermediul referințelor se regăsesc și în obiectul `a1`.

**Upcasting prin pointer**

Declarați doi pointeri către același obiect:

```cpp
VehiculRutier* pv = &a1;
SpatiuLocuibil* ps = &a1;

cout << *pv << endl;
cout << *ps << endl;
```

Apelați metodele publice corespunzătoare fiecărei clase de bază:

```cpp
pv->setMarca("Mercedes-Benz");
ps->setTipIncalzire("Electric");

cout << pv->getMarca() << endl;
cout << ps->getTipIncalzire() << endl;

cout << a1 << endl;
```

Afișați și adresele de memorie:

```cpp
cout << "Adresa obiectului Autorulota: " << &a1 << endl;
cout << "Adresa subobiectului VehiculRutier: " << pv << endl;
cout << "Adresa subobiectului SpatiuLocuibil: " << ps << endl;
```

Comparați adresele afișate și explicați rezultatul.

Încercați temporar și următoarele apeluri:

```cpp
// pv->getTipIncalzire();
// ps->getMarca();
// pv->getNumarPaturi();
// ps->getRezervor();
```

Explicați de ce aceste apeluri nu sunt permise, deși ambii pointeri provin dintr-un obiect de tip `Autorulota`.

**Object slicing**

Construiți două obiecte noi, pornind de la obiectul `a1`:

```cpp
VehiculRutier v2 = a1;
SpatiuLocuibil s2 = a1;

cout << v2 << endl;
cout << s2 << endl;
```

Modificați ulterior obiectul `a1`:

```cpp
a1.setMarca("Ford");
a1.setTipIncalzire("Gaz");

cout << v2 << endl;
cout << s2 << endl;

cout << a1 << endl;
```

Observați diferențele dintre obiectele obținute prin copiere și referințele declarate anterior.

Testați și asignarea către obiecte ale claselor de bază:

```cpp
VehiculRutier v3;
SpatiuLocuibil s3;

v3 = a1;
s3 = a1;

cout << v3 << endl;
cout << s3 << endl;
```

**Întrebări:**

- Se creează un obiect nou atunci când realizăm upcasting prin referință?
- Se creează un obiect nou atunci când realizăm upcasting prin pointer?
- De ce modificările efectuate prin intermediul pointerilor și referințelor afectează obiectul inițial?
- De ce pointerii către cele două subobiecte pot avea adrese diferite?
- Ce atribute sunt copiate în obiectul `v2`?
- Ce atribute sunt copiate în obiectul `s2`?
- Ce se întâmplă cu atributul `rezervor` și cu vectorul `paturi` în cazul fenomenului de object slicing?
- De ce operatorii de afișare sunt aleși în funcție de tipul static al expresiei?

> [!NOTE]
> Upcasting-ul prin pointer sau referință nu presupune copierea obiectului.
>
> În schimb, atunci când construim un obiect separat al unei clase de bază pornind de la un obiect derivat, este copiată doar partea corespunzătoare clasei de bază.
>
> Acest fenomen poartă denumirea de **object slicing**.

> [!WARNING]
> Pointerii `pv` și `ps` nu dețin memoria obiectului `a1`, motiv pentru care nu trebuie să utilizați operatorul `delete` asupra lor.
>
> Destructorii claselor de bază nu sunt virtuali în cadrul acestor exerciții. Distrugerea obiectelor derivate prin pointeri la clasele de bază va fi abordată ulterior, la studiul polimorfismului.

---

#### Exercițiul 16 – Analiza ordinii constructorilor și destructorilor

Adăugați temporar mesaje de diagnostic în constructorii și destructorii celor cinci clase.

De exemplu:

```cpp
cout << "Constructor VehiculRutier\n";
```

Pentru destructor, utilizați un mesaj corespunzător:

```cpp
cout << "Destructor VehiculRutier\n";
```

Pentru clasele `RezervorApa` și `Pat`, puteți adăuga temporar destructori care afișează mesaje de diagnostic, fără să efectueze dezalocări manuale.

**Cerințe:**

1. Construiți un obiect de tip `Autorulota` folosind constructorul fără parametri.
2. Construiți un obiect de tip `Autorulota` folosind constructorul cu toți parametrii.
3. Construiți un obiect de tip `Autorulota` folosind constructorul de copiere.
4. Creați un bloc local în care construiți un obiect de tip `Autorulota` care conține mai multe paturi.
5. Observați ordinea apelării constructorilor.
6. Observați ordinea apelării destructorilor la ieșirea din blocul local.
7. Modificați temporar ordinea constructorilor claselor de bază în lista de inițializare, fără să modificați declarația moștenirii.
8. Verificați dacă ordinea efectivă a construirii claselor de bază se modifică.

**Exemplu orientativ:**

```cpp
int main()
{
    Autorulota a1;

    {
        RezervorApa rezervor(100.0f, 80.0f, true);

        Pat paturi[] =
        {
            Pat("Individual", 90.0f, 200.0f),
            Pat("Dublu", 160.0f, 200.0f)
        };

        Autorulota a2(
            "Fiat", 4, 7.4f,
            "Diesel", 14.5, 5.8f,
            "Ducato Camper", 350000.0,
            rezervor,
            2, paturi
        );

        Autorulota a3(a2);
    }

    cout << "Final main\n";

    return 0;
}
```

**Întrebări:**

- Care dintre cele două clase de bază este construită prima?
- Când este construit obiectul membru `rezervor`?
- Când sunt construite obiectele din vectorul alocat dinamic?
- Ce diferențe apar între obiectele construite direct și cele alocate dinamic?
- Ce se întâmplă cu obiectele membre dacă nu sunt menționate explicit în lista de inițializare?
- De ce destructorii claselor de bază sunt apelați în ordinea inversă construirii acestora?
- În ce moment sunt distruse elementele vectorului `paturi`?
- Este necesară utilizarea operatorului `delete` pentru obiectul membru `rezervor`?

> [!TIP]
> Încercați să anticipați ordinea mesajelor înainte de a executa programul.
>
> Comparați apoi rezultatul estimat cu mesajele afișate în consolă.
>
> Acordați atenție diferenței dintre construirea claselor de bază, construirea obiectelor membre și construirea obiectelor prin alocare dinamică.

După finalizarea exercițiului, eliminați mesajele și destructorii introduși exclusiv în scop de diagnostic.

---

### 7. Verificarea exercițiilor în `main()`

Pentru fiecare funcționalitate implementată:

1. Construiți obiecte folosind constructorii disponibili.
2. Testați individual fiecare dintre cele cinci clase.
3. Verificați constructorii de copiere și operatorii de asignare.
4. Testați autoasignarea.
5. Afișați obiectele folosind operatorul `<<`.
6. Apelați getterii și setterii ambelor clase de bază prin intermediul unui obiect de tip `Autorulota`.
7. Verificați rezolvarea ambiguităților prin operatorul `::`.
8. Testați înlocuirea rezervorului de apă.
9. Testați modificarea unui singur pat și înlocuirea întregului vector.
10. Verificați situațiile în care vectorul nu conține elemente.
11. Testați situațiile în care pointerii de tip `char*` au valoarea `nullptr`.
12. Verificați independența obiectelor obținute prin copiere.
13. Testați conversia către fiecare clasă de bază prin pointeri și referințe.
14. Comparați upcasting-ul cu fenomenul de object slicing.
15. Observați ordinea apelării constructorilor și destructorilor.

> [!IMPORTANT]
> Nu este necesară citirea datelor de la tastatură. Puteți inițializa valorile direct în funcția `main()`, folosind exemplele oferite.
>
> Nu păstrați în program instrucțiuni care generează erori de compilare. Acestea pot fi păstrate sub formă de comentarii, împreună cu explicațiile corespunzătoare.

---

### 8. Recomandări pentru rezolvare

1. Implementați mai întâi clasele independente `RezervorApa` și `Pat`.
2. Continuați cu implementarea claselor de bază `VehiculRutier` și `SpatiuLocuibil`.
3. Implementați clasa `Autorulota` după ce celelalte patru clase funcționează corect.
4. Păstrați atributele claselor în zona `private`.
5. Utilizați metodele publice pentru accesarea și modificarea atributelor.
6. Folosiți referințe constante pentru obiectele primite ca parametri atunci când acestea nu trebuie modificate.
7. Reutilizați funcțiile auxiliare pentru gestionarea memoriei.
8. Realizați copii profunde pentru pointerii care dețin memorie alocată dinamic.
9. Verificați autoasignarea înainte de modificarea obiectului curent.
10. Nu eliberați memoria sursă înainte de a realiza copia.
11. Păstrați consistența dintre numărul de elemente și pointerul către vector.
12. Reutilizați constructorii, operatorii de asignare și operatorii de afișare ai claselor de bază.
13. Nu apelați manual destructorii obiectelor membre sau ai claselor de bază.
14. Verificați dacă toate zonele de memorie alocate dinamic sunt eliberate corect.

> [!WARNING]
> Nu utilizați `std::vector`, `std::array`, smart pointers sau alte mecanisme care ar înlocui gestionarea manuală a memoriei pentru atributele prezentate în cerință.
>
> Utilizarea tipului `string` este permisă pentru atributul `tip` al clasei `Pat`.

> [!NOTE]
> Nu este necesară utilizarea metodelor virtuale, a claselor abstracte, a moștenirii virtuale, a polimorfismului dinamic sau a mecanismelor de tratare a excepțiilor.
>
> Toate exercițiile pot fi rezolvate folosind noțiunile discutate până în cadrul seminarului 9.

---

### 9. Observații finale

Exercițiile **1–10** urmăresc construirea și implementarea unei ierarhii bazate pe moștenire multiplă și compoziție.

Exercițiile **11–16** urmăresc utilizarea acestei ierarhii și aprofundarea unor particularități ale limbajului C++, precum accesarea metodelor moștenite, rezolvarea ambiguităților, copierea profundă, upcasting-ul, object slicing-ul și ordinea apelării constructorilor și destructorilor.

Acordați o atenție deosebită diferențelor dintre următoarele relații:

- **IS-A** – o clasă derivată reprezintă o specializare a unei clase de bază;
- **HAS-A** – o clasă conține un obiect al altei clase;
- **HAS-MANY** – o clasă conține o colecție de obiecte ale altei clase.

Încercați să înțelegeți de ce fiecare dintre aceste relații necesită o abordare diferită în implementarea constructorilor, operatorilor de asignare și destructorilor.

> [!TIP]
> Nu introduceți relații de moștenire doar pentru a reutiliza atribute sau metode.
>
> Analizați mai întâi semnificația claselor și relațiile care există între obiectele reprezentate.
>
> O relație de moștenire trebuie să fie justificată prin natura obiectelor, nu doar prin asemănarea atributelor acestora.

**Obiectivul principal este să înțelegeți cum putem combina moștenirea multiplă și compoziția pentru a construi clase mai complexe, reutilizând funcționalitățile deja implementate și gestionând corect resursele fiecărui obiect.**

**Exercițiile sunt opționale, nu se punctează și nu influențează nota finală.**
