#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <string>
#include <fstream>
using namespace std;

class Magazin {
protected:
	int cod;
	string denumire;
	int nrProduse;
	float* preturiProduse;
public:
	Magazin() {
		this->cod = 0;
		this->denumire = "Default";
		this->nrProduse = 0;
		this->preturiProduse = nullptr;
	}
	Magazin(int cod, string denumire, int nrProduse, float* preturiProduse) {
		this->cod = cod;
		this->denumire = denumire;
		this->nrProduse = nrProduse;
		this->preturiProduse = new float[this->nrProduse];
		for (int i = 0;i < this->nrProduse;i++) {
			this->preturiProduse[i] = preturiProduse[i];
		}
	}

	Magazin(const Magazin& m) {
		this->cod = m.cod;
		this->denumire = m.denumire;
		this->nrProduse = m.nrProduse;
		if (m.preturiProduse != nullptr) {
			this->preturiProduse = new float[m.nrProduse];
			for (int i = 0;i < m.nrProduse;i++) {
				this->preturiProduse[i] = m.preturiProduse[i];
			}
		}
		else {
			this->preturiProduse = nullptr;
		}
	}

	void operator=(const Magazin& m) {
		this->cod = m.cod;
		this->denumire = m.denumire;
		this->nrProduse = m.nrProduse;
		if (this->preturiProduse != nullptr) {
			delete[] this->preturiProduse;
			this->preturiProduse = nullptr;
		}
		if (m.preturiProduse != nullptr) {
			this->preturiProduse = new float[m.nrProduse];
			for (int i = 0;i < m.nrProduse;i++) {
				this->preturiProduse[i] = m.preturiProduse[i];
			}
		}
		else {
			this->preturiProduse = nullptr;
		}

	}

	~Magazin() {
		if (this->preturiProduse != nullptr) {
			delete[] this->preturiProduse;
		}
	}

	int getNrProduse() {
		return this->nrProduse;
	}

	void setNrProduse(int nrProduseNou) {
		if (nrProduseNou >= 0) {
			this->nrProduse = nrProduseNou;
		}
	}

	float* getPreturiProduse() {
		float* vectorNou = new float[this->nrProduse];
		for (int i = 0;i < this->nrProduse;i++) {
			vectorNou[i] = this->preturiProduse[i];
		}
		return vectorNou;
	}

	void setPreturiProduse(float* vector, int nrP) {
		setNrProduse(nrP);
		if (this->preturiProduse != nullptr) {
			delete[] this->preturiProduse;
			this->preturiProduse = nullptr;
		}
		if (vector != nullptr) {
			this->preturiProduse = new float[this->nrProduse];
			for (int i = 0;i < this->nrProduse;i++) {
				this->preturiProduse[i] = vector[i];
			}
		}
		else {
			this->preturiProduse = nullptr;
		}

		delete[] vector;
	}

	void operator+=(float pret) {
		float* vector = new float[this->nrProduse + 1];
		for (int i = 0;i < this->nrProduse;i++) {
			vector[i] = this->preturiProduse[i];
		}
		vector[this->nrProduse] = pret;
		if (this->preturiProduse != nullptr) {
			delete[] this->preturiProduse;
			this->preturiProduse = nullptr;
		}
		this->preturiProduse = vector;
		this->nrProduse++;
	}

	float& operator[](int index) {
		if (index >= 0 && index < this->nrProduse) {
			return this->preturiProduse[index];
		}
		else {
			throw exception();
		}
	}

	bool operator<(const Magazin& m) {
		return this->nrProduse < m.nrProduse;
	}

	Magazin operator++(int) {
		Magazin copie = *this;
		this->nrProduse++;
		return copie;
	}

	Magazin operator++() {
		this->nrProduse++;
		return *this;
	}

	explicit operator int() {
		return this->nrProduse;
	}

	friend void operator<<(ostream& out, Magazin m) {
		out << endl << "Cod: " << m.cod;
		out << endl << "Denumire: " << m.denumire;
		out << endl << "Numar Produse: " << m.nrProduse;
		if (m.preturiProduse!=nullptr) {
			out<<endl<<"Preturi Produse: ";
			for (int i = 0;i < m.nrProduse;i++) {
				out<<"preturiProudse["<<i<<"]: "<<m.preturiProduse[i];
			}
		}
	}

	friend void operator>>(istream& in, Magazin& m) {
		cout << endl << "Cod: ";
		in >> m.cod;
		cout << endl << "Denumire: ";
		in >> m.denumire;
		cout << endl << "Numar Produse: ";
		in >> m.nrProduse;
		if (m.preturiProduse != nullptr) {
			delete[] m.preturiProduse;
			m.preturiProduse = nullptr;
		}
		m.preturiProduse = new float[m.nrProduse];
		cout << endl << "Preturi Proudse: ";
		for (int i = 0;i < m.nrProduse;i++) {
			in >> m.preturiProduse[i];
		}
	}

	friend void operator<<(ofstream& outFile, Magazin m) {
		outFile << m.cod;
		outFile << m.denumire;
		outFile << m.nrProduse;
		for (int i = 0;i < m.nrProduse;i++) {
			outFile << m.preturiProduse[i];
		}
	}

	friend void operator>>(ifstream& inFile, Magazin& m) {
		inFile >> m.cod;
		inFile >> m.denumire;
		inFile >> m.nrProduse;
		if (m.preturiProduse != nullptr) {
			delete[] m.preturiProduse;
			m.preturiProduse = nullptr;
		}
		m.preturiProduse = new float[m.nrProduse];
		for (int i = 0;i < m.nrProduse;i++) {
			inFile >> m.preturiProduse[i];
		}
	}
};

