#include <iostream>
#include <ctime>
using namespace std;

int teenthThursday(int year, int month) {
    int diaInicio = 13;
    int diaFin    = 19;

    for (int day = diaInicio; day <= diaFin; day++) {
        tm t    = {};
        t.tm_year = year - 1900;
        t.tm_mon  = month - 1;
        t.tm_mday = day;

        mktime(&t);

        int diaDeLaSemana = t.tm_wday;
        bool esJueves     = (diaDeLaSemana == 4); // jueves = 4

        if (esJueves == true) {
            return day;
        }
    }

    return -1;
}

int main() {
    int anio = 2024;
    int mes  = 5;

    int resultado = teenthThursday(anio, mes);

    cout << "Teenth Thursday: " << resultado << endl;

    return 0;
}
