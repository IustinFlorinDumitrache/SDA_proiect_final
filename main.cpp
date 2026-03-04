#include <iostream>
#include <string>
#include <cstring>

using namespace std;

//structuri:

//pentru lista simplu inlantuita:

struct nod {
    int val;
    nod *urm;
};

//pentru lista circulara
struct nod_circular {
    int val;
    nod_circular *urm;
};


//functii pentru lista simplu inlantuita:

void adauga(nod *&prim , int x)
{
    nod * a = new nod;
    a -> val = x;
    a -> urm = NULL;

    if(prim == NULL) {
        prim = a;
    }
    else {
        nod * t = prim;
        while(t -> urm != NULL)
            t = t -> urm;
        t -> urm = a;
    }
}

void afisare(nod *prim)
{
    nod *p = prim;
    cout << "\nLista: [";
    while(p != NULL)
    {
        if (p->urm != NULL) {
            cout << p->val << ", ";
            p = p->urm;
        }
        else {
            cout << p->val << "";
            p = p->urm;
        }
    }
    cout << "]\n";
}

nod* interclaseaza_doua_liste(nod* l1, nod* l2) {
    if (l1 == NULL) return l2;
    if (l2 == NULL) return l1;

    nod* rezultat = NULL;

    if (l1 -> val <= l2 -> val) {
        rezultat = l1;
        rezultat -> urm = interclaseaza_doua_liste(l1 -> urm, l2);
    } else {
        rezultat = l2;
        rezultat -> urm = interclaseaza_doua_liste(l1, l2 -> urm);
    }
    return rezultat;
}

nod* inteclaseaza_n_liste(nod** vect_liste, int nr_liste) {
    nod* lista_interclasata = vect_liste[0];
    for (int i = 1; i < nr_liste; i++) {
        lista_interclasata = interclaseaza_doua_liste(lista_interclasata, vect_liste[i]);
    }
    return lista_interclasata;
}

//functii lista circulara
void adauga_circular(nod_circular *&cap, int x) {
    nod_circular *nou = new nod_circular;
    nou->val = x;

    if (cap == NULL) {
        cap = nou;
        nou->urm = cap; // Se pointează pe el însuși
    } else {
        nod_circular *temp = cap;
        // Mergem până la ultimul nod (cel care pointează la cap)
        while (temp->urm != cap) {
            temp = temp->urm;
        }
        temp->urm = nou;
        nou->urm = cap; // Închidem cercul
    }
}

void afisare_circulara(nod_circular *cap) {
    if (cap == NULL) {
        cout << "Lista este goala." << endl;
        return;
    }
    nod_circular *temp = cap;
    cout << "Lista circulara: ";
    do {
        cout << temp->val << " -> ";
        temp = temp->urm;
    } while (temp != cap); // Ne oprim când am ajuns iar la început
    cout << "(inapoi la " << cap->val << ")" << endl;
}

void modifica_circular(nod_circular *cap, int val_veche, int val_noua) {
    if (cap == NULL) return;
    nod_circular *temp = cap;
    bool gasit = false;
    do {
        if (temp->val == val_veche) {
            temp->val = val_noua;
            gasit = true;
        }
        temp = temp->urm;
    } while (temp != cap);

    if (!gasit) cout << "Valoarea " << val_veche << " nu a fost gasita." << endl;
}



void sterge_circular(nod_circular *&cap, int x) {
    if (cap == NULL) return;

    nod_circular *curent = cap;
    nod_circular *precedent = NULL;

    // Căutăm nodul și reținem precedentul
    do {
        if (curent->val == x) break;
        precedent = curent;
        curent = curent->urm;
    } while (curent != cap);

    // Dacă am găsit valoarea
    if (curent->val == x) {
        // Cazul 1: Singurul nod din listă
        if (curent->urm == cap && precedent == NULL) {
            delete curent;
            cap = NULL;
        }
        // Cazul 2: Ștergem capul (dar mai sunt și alte noduri)
        else if (curent == cap) {
            nod_circular *ultim = cap;
            while (ultim->urm != cap) ultim = ultim->urm; // Căutăm ultimul nod
            cap = cap->urm;
            ultim->urm = cap; // Ultimul pointează la noul cap
            delete curent;
        }
        // Cazul 3: Ștergem un nod din mijloc sau final
        else {
            precedent->urm = curent->urm;
            delete curent;
        }
    }
}

