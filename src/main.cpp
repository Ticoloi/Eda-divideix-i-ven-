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



// Mostra missatge (com s'executa el programa) i surt.
void avortar(char *nomPrograma) {
    cout << "Us : ./ " << nomPrograma << " [-c | -r <int >]" << endl;
}

// Metode que calcula amb força bruta el nombre d'avancaments
// a l'interval [esq,dreta) del vector.
long long solucioBF(const vector<int>& arribada, int esq, int dreta) {

    long long avancaments = 0;

    for (int i = esq; i <= dreta - 1; i++) {
        for (int j = i + 1; j <= dreta; j++) {
            if (arribada[i] > arribada[j]){
                avancaments++;
            }
                
        }
    }
    return avancaments;
}


// Metode que implementa DiV recursivament i calcula el nombre
// d'avancaments a l'interval [esq,dreta).
long long solucioDiVRec(vector<int>& arribada, int esq, int dreta, int c){
    if(dreta - esq <= LLINDAR){ // Llindar : no cal dividir mes
        
        long long ret =  solucioBF(arribada, esq, dreta);    // és pot fer força bruta
        sort(arribada.begin() + esq, arribada.begin() + dreta + 1); // preparo per la compocició
        return ret;
    }else{ // SINO


        long long avancaments = 0;
        int mig = (dreta + esq) / 2; // agafo la posció del mig
        // 0 - 4

        // primera meitat
        avancaments = avancaments + solucioDiVRec(
            arribada, esq, mig, c +1 
        );

        // segona meitat meitat
        avancaments = avancaments + solucioDiVRec(
            arribada, mig + 1,  dreta, c +1 
        );

        vector<int> aux;
        aux.resize(dreta - esq + 1);

        int i_e = esq;
        int i_d = mig + 1;
        int index = 0;
        
        while(i_e <= mig and i_d <= dreta){
            if(arribada[i_e] < arribada[i_d]){
                aux[index] = arribada[i_e];
                i_e++;
                index++;
                
            }else{
                aux[index] = arribada[i_d];
                i_d++;
                index++;
                avancaments = avancaments + mig + 1 - i_e;
            }
        }

        while(i_e <= mig ){
                aux[index] = arribada[i_e];
                i_e++;
                index++;
        }

        while(i_d <= dreta){
            aux[index] = arribada[i_d];
            i_d++;
            index++;
        }

        copy(aux.begin(), aux.end(),
        arribada.begin() + esq);

        // sort(arribada.begin() + esq, arribada.begin() + dreta + 1);

        return avancaments;
    }

}

// Metode que prepara i llenca l'algorisme de DiV.
long long solucioDiV(vector<int>& arribada){
    return solucioDiVRec(arribada, 0, arribada.size() - 1, 0);
}




// Comparacio (temps i resultat) de l'execucio dels dos algoritmes
// amb un vector aleatori de mida n.
void compararAlgoritmes(int n){

    vector<int> dades;
    generarDades(dades, n);  

	auto inici =  chrono::steady_clock::now();

    solucioBF(dades, 0, dades.size() - 1);

    auto fianal_vorac =  chrono::steady_clock::now();

	std::chrono::duration<double> durada_vorac = fianal_vorac - inici;

    inici =  chrono::steady_clock::now();

    solucioDiV(dades);

    auto final_divideix =  chrono::steady_clock::now();

	std::chrono::duration<double> durada_divideix = final_divideix - inici;

    cout << std::setw(10) << n << std::setw(10) << durada_vorac.count() << std::setw(10) << durada_divideix.count() << endl;

}

// Comparacio (temps) de l'execucio dels dos algoritmes a mesura que
// s'incrementa la mida del vector aleatori.
void estudiComplexitat(){

    vector<int> mides = {
        50, 100, 200, 500, 1000, 10000, 20000, 90000
    };

    cout << std::setw(10) << "mida" << std::setw(10) <<  "temps BF" << std::setw(10) << "tempsDV" << endl;
    for(int i = 0; i < mides.size(); i++){
        compararAlgoritmes(mides[i]);
    }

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
        }else if(arg == "-c"){
            cout << std::setw(10) << "mida" << std::setw(10) <<  "temps BF" << std::setw(10) << "tempsDV" << endl;
            compararAlgoritmes(n_dades);
            n_dades;
            return 1;

        }else if(arg == "-e"){
            estudiComplexitat();
            return 0;
        }

    }
    vector<int> dades;
    generarDades(dades, n_dades);   

    long long resultatBF = solucioBF(dades, 0, dades.size() - 1);
    cout << "Força bruta : " << resultatBF << endl;


    long long resultatDIV = solucioDiV(dades);

    cout << "Divideix i venç : " << resultatDIV << endl;

   return(0);
}
