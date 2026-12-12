#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
#include <string>
#include <fstream>
#include <exception>
using namespace std;

class Masina {
protected:
    const int id;
    string marca;
    float pret;
    int nrRevizii;
    float* costuriRevizii;

public:
    static int nrMasini;

    Masina() :id(++nrMasini) {
        this->marca = "DEFAULT";
        this->pret = 0;
        this->nrRevizii = 0;
        this->costuriRevizii = nullptr;
    }

    Masina(int id, string marca, float pret, int nrRevizii, float* costuriRevizii) :id(id) {
        this->marca = marca;
        this->pret = pret;
        this->nrRevizii = nrRevizii;

        if (costuriRevizii != nullptr && nrRevizii > 0) {
            this->costuriRevizii = new float[nrRevizii];

            for (int i = 0; i < nrRevizii; i++) {
                this->costuriRevizii[i] = costuriRevizii[i];
            }
        }
        else {
            this->costuriRevizii = nullptr;
        }

        nrMasini++;
    }

    Masina(const Masina& m) :id(++nrMasini) {
        this->marca = m.marca;
        this->pret = m.pret;
        this->nrRevizii = m.nrRevizii;

        if (m.costuriRevizii != nullptr && m.nrRevizii > 0) {
            this->costuriRevizii = new float[m.nrRevizii];

            for (int i = 0; i < m.nrRevizii; i++) {
                this->costuriRevizii[i] = m.costuriRevizii[i];
            }
        }
        else {
            this->costuriRevizii = nullptr;
        }
    }

    void operator=(const Masina& m) {
        if (this == &m) return;

        this->marca = m.marca;
        this->pret = m.pret;
        this->nrRevizii = m.nrRevizii;

        if (this->costuriRevizii != nullptr) {
            delete[] this->costuriRevizii;
            this->costuriRevizii = nullptr;
        }

        if (m.costuriRevizii != nullptr && m.nrRevizii > 0) {
            this->costuriRevizii = new float[m.nrRevizii];

            for (int i = 0; i < m.nrRevizii; i++) {
                this->costuriRevizii[i] = m.costuriRevizii[i];
            }
        }
        else {
            this->costuriRevizii = nullptr;
        }
    }

    ~Masina() {
        if (this->costuriRevizii != nullptr)
            delete[] this->costuriRevizii;
    }

    int getNrRevizii() {
        return this->nrRevizii;
    }

    void setNrRevizii(int nrrev) {
        if (nrrev > 0)
            this->nrRevizii = nrrev;
    }

    float* getCosturiRevizii() {
        if (this->costuriRevizii == nullptr || this->nrRevizii == 0)
            return nullptr;

        float* vector = new float[this->nrRevizii];

        for (int i = 0; i < this->nrRevizii; i++) {
            vector[i] = this->costuriRevizii[i];
        }

        return vector;
    }

    void setCosturiRevizii(float* vector, int nr) {
        if (nr >= 0) {
            this->nrRevizii = nr;

            if (this->costuriRevizii != nullptr)
                delete[] this->costuriRevizii;

            if (vector != nullptr && nr > 0) {
                this->costuriRevizii = new float[nr];

                for (int i = 0; i < nr; i++) {
                    this->costuriRevizii[i] = vector[i];
                }
            }
            else {
                this->costuriRevizii = nullptr;
            }
        }

        delete[] vector;
    }

    void afisare() {
        cout << endl << "ID: " << this->id;
        cout << endl << "MARCA: " << this->marca;
        cout << endl << "PRET: " << this->pret;
        cout << endl << "NR REVIZII: " << this->nrRevizii;

        if (this->costuriRevizii != nullptr && this->nrRevizii > 0) {
            cout << endl << "Costuri revizii: ";

            for (int i = 0; i < this->nrRevizii - 1; i++) {
                cout << this->costuriRevizii[i] << " ";
            }

            cout << this->costuriRevizii[this->nrRevizii - 1];
        }
    }

    void operator+=(float valoare) {
        this->pret += valoare;
    }