//pentru intersectii de mulitimi folosind liste dinamice simplu inlantuite

bool exista(nod* cap, int x) {
    nod* temp = cap;
    while (temp != NULL) {
        if (temp->val == x) return true;
        temp = temp->urm;
    }
    return false;
}

nod* intersectie(nod* cap1, nod* cap2) {
    nod* rezultat = NULL;
    nod* temp1 = cap1;

    while (temp1 != NULL) {
        // Daca elementul din prima lista exista si in a doua
        if (exista(cap2, temp1->val)) {
            // Si daca nu l-am adaugat deja in rezultat (pentru siguranta)
            if (!exista(rezultat, temp1->val)) {
                adauga(rezultat, temp1->val);
            }
        }
        temp1 = temp1->urm;
    }
    return rezultat;
}

nod* reuniune(nod* cap1, nod* cap2) {
    nod* rezultat = NULL;
    nod* temp1 = cap1;
    nod* temp2 = cap2;

    // Adaugam toate elementele din prima lista
    while (temp1 != NULL) {
        if (!exista(rezultat, temp1->val)) {
            adauga(rezultat, temp1->val);
        }
        temp1 = temp1->urm;
    }

    // Adaugam elementele din a doua lista doar daca nu sunt deja in rezultat
    while (temp2 != NULL) {
        if (!exista(rezultat, temp2->val)) {
            adauga(rezultat, temp2->val);
        }
        temp2 = temp2->urm;
    }
    return rezultat;
}



// abori


struct nod_arbore {
    int val;
    nod_arbore *st, *dr;
};

// Functie ajutatoare pentru a crea un nod nou
nod_arbore* creare_nod(int x) {
    nod_arbore* nou = new nod_arbore;
    nou->val = x;
    nou->st = nou->dr = NULL;
    return nou;
}


// INSERARE
nod_arbore* inserare(nod_arbore* radacina, int x) {
    if (radacina == NULL) return creare_nod(x);

    if (x < radacina->val)
        radacina->st = inserare(radacina->st, x);
    else if (x > radacina->val)
        radacina->dr = inserare(radacina->dr, x);

    return radacina;
}

// GĂSIRE NOD MINIM (util pentru stergere)
nod_arbore* nod_minim(nod_arbore* nod) {
    nod_arbore* curent = nod;
    while (curent && curent->st != NULL)
        curent = curent->st;
    return curent;
}

// ȘTERGERE
nod_arbore* stergere(nod_arbore* radacina, int x) {
    if (radacina == NULL) return radacina;

    if (x < radacina->val)
        radacina->st = stergere(radacina->st, x);
    else if (x > radacina->val)
        radacina->dr = stergere(radacina->dr, x);
    else {
        // Nod cu un singur fiu sau fara fii
        if (radacina->st == NULL) {
            nod_arbore* temp = radacina->dr;
            delete radacina;
            return temp;
        } else if (radacina->dr == NULL) {
            nod_arbore* temp = radacina->st;
            delete radacina;
            return temp;
        }
        // Nod cu doi fii: luam succesorul (cel mai mic din dreapta)
        nod_arbore* temp = nod_minim(radacina->dr);
        radacina->val = temp->val;
        radacina->dr = stergere(radacina->dr, temp->val);
    }
    return radacina;
}

// MODIFICARE (Stergere + Reinserare pentru a pastra proprietatea ABC)
nod_arbore* modificare(nod_arbore* radacina, int val_veche, int val_noua) {
    radacina = stergere(radacina, val_veche);
    radacina = inserare(radacina, val_noua);
    return radacina;
}



// INORDINE (Stanga - Radacina - Dreapta) -> Afiseaza numerele sortate crescator
void inordine(nod_arbore* radacina) {
    if (radacina != NULL) {
        inordine(radacina->st);
        cout << radacina->val << " ";
        inordine(radacina->dr);
    }
}

// PREORDINE (Radacina - Stanga - Dreapta)
void preordine(nod_arbore* radacina) {
    if (radacina != NULL) {
        cout << radacina->val << " ";
        preordine(radacina->st);
        preordine(radacina->dr);
    }
}

// POSTORDINE (Stanga - Dreapta - Radacina)
void postordine(nod_arbore* radacina) {
    if (radacina != NULL) {
        postordine(radacina->st);
        postordine(radacina->dr);
        cout << radacina->val << " ";
    }
}



void ordonare_sir_de_caractere(char* sir, int dim)
{
    if (sir == nullptr || dim <= 0) return; // verificam daca sirulm dat nu este null sau daca dim transmisa nu este <= 0
    //counting sort
    int frecventa[256] = {0}; // init vectorul de frecventa cu 256 "0" - uri pentru toate caracterele ascii
    for (int i = 0; i < dim; i++) {
        frecventa[(unsigned char)sir[i]]++; // incrementam pozitia din vectorul de frecventa cu 1 pentru fiecare carcarter gasit coresp.
    }

    int k = 0;
    for (int i = 0; i < 256; i++) {
        while (frecventa[i] > 0) { // cat timp frecventa != 0 (caracterul exista)
            sir[k++] = (char)i; // pe poz k (post incrementata) a sirului se pune al "i" - lea caracter (existent) din vectorul de frecventa
            frecventa[i]--; // se scade numarul de aparitii a caract in vectorul de frecventa
        }
    }
}

void ordonare_sir_de_cuvinte(string* cuvinte, int n)
{
    if (cuvinte == nullptr || n <= 1) return; // verificam daca sirulm de cuvinte nu este nul si contine cel putin un cuvant
    //bubble sort
    bool schimbat;
    int k = 0;
    do {
        schimbat = false;
        for (int j = 0; j < n - 1 - k; j++) {
            if (cuvinte[j] > cuvinte[j + 1]) {
                string aux = cuvinte[j];
                cuvinte[j] = cuvinte[j + 1];
                cuvinte[j + 1] = aux;
                schimbat = true;
            }
        }
        k++;
    } while (schimbat);
}

//functii pentru radix sort

int getNrCif(int numar)
{
    if (numar == 0) return 1;
    int nr = 0;
    while (numar) {
        numar /= 10;
        nr++;
    }
    return nr;
}

void sortCol(int** matr, int nrLin, int nrCol, int coloana)
{
    // Aflare element max de pe coloana
    int maxCol = matr[0][coloana];
    for (int i = 1; i < nrLin; i++)
    {
        if (matr[i][coloana] > maxCol)
        {
            maxCol = matr[i][coloana];
        }
    }

    // Matrice auxiliara pt stocarea rezultatului
    int** aux = new int*[nrLin];
    for (int i = 0; i < nrLin; i++)
    {
        aux[i] = new int[nrCol];
    }

    // Vector de frecventa pt cifre de la 0 la maxCol
    int* fv = new int[maxCol + 1]();

    // Calculare frecvente
    for (int i = 0; i < nrLin; i++)
    {
        fv[matr[i][coloana]]++;
    }

    // Calcularea poztitiilor de inserare (pentru a evita overwriting la elementele care se termina cu aceeasi cifra)
    for (int i = 1; i <= maxCol; i++)
    {
        fv[i] += fv[i - 1];
    }

    // Asezare elem sortate in matricea aux
    for (int i = nrLin - 1; i >= 0; i--)
    {
        int cifra = matr[i][coloana];
        // Pozitia de destinatie in 'aux'
        int linie_destinatie = fv[cifra] - 1;

        // Copiere linie sortata in linie_destinatie
        for (int k = 0; k < nrCol; k++)
        {
            aux[linie_destinatie][k] = matr[i][k];
        }

        fv[cifra]--;
    }

    // Trecere aux in matr initiala
    for (int i = 0; i < nrLin; i++)
        for (int j = 0; j < nrCol; j++)
            matr[i][j] = aux[i][j];

    // Eliberare memorie
    for (int i = 0; i < nrLin; i++)
        delete[] aux[i];
    delete[] aux;
    delete[] fv;
}

