// Creat per jhg
// EDA (laboratori): Exercici 6
// Curs 2026/27

#include <iostream>
#include <iomanip>
#include <random>
#include <chrono>
#include <vector>
#include <algorithm>

const int COMPLEXITY_MIN = 3;
const int COMPLEXITY_MAX = 10;

using namespace std;

// Genera n participants amb posicions d'arribada aleatories
// i les guarda en el vector, seguint l'ordre de sortida.
void generarDades(vector<int>& arribada, unsigned int n);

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
   return(0);
}