    float& operator[](int index) {
        if (index >= 0 && index < this->nrRevizii) {
            return this->costuriRevizii[index];
        }
        else throw exception();
    }

    bool operator<(const Masina& m) {
        return this->pret < m.pret;
    }

    bool operator!() {
        return this->pret < 10000;
    }

    float operator()(int nrKm) {
        float suma = 0;

        if (this->costuriRevizii != nullptr) {
            for (int i = 0; i < this->nrRevizii; i++) {
                suma += this->costuriRevizii[i];
            }
        }

        return suma * nrKm;
    }

    friend void operator<<(ostream& out, Masina m) {
        out << endl << "ID: " << m.id;
        out << endl << "MARCA: " << m.marca;
        out << endl << "PRET: " << m.pret;
        out << endl << "NR REVIZII: " << m.nrRevizii;

        if (m.costuriRevizii != nullptr) {
            out << endl << "Costuri revizii: ";

            for (int i = 0; i < m.nrRevizii; i++) {
                out << m.costuriRevizii[i] << " ";
            }
        }
    }

    friend void operator>>(istream& in, Masina& m) {
        in >> m.marca;
        in >> m.pret;
        in >> m.nrRevizii;

        if (m.costuriRevizii != nullptr) {
            delete[] m.costuriRevizii;
            m.costuriRevizii = nullptr;
        }

        if (m.nrRevizii > 0) {
            m.costuriRevizii = new float[m.nrRevizii];

            for (int i = 0; i < m.nrRevizii; i++) {
                in >> m.costuriRevizii[i];
            }
        }
    }

    friend void operator<<(ofstream& outFile, Masina m) {
        outFile << m.id << endl;
        outFile << m.marca << endl;
        outFile << m.pret << endl;
        outFile << m.nrRevizii << endl;

        for (int i = 0; i < m.nrRevizii; i++) {
            outFile << m.costuriRevizii[i] << " ";
        }

        outFile << endl;
    }

    friend void operator>>(ifstream& inFile, Masina& m) {
        int idCitit;
        inFile >> idCitit;

        inFile >> m.marca;
        inFile >> m.pret;
        inFile >> m.nrRevizii;

        if (m.costuriRevizii != nullptr)
            delete[] m.costuriRevizii;

        if (m.nrRevizii > 0) {
            m.costuriRevizii = new float[m.nrRevizii];

            for (int i = 0; i < m.nrRevizii; i++) {
                inFile >> m.costuriRevizii[i];
            }
        }
        else {
            m.costuriRevizii = nullptr;
        }
    }
};

int Masina::nrMasini = 0;


class MasinaSport : public Masina {
private:
    int putereCP;
    char* modelMotor;

public:
    MasinaSport() :Masina() {
        this->putereCP = 0;
        this->modelMotor = nullptr;
    }

    MasinaSport(int id, string marca, float pret,
        int nrRevizii, float* costuriRevizii, int putereCp, const char* modelMotor) :
        Masina(id, marca, pret, nrRevizii, costuriRevizii) {

        this->putereCP = putereCp;

        if (modelMotor != nullptr) {
            this->modelMotor = new char[strlen(modelMotor) + 1];
            strcpy(this->modelMotor, modelMotor);
        }
        else {
            this->modelMotor = nullptr;
        }
    }

    MasinaSport(const MasinaSport& m) :Masina(m) {
        this->putereCP = m.putereCP;

        if (m.modelMotor != nullptr) {
            this->modelMotor = new char[strlen(m.modelMotor) + 1];
            strcpy(this->modelMotor, m.modelMotor);
        }
        else {
            this->modelMotor = nullptr;
        }
    }

    void operator=(const MasinaSport& m) {
        if (this == &m) return;

        this->Masina::operator=(m);
        this->putereCP = m.putereCP;

        if (this->modelMotor != nullptr) {
            delete[] this->modelMotor;
            this->modelMotor = nullptr;
        }

        if (m.modelMotor != nullptr) {
            this->modelMotor = new char[strlen(m.modelMotor) + 1];
            strcpy(this->modelMotor, m.modelMotor);
        }
        else {
            this->modelMotor = nullptr;
        }
    }

