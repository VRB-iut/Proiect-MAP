#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <iomanip>


using namespace std;

void SimulareZaruri(int DiceSides, int NrDices){
  ofstream file("Zaruri.txt", ios::app);
  int array[21] = {0}, rezultat, NrDicesInitial = NrDices;

  do{
  if(DiceSides == 4 || DiceSides == 6 || DiceSides == 8 || DiceSides == 10 || DiceSides == 12 || DiceSides == 20)
    rezultat = rand() % DiceSides + 1;
    NrDices--;
    array[rezultat]++;
  }while(NrDices);
  

  file << "\nSimulare completa:" << NrDicesInitial << " aruncari " << DiceSides << " fete.\n";
  for(int i = 1; i <= DiceSides; i++){
    float probabilitate = (array[i] * 100.0f) / NrDicesInitial;
    file << i << ": " << fixed << setprecision(2) << probabilitate << "% ";
    for (int j = 0; j < array[i]; j++){
      char square = 219;
      file << "#";
    }
    file << "\n";
  }


  float medie = 0.0f;
  for (int i = 1; i <= DiceSides; i++){
    medie += i;
  }
  

  medie /= DiceSides;
  file << "Media rezultatelor: " << medie << "\n";
  
  file.close();

  //PRINTING TO CONSOLE

  for(int i = 1; i <= DiceSides; i++){
    cout << i << ": ";
    for (int j = 0; j < array[i]; j++){
      char square = 219;
      cout << square;
    }
    cout << "\n";
  }

  cout << "Simulare completa cu " << NrDicesInitial << " aruncari de zaruri cu " << DiceSides << " fete. Rezultatele au fost salvate in Zaruri.txt\n";
}


int main(int argc, char* argv[]) {
  int faces = 0;
  int rolls = 0;
  srand(time(nullptr));
  string command = argv[1];
  string rollsCommand = argv[3]; 
  string val = argv[2];
  if (command == "--faces" && rollsCommand == "--rolls") {
    if(val != "4" && val != "6" && val != "8" && val != "10" && val != "12" && val != "20"){
      cerr << "Eroare: Numarul de fete trebuie sa fie 4, 6, 8 sau 10.\n";
      return 1;
    }
    faces = stoi(val);
    rolls = stoi(argv[4]);
    SimulareZaruri(faces, rolls);
  }else{
    cerr << "Eroare: Comanda invalida. Comenzi valabile: --faces x --rolls y, --game craps/yahtzee rolls x\n";
    return 1;
  }

  //log view
  //game craps rolls x
  //game yahtzee rolls x

  return 0;
}