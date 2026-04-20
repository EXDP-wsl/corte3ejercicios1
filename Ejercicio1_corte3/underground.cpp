#include <iostream>
#include <unordered_map>
using namespace std;

class UndergroundSystem {
    unordered_map<int, pair<string, int>> checkInData;
    unordered_map<string, pair<int, int>> travelData;

public:
    void checkIn(int id, string stationName, int t) {
        pair<string, int> entrada = {stationName, t};
        checkInData[id] = entrada;
    }

    void checkOut(int id, string stationName, int t) {
        pair<string, int> datoEntrada = checkInData[id];

        string estacionOrigen  = datoEntrada.first;
        int    tiempoEntrada   = datoEntrada.second;

        string clave      = estacionOrigen + "-" + stationName;
        int    duracion   = t - tiempoEntrada;

        travelData[clave].first  = travelData[clave].first + duracion;
        travelData[clave].second = travelData[clave].second + 1;

        checkInData.erase(id);
    }

    double getAverageTime(string start, string end) {
        string clave = start + "-" + end;

        pair<int, int> datos = travelData[clave];

        int tiempoTotal = datos.first;
        int cantViajes  = datos.second;

        double promedio = (double)tiempoTotal / (double)cantViajes;

        return promedio;
    }
};

int main() {
    UndergroundSystem u;

    u.checkIn(1, "A", 3);
    u.checkOut(1, "B", 8);

    double promedio = u.getAverageTime("A", "B");
    cout << "Promedio: " << promedio << endl;

    return 0;
}
