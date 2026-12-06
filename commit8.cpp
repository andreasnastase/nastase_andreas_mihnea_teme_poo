#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
using namespace std;

class Pilot {
private:
    string nume;
    int puncte = 0;

public:
    Pilot() {}

    Pilot(string nume, int puncte) {
        this->nume = nume;
        this->puncte = puncte;
    }

    string getNume() {
        return this->nume;
    }

    int getPuncte() {
        return this->puncte;
    }
};

class CursaF1 {
private:
    Pilot* piloti;
    int nrPiloti;
    string circuit;

public:
    CursaF1(int nrP, string circuit, int* puncte,
        string* numePiloti) {

        this->nrPiloti = nrP;
        this->circuit = circuit;

        this->piloti = new Pilot[nrP];

        for (int i = 0; i < nrP; i++) {
            this->piloti[i] = Pilot(numePiloti[i], puncte[i]);
        }
    }

    Pilot& operator[](int index) {
        if (index >= 0 && index < this->nrPiloti) {
            return this->piloti[index];
        }
        else {
            throw "Index-ul este in afara intervalului!";
        }
    }

    string getCircuit() {
        return this->circuit;
    }

    CursaF1(const CursaF1& c) {
        this->nrPiloti = c.nrPiloti;
        this->circuit = c.circuit;

        if (c.piloti != nullptr) {
            this->piloti = new Pilot[c.nrPiloti];

            for (int i = 0; i < c.nrPiloti; i++) {
                this->piloti[i] = c.piloti[i];
            }
        }
        else {
            this->piloti = nullptr;
        }
    }

    void afisare() {
        cout << endl << "Circuit: " << this->circuit;
        cout << endl << "Numar piloti: " << this->nrPiloti;

        for (int i = 0; i < this->nrPiloti; i++) {
            cout << endl << "Pilotul " << i + 1 << ": "
                << this->piloti[i].getNume();

            cout << endl << "Puncte obtinute: "
                << this->piloti[i].getPuncte();
        }

        cout << endl;
    }

    ~CursaF1() {
        if (this->piloti != nullptr) {
            delete[] this->piloti;
        }
    }
};

void main() {

    int* puncte = new int[3] {25, 18, 15};

    string* numePiloti = new string[3]{
        "Kimi Antonelli", "Lewis Hamilton", "Charles Leclerc"
    };

    CursaF1 cursa1(3, "Silverstone", puncte, numePiloti);

    cursa1.afisare();

    cout << endl << "Primul pilot din cursa de pe circuitul " << cursa1.getCircuit() << " este " << cursa1[0].getNume() 
        << " si a obtinut " << cursa1[0].getPuncte() << " puncte.";

    delete[] puncte;
    delete[] numePiloti;

    CursaF1 cursa2 = cursa1;

    cursa2.afisare();

    cout << endl << "Al doilea pilot din cursa de pe circuitul " << cursa2.getCircuit() << " este " << cursa2[1].getNume()
        << " si a obtinut " << cursa2[1].getPuncte() << " puncte.";
}