void radixSort(int* vect, int dim)
{
    // Nr de cifre ale elem maxim
    int maxim = vect[0];
    for (int i = 1; i < dim; i++)
    {
        if (vect[i] > maxim)
        {
            maxim = vect[i];
        }
    }
    int M = getNrCif(maxim);

    // Initializare matrice cifre
    int** C = new int*[dim];
    for (int i = 0; i < dim; i++)
    {
        C[i] = new int[M];
        for (int j = 0; j < M; j++)
        {
            C[i][j] = 0;
        }

    }
    // Inserare cifre in matrice
    for (int i = 0; i < dim; i++)
    {
        for (int j = M - 1; j >= 0; j--)
        {
            C[i][j] = vect[i] % 10;
            vect[i] /= 10;
        }
    }

    // Sortare matrice dupa coloane de la sfarsit la inceput
    for (int col = M - 1; col >= 0; col--)
    {
        sortCol(C, dim, M, col);
    }

    // Aranjare vector initial dupa matricea sortata
    for (int i = 0; i < dim; i++)
    {
        int num = 0;
        for (int j = 0; j < M; j++)
        {
            num = num * 10 + C[i][j];
        }
        vect[i] = num;
    }

    // Eliberare memorie matrice C
    for (int i = 0; i < dim; i++)
    {
        delete[] C[i];
    }
    delete[] C;
}


