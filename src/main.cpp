// Creat per jhg
// EDA (laboratori): Exercici 6
// Curs 2026/27

#include <iostream>
#include <iomanip>
#include <random>
#include <chrono>
#include <vector>
#include <algorithm>

using namespace std;

const int COMPLEXITY_MIN = 3;
const int COMPLEXITY_MAX = 10;

int LLINDAR = 50;

string NOM_PROGRAMA;


// Genera n participants amb posicions d'arribada aleatories
// i les guarda en el vector, seguint l'ordre de sortida.
void generarDades(vector<int>& arribada, unsigned int n){
    // el que volen és fer un dessaranjament
    
    arribada.clear(); // natejo vector
    arribada.resize(n); // arribada té mida n

    for(int i = 0; i < n; i++){
        arribada[i] = -1;
    }

    for(int i = 0; i < n; i++){
        int pos_random = std::rand() % n; // nombre ranom entre 0 i n

        while(arribada[pos_random] != -1){
            pos_random = pos_random + 1;
            if(pos_random >= n){
                pos_random = 0;
            }
        }
        arribada[pos_random] = i;
    
    }
    
}

// Comparacio (temps) de l'execucio dels dos algoritmes a mesura que
// s'incrementa la mida del vector aleatori.
void estudiComplexitat();

// Comparacio (temps i resultat) de l'execucio dels dos algoritmes
// amb un vector aleatori de mida n.
void compararAlgoritmes(int n);

// Mostra missatge (com s'executa el programa) i surt.
void avortar(char *nomPrograma) {
    cout << "Us : ./ " << nomPrograma << " [-c | -r <int >]" << endl;
}

// Metode que calcula amb força bruta el nombre d'avancaments
// a l'interval [esq,dreta) del vector.
long long solucioBF(const vector<int>& arribada, int esq, int dreta) {
    long long avancaments = 0;

    for (int i = esq; i <= dreta; i++) {
        for (int j = i + 1; j <= dreta; j++) {
            if (arribada[i] > arribada[j])
                avancaments++;
        }
    }

    return avancaments;
}


// Metode que calcula amb força bruta el nombre d'avancaments
// a l'interval [esq,dreta) del vector.
long long solucioBF(const vector<int>& arribada, int esq, int dreta);

// Metode que prepara i llenca l'algorisme de DiV.
long long solucioDiV(vector<int>& arribada){
    return solucioDiVRec(arribada, 0, arribada.size());
}

// Metode que implementa DiV recursivament i calcula el nombre
// d'avancaments a l'interval [esq,dreta).
long long solucioDiVRec(vector<int>& arribada, int esq, int dreta){

    long long avancaments = 0;
    
    if(dreta - esq <= LLINDAR){ // Llindar : no cal dividir mes
        avancaments = avancaments + solucioBF(arribada, esq, dreta);    // és pot fer força bruta
    }else{ // SINO
        int mig = (esq + (dreta - esq)) / 2; // agafo la posció del mig

        // primera meitat
        avancaments = avancaments + solucioDiVRec(
            arribada, esq, mig
        );

        // segona meitat meitat
        avancaments = avancaments + solucioDiVRec(
            arribada, mig + 1,  dreta
        );

        vector<int> composicio; // vector composcio

        composicio.resize(dreta - esq);

        for(int i = 0; i < composicio.size(); i++){
            composicio[i] = arribada[esq + i]; // estic copiant la arribada a composcio
        }

        // ordeno el vector des de esquerra a mig
        sort(composicio.begin(), composicio.begin() + mig - esq); 

        // ordeno el vector des de mig a dreta
        sort(composicio.begin() + mig - esq + 1, composicio.end()); 

        // [0, mig];

        int index_esquerra = 0;
        while(index_esquerra <= mig){
            

            bool mes_gran  = true;
            int index_dreta = mig - esq + 1;

            while(mes_gran and index_dreta < composicio.size()){
                if(composicio[index_esquerra] < composicio[index_dreta]){
                    avancaments = avancaments + 1;
                }else{
                    mes_gran = false;
                }
            }

            index_esquerra = index_esquerra + 1;
        }
        return avancaments;
    }

    /*
    ESQUEMA DiV ( Entrada )
    SI Entrada es simple LLAVORS // Llindar : no cal dividir mes
    Solucio := SolucioDirecta ( Entrada )
    SINO
    Parts := Dividir ( Entrada , S , Criteri )
    PER_TOT Parts FER
    SolucioParcial_i := DiV ( Parts_i ) // Crida recursiva
    PER_TOTFI
    Solucio := Compondre ( SolucioParcial {1 ,.. , S })
    SI_FI
    TORNAR Solucio
    ESQUEMA_FI
    */
}


int main (int argc, char **argv){
   // recull paràmetres i executa l'opció corresponent
   std::srand(std::time({})); // el temps ara és la llavor

   int n_dades = 50;
   bool divideix = true;

   NOM_PROGRAMA = argv[0];

    for (int i = 1; i < argc; ++i) { // Processament dels paràmetres de la terminal
        string arg = argv[i];
        if (arg == "-s") {
            if (i + 1 < argc) {
                // la nova llavor és la donada per el usuari
                srand(stoi(argv[i + 1]));
            } 
            else {
                cerr << "Error 2 (" << argv[0] << "): Falta el valor de la llabor" << endl;
                return 1;
            }
        }else if(arg == "-dv") {
            divideix = true;
        }else if(arg == "-fb"){
            divideix = false;
        }else if(arg == "-m"){
            if (i + 1 < argc) {
                // la nova llavor és la donada per el usuari
                n_dades = (int(stoi(argv[i + 1])));
            } 
            else {
                cerr << "Error 2 (" << argv[0] << "): Falta la mida de les dades! " << endl;
                return 1;
            }
        }

    }
    vector<int> dades;
    generarDades(dades, n_dades);   
    for(int i = 0; i < n_dades; i++){
        
        cout << dades[i] << endl;
    }

   return(0);
}