    ~MasinaSport() {
        if (this->modelMotor != nullptr)
            delete[] this->modelMotor;
    }

    char* getModelMotor() {
        if (this->modelMotor == nullptr)
            return nullptr;

        char* vector = new char[strlen(this->modelMotor) + 1];
        strcpy(vector, this->modelMotor);

        return vector;
    }

    void setModelMotor(const char* vector) {
        if (this->modelMotor != nullptr)
            delete[] this->modelMotor;

        if (vector != nullptr) {
            this->modelMotor = new char[strlen(vector) + 1];
            strcpy(this->modelMotor, vector);
        }
        else {
            this->modelMotor = nullptr;
        }
    }

    void afisare() {
        this->Masina::afisare();
        cout << endl << "PUTERE CP: " << this->putereCP;
        cout << endl << "MODEL MOTOR: ";

        if (this->modelMotor != nullptr)
            cout << this->modelMotor;
        else
            cout << "NECUNOSCUT";
    }

    bool operator>(const MasinaSport& m) {
        return this->putereCP > m.putereCP;
    }

    friend void operator<<(ostream& out, MasinaSport m) {
        out << (Masina)m;
        out << endl << "PUTERE CP: " << m.putereCP;

        if (m.modelMotor != nullptr)
            out << endl << "MODEL MOTOR: " << m.modelMotor;
        else
            out << endl << "NECUNOSCUT";
    }

    friend void operator>>(istream& in, MasinaSport& m) {
        in >> (Masina&)m;
        in >> m.putereCP;

        if (m.modelMotor != nullptr) {
            delete[] m.modelMotor;
            m.modelMotor = nullptr;
        }

        char buffer[100];
        in >> buffer;

        m.modelMotor = new char[strlen(buffer) + 1];
        strcpy(m.modelMotor, buffer);
    }

    friend void operator<<(ofstream& outFile, MasinaSport m) {
        outFile << (Masina)m;
        outFile << m.putereCP << endl;

        if (m.modelMotor != nullptr)
            outFile << m.modelMotor << endl;
        else
            outFile << "NECUNOSCUT" << endl;
    }

    friend void operator>>(ifstream& inFile, MasinaSport& m) {
        inFile >> (Masina&)m;
        inFile >> m.putereCP;

        if (m.modelMotor != nullptr) {
            delete[] m.modelMotor;
            m.modelMotor = nullptr;
        }

        char buffer[100];
        inFile >> buffer;

        m.modelMotor = new char[strlen(buffer) + 1];
        strcpy(m.modelMotor, buffer);
    }
};


int main() {
    Masina mDefault;
    mDefault.afisare();

    float* costuri = new float[3] { 100, 200, 300 };

    MasinaSport* pMasina = new MasinaSport(5, "BMW", 25000, 3,
        costuri, 450, "V8");

    delete[] costuri;

    pMasina->afisare();

    MasinaSport copiere(*pMasina);
    copiere.afisare();

    MasinaSport operatoregal;
    operatoregal = *pMasina;
    operatoregal.afisare();

    *pMasina += 1500;
    pMasina->afisare();

    (*pMasina)[0] = 250;
    cout << endl << "Cost revizie: " << (*pMasina)[0];

    if (mDefault < *pMasina)
        cout << endl << "Masina default are pret mai mic.";

    if (!mDefault)
        cout << endl << "Pretul masinii este sub 10000.";

    cout << endl << "Cost total pentru 10 km: " << (*pMasina)(10);

    if (*pMasina > copiere)
        cout << endl << "Masina are putere mai mare.";

    cout << endl << *pMasina;

    ofstream outFile("masina.txt");
    outFile << *pMasina;
    outFile.close();

    MasinaSport citireFisier;
    ifstream inFile("masina.txt");
    inFile >> citireFisier;
    inFile.close();

    cout << endl << "Masina citita din fisier:";
    citireFisier.afisare();

    delete pMasina;

    return 0;
}