int main()
{
    int optiune = 1;

    do
    {
        cout << "\nPrograme - PROIECT:" << endl << endl;
        cout << " 1. Ordonare sir de caractere" << endl;
        cout << " 2. Ordonare sir de cuvinte" << endl;
        cout << " 3. Algoritmul Radix pentru numere intregi" << endl;
        cout << " 4. Interclasarea a n liste simplu inlantuite " << endl;
        cout << " 5. Lista circulara si operatii in lista circulara. " << endl;
        cout << " 6. Reuniune si intersectie e multimi descrise prin liste dinamice. " << endl;
        cout << " 7. Arbori binari: reprezentare, parcurgere." << endl;
        cout << "    Arbori binari de cautare: creare,inserare, stergere, modificare nod." << endl;
        cout << "0. Terminare program" << endl;

        cout << "Scrieti optiune: "; cin >> optiune;

        switch (optiune)
        {
            case 1:
            {
                char sir[256];
                cout << "Introduceti sirul: ";
                cin >> sir;
                ordonare_sir_de_caractere(sir, strlen(sir));
                cout << "Rezultat sortat: " << sir << endl;
                break;
            }

            case 2:
            {
                cin.ignore();
                char fraza[500];
                cout << "Introduceti propozitia: ";
                cin.getline(fraza, 500);

                string* lista = new string[100];
                int nr = 0;
                char* p = strtok(fraza, " ,.!?");
                while (p != nullptr) {
                    lista[nr++] = string(p);
                    p = strtok(nullptr, " ,.!?");
                }

                ordonare_sir_de_cuvinte(lista, nr);

                cout << "Cuvinte sortate: ";
                for (int i = 0; i < nr; i++) cout << lista[i] << " ";
                cout << endl;
                delete[] lista;
                break;
            }

            case 3:
            {
                int dim, *vect;
                cout << "Introduti dimensiunea vectorului sortat: ";
                cin >> dim;
                cout << endl;
                vect = new int[dim];
                cout << "Introduceti cele " << dim << " numere intregi: " << endl;
                for(int i = 0; i < dim; i++)
                    cin >> vect[i];
                radixSort(vect, dim);
                for(int i = 0; i < dim; i++)
                    cout << vect[i] <<" ";
                cout << endl;
                delete []vect;
                break;
            }

            case 4: {
                int nr, nr_noduri, val;
                cout << "Introduceti numarul de liste pe care le doriti interclasate: ";
                cin >> nr;
                cout << endl;
                nod** vector_liste = new nod*[nr];
                for(int i = 0; i < nr; i++) {
                    vector_liste[i] = NULL;
                    cout<<"=== LISTA " << i + 1 <<" === " << endl;
                    cout<<"Numar de noduri pentru lista " << i + 1<<" : ";
                    cin >> nr_noduri;
                    cout << endl;
                    for (int j = 0;j < nr_noduri; j++) {
                        cout<<"INTRODUCETI VALOAREA: " << j + 1 << " / " << nr_noduri << " : ";cin >> val;
                        cout << endl;
                        adauga(vector_liste[i], val);
                    }

                }
                nod* rezultatFinal = inteclaseaza_n_liste(vector_liste, nr);
                cout << "Rezultatul interclasarii a celor " << nr << " liste este : " << endl;
                afisare(rezultatFinal);
                delete[] vector_liste;
                break;
            }

            case 5: {
                nod_circular *lista_c = NULL;
                int opt_c, v, v_nou;
                do {
                    cout << "\n--- OPERATII LISTA CIRCULARA ---" << endl;
                    cout << "1. Adaugare nod" << endl;
                    cout << "2. Stergere nod" << endl;
                    cout << "3. Modificare nod" << endl;
                    cout << "4. Afisare parcurgere" << endl;
                    cout << "0. Inapoi la meniul principal" << endl;
                    cout << "Alege: "; cin >> opt_c;

                    switch(opt_c) {
                        case 1:
                            cout << "Valoare de adaugat: "; cin >> v;
                            adauga_circular(lista_c, v);
                            break;
                        case 2:
                            cout << "Valoare de sters: "; cin >> v;
                            sterge_circular(lista_c, v);
                            break;
                        case 3:
                            cout << "Valoare de modificat: "; cin >> v;
                            cout << "Valoare noua: "; cin >> v_nou;
                            modifica_circular(lista_c, v, v_nou);
                            break;
                        case 4:
                            afisare_circulara(lista_c);
                            break;
                    }
                } while (opt_c != 0);
                break;
            }

            case 6: {
                nod *multimeA = NULL, *multimeB = NULL;
                int nA, nB, val;

                cout << "Numar elemente multimea A: "; cin >> nA;
                for(int i = 0; i < nA; i++) {
                    cout << "A[" << i << "]: "; cin >> val;
                    if(!exista(multimeA, val)) adauga(multimeA, val);
                    else cout << "Elementul exista deja!\n";
                }

                cout << "Numar elemente multimea B: "; cin >> nB;
                for(int i = 0; i < nB; i++) {
                    cout << "B[" << i << "]: "; cin >> val;
                    if(!exista(multimeB, val)) adauga(multimeB, val);
                    else cout << "Elementul exista deja!\n";
                }

                nod* re = reuniune(multimeA, multimeB);
                nod* inter = intersectie(multimeA, multimeB);

                cout << "\nReuniunea (A U B): "; afisare(re);
                cout << "Intersectia (A ^ B): "; afisare(inter);
                break;
            }

            case 7: {
                nod_arbore* radacina = NULL;
                int opt_a, v, v_nou;
                do {
                    cout << "\n--- OPERATII ARBORE BINAR DE CAUTARE ---" << endl;
                    cout << "1. Inserare nod" << endl;
                    cout << "2. Stergere nod" << endl;
                    cout << "3. Modificare nod" << endl;
                    cout << "4. Afisare (Inordine, Preordine, Postordine)" << endl;
                    cout << "0. Inapoi" << endl;
                    cout << "Alege: "; cin >> opt_a;

                    switch(opt_a) {
                        case 1:
                            cout << "Valoare: "; cin >> v;
                            radacina = inserare(radacina, v);
                            break;
                        case 2:
                            cout << "Valoare de sters: "; cin >> v;
                            radacina = stergere(radacina, v);
                            break;
                        case 3:
                            cout << "Valoare de schimbat: "; cin >> v;
                            cout << "Valoare noua: "; cin >> v_nou;
                            radacina = modificare(radacina, v, v_nou);
                            break;
                        case 4:
                            cout << "Inordine: "; inordine(radacina); cout << endl;
                            cout << "Preordine: "; preordine(radacina); cout << endl;
                            cout << "Postordine: "; postordine(radacina); cout << endl;
                            break;
                    }
                } while (opt_a != 0);
                break;
            }

            case 0:
                cout << "La revedere!" << endl;
                break;

            default:
                cout << "Optiune invalida!" << endl << endl;
        }
    } while (optiune != 0);

    return 0;
}