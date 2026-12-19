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
void avortar(char *nomPrograma);

// Metode que calcula amb força bruta el nombre d'avancaments
// a l'interval [esq,dreta) del vector.
long long solucioBF(const vector<int>& arribada, int esq, int dreta);

// Metode que prepara i llenca l'algorisme de DiV.
long long solucioDiV(vector<int>& arribada);

// Metode que implementa DiV recursivament i calcula el nombre
// d'avancaments a l'interval [esq,dreta).
long long solucioDiVRec(vector<int>& arribada, int esq, int dreta);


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
