#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

#define MAX_PROCENTAGE 100

using namespace std;


void LogView(){
  ifstream file("Zaruri.txt");
  string line;
  
  if (!file.is_open()) {
    cerr << "Eroare: nu pot deschide Zaruri.txt\n";
    return;
  }
  while (getline(file, line)){
    cout << line << "\n";
  }
}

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
    if(i < 10) file << i << ":  "; else file << i << ": ";
    if(probabilitate < 10.0f) file << fixed << setprecision(2) << probabilitate << "%  "; else file << fixed << setprecision(2) << probabilitate << "% ";
    for (int j = 0; j < array[i] && j != MAX_PROCENTAGE; j++){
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
    if(i < 10) cout << i << ":  "; else cout << i << ": ";
    for (int j = 0; j < array[i] && j != MAX_PROCENTAGE; j++){
      char square = 219;
      cout << square;
    }
    cout << "\n";
  }

  cout << "Simulare completa cu " << NrDicesInitial << " aruncari de zaruri cu " << DiceSides << " fete. Rezultatele au fost salvate in Zaruri.txt\n";
}

void DiceCraps(int NrDices){
  ofstream file("Zaruri.txt", ios::app);
  int rezultat[13] = {0}, diceOne, diceTwo, POINT;

  cout << "\n\nThis may take a while...\n";
  file << "\n\nSimulare joc Craps cu " << NrDices << endl;



  do{
    diceOne = rand() % 6 + 1;
    diceTwo = rand() % 6 + 1;
    if(diceOne + diceTwo == 2 || diceOne + diceTwo == 3 || diceOne + diceTwo == 7 || diceOne + diceTwo == 11 || diceOne + diceTwo == 12) rezultat[diceOne + diceTwo]++;
    POINT = diceOne + diceTwo;
    NrDices--;
    do{
      diceOne = rand() % 6 + 1;
      diceTwo = rand() % 6 + 1;
      rezultat[diceOne + diceTwo]++;
    }while(diceOne + diceTwo != 7 && diceOne + diceTwo != POINT);
    NrDices--;
  }while(NrDices || (diceOne + diceTwo != POINT));


  for(int i = 1; i <= 12; i++){
    if(i < 10){ 
      cout << i << ":  ";
      file << i << ":  "; 
    }else {
      cout << i << ": ";
      file << i << ": "; 
    }

    if(rezultat[i] < 10){
      file << rezultat[i] << " ";
      }else if(rezultat[i] < 100){
      file << rezultat[i] << "  ";
      }else{
      file << rezultat[i] << " ";
      }

    for (int j = 0; j < rezultat[i] && j != MAX_PROCENTAGE; j++){
      char square = 219;
      cout << square;
      file << "#";
    }

    cout << "\n";
    file << "\n";
  }

  file.close();

}



int main(int argc, char* argv[]) {
  int faces = 0;
  int rolls = 0;
  
  srand(time(nullptr));
  
  string command = argv[1];
  string val = argv[2];
  
  if(argc == 3 && command == "--log" && val == "view"){
    LogView();
    return 0;
  }

  string rollsCommand = argv[3]; 
  if (argc == 5 && command == "--faces" && rollsCommand == "--rolls") {
    if(val != "4" && val != "6" && val != "8" && val != "10" && val != "12" && val != "20"){
      cerr << "Eroare: Numarul de fete trebuie sa fie 4, 6, 8 sau 10.\n";
      return 1;
    }
    faces = stoi(val);
    rolls = stoi(argv[4]);
    SimulareZaruri(faces, rolls);
  }else if(command == "--game"){
    string gameType = val;
    if(gameType == "craps"){
      rolls = stoi(argv[4]);
      DiceCraps(rolls);
    }
  }else{
    cerr << "Eroare: Comanda invalida. Comenzi valabile: --faces x --rolls y, --game craps/yahtzee rolls x\n";
    return 1;
  }

  //game yahtzee rolls x

  return 0;
}