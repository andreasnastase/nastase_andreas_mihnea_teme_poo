#include <iostream>
#include <string>
using namespace std;

class Meci {
private:
    int puncteEchipa1;
    int puncteEchipa2;

public:
    Meci() {
        puncteEchipa1 = 0;
        puncteEchipa2 = 0;
    }

    Meci(int p1, int p2) {
        puncteEchipa1 = p1;
        puncteEchipa2 = p2;
    }

    int getPuncteEchipa1() {
        return puncteEchipa1;
    }

    int getPuncteEchipa2() {
        return puncteEchipa2;
    }
};

class SeriePlayoff {
private:
    Meci* meciuri;
    int nrMeciuri;
    string echipa1;
    string echipa2;

public:
    SeriePlayoff(int n, string e, string a,
        int* puncteEchipa1, int* puncteEchipa2) {
        nrMeciuri = n;
        echipa1 = e;
        echipa2 = a;
        meciuri = new Meci[nrMeciuri];
        for (int i = 0; i < nrMeciuri; i++) {
            meciuri[i] = Meci(puncteEchipa1[i], puncteEchipa2[i]);
        }
    }

    Meci& operator[](int index) {
        if (index < 0 || index >= nrMeciuri) {
            cout << "Index invalid!" << endl;
            return meciuri[0];
        }

        return meciuri[index];
    }

    int getNrMeciuri() {
        return nrMeciuri;
    }

    SeriePlayoff(const SeriePlayoff& sp) {
        nrMeciuri = sp.nrMeciuri;
        echipa1 = sp.echipa1;
        echipa2 = sp.echipa2;

        meciuri = new Meci[nrMeciuri];

        for (int i = 0; i < nrMeciuri; i++) {
            meciuri[i] = sp.meciuri[i];
        }
    }

    ~SeriePlayoff() {
        delete[] meciuri;
    }

    void afisare() {
        cout << "Gazde: " << echipa1 << endl;
        cout << "Oaspeti: " << echipa2 << endl;

        for (int i = 0; i < nrMeciuri; i++) {
            cout << "Meciul " << i + 1 << ": " << meciuri[i].getPuncteEchipa1() << " - " << meciuri[i].getPuncteEchipa2() << endl;
        }
    }
};

void main() {
    int* puncte1 = new int[4];
    int* puncte2 = new int[4];

    puncte1[0] = 105;
    puncte1[1] = 98;
    puncte1[2] = 112;
    puncte1[3] = 107;

    puncte2[0] = 99;
    puncte2[1] = 103;
    puncte2[2] = 108;
    puncte2[3] = 101;

    SeriePlayoff sp1(4, "Los Angeles Lakers", "San Antonio Spurs",
        puncte1, puncte2);

    sp1.afisare();

    delete[] puncte1;
    delete[] puncte2;

    SeriePlayoff sp2 = sp1;

    cout << endl << "NBA Playoffs - Western Conference Finals: " << endl;
    sp2.afisare();
}