class MagazinOnline : public Magazin {
private:
	float taxaLivrare;
	char* platforma;
public:
	MagazinOnline() :Magazin() {
		this->taxaLivrare = 0;
		this->platforma = nullptr;
	}

	MagazinOnline(int cod, string denumire, int nrProduse, float* preturiProduse, float taxaLivrare, const char* platforma) 
		:Magazin(cod, denumire, nrProduse, preturiProduse) {
		this->taxaLivrare = taxaLivrare;
		this->platforma = new char[strlen(platforma) + 1];
		strcpy_s(this->platforma, strlen(platforma) + 1, platforma);
	}

	~MagazinOnline() {
		if (this->platforma != nullptr) {
			delete[] this->platforma;
			this->platforma = nullptr;
		}
	}

	MagazinOnline(const MagazinOnline& m) :Magazin(m) {
		this->taxaLivrare = m.taxaLivrare;
		if (m.platforma != nullptr) {
			this->platforma = new char[strlen(m.platforma) + 1];
			memcpy(this->platforma, m.platforma, strlen(m.platforma) + 1);
		}
		else {
			this-> platforma = nullptr;
		}
	}

	void operator=(const MagazinOnline& m) {
		this->Magazin::operator=(m);
		this->taxaLivrare = m.taxaLivrare;
		if (this->platforma != nullptr) {
			delete[] this->platforma;
			this->platforma = nullptr;
		}
		if (m.platforma != nullptr) {
			this->platforma = new char[strlen(m.platforma) + 1];
			memcpy(this->platforma, m.platforma, strlen(m.platforma) + 1);
		}
	}

	float getTaxaLivrare() {
		return taxaLivrare;
	}

	void setTaxaLivrare(float TaxaNoua) {
		if (TaxaNoua >= 0) {
			this->taxaLivrare = TaxaNoua;
		}
	}

	char* getPlatforma() {
		char* platformaNoua = new char[strlen(this->platforma) + 1];
		strcpy_s(platformaNoua, strlen(this->platforma) + 1, this->platforma);
		return platformaNoua;
	}

	void setPlatforma(char* sir) {
		if (this->platforma != nullptr) {
			delete[] this->platforma;
			this->platforma = nullptr;
		}
		if (sir != nullptr) {
			this->platforma = new char[strlen(sir) + 1];
			strcpy_s(this->platforma, strlen(sir) + 1, sir);
		}
		else {
			this->platforma = nullptr;
		}
		delete[] sir;
	}

	friend void operator<<(ostream& out, MagazinOnline m) {
		out << endl << (Magazin)m;
		out << endl << "Taxa Livrare: " << m.taxaLivrare;
		if (m.platforma != nullptr) {
			out << endl << "Platforma: " << m.platforma;
		}
		else {
			out << endl << "Nu exista paltforma!";
		}
	}

	friend void operator>>(istream& in, MagazinOnline& m) {
		in >> (Magazin&)m;
		cout << endl << "Taxa Livrare: ";
		in >> m.taxaLivrare;
		cout << endl << "Platforma: ";

		if (m.platforma != nullptr) {
			delete[] m.platforma;
			m.platforma = nullptr;
		}

		char buffer[100];	
		in >> buffer;
		m.platforma = new char[strlen(buffer) + 1];
		memcpy(m.platforma, buffer, strlen(buffer) + 1);
	}

	friend void operator<<(ofstream& outFile, MagazinOnline m) {
		outFile << (Magazin)m;
		outFile << m.taxaLivrare;
		if (m.platforma != nullptr) {
			outFile << m.platforma;
		}
		else {
			outFile << "Nu exista";
		}
	}

	friend void operator>>(ifstream& inFile, MagazinOnline& m) {
		inFile >> (Magazin&)m;
		inFile >> m.taxaLivrare;
		if (m.platforma != nullptr) {
			delete[] m.platforma;
			m.platforma = nullptr;
		}
		
		char buffer[100];
		inFile >> buffer;
		m.platforma = new char[strlen(buffer) + 1];
		memcpy(m.platforma, buffer, strlen(buffer) + 1);
	}
};

int main() {
	Magazin Lidl;
	cout << Lidl;
	MagazinOnline Flanco;
	cout << Flanco;
	float* preturi = new float[3] {20, 30, 40};
	MagazinOnline* pEmag = new MagazinOnline(5, "eMag", 3, preturi, 15, "www.emag.ro");
	cout << endl << *pEmag;
	MagazinOnline copie(*pEmag);
	cout << copie;
	MagazinOnline opegal;
	opegal = *pEmag;
	cout << opegal;
	*pEmag += 400;
	cout << endl << *pEmag;
	(*pEmag)[0] = 100;
	cout << "Pretul primului produs = " << (*pEmag)[0];
	if (Lidl < *pEmag)
		cout << "Primul magazin are produse mai putine!";
	else
		cout << "Primul magazin are produse mai multe!";
	++(*pEmag);
	cout << endl << *pEmag;
	(*pEmag)++;
	cout << endl << *pEmag;
	pEmag->setNrProduse(4);
	cout << "Noul numar de produse este: " << pEmag->getNrProduse();
	ofstream outFile("Magazin.txt", ios::out);
	operator<<(outFile, *pEmag);
	outFile.close();
	MagazinOnline citire;
	ifstream inFile("Magazin.txt", ios::in);
	inFile >> citire;
	inFile.close();
	delete pEmag;
	return 0;
}
