#include <iostream>
#include <vector>
using namespace std;

class ATM {
    vector<long long> notes = {0, 0, 0, 0, 0};
    vector<int> values = {20, 50, 100, 200, 500};

public:
    void deposit(vector<int> b) {
        int totalDenominaciones = 5;
        for (int i = 0; i < totalDenominaciones; i++) {
            notes[i] = notes[i] + b[i];
        }
    }

    vector<int> withdraw(int amount) {
        int cantidadDenominaciones = 5;
        vector<int> used(cantidadDenominaciones, 0);
        vector<long long> temp = notes;

        int montoRestante = amount;

        for (int i = cantidadDenominaciones - 1; i >= 0; i--) {
            long long billetesDisponibles = temp[i];
            long long billetesPosibles   = (long long)montoRestante / values[i];

            long long take = min(billetesPosibles, billetesDisponibles);

            montoRestante = montoRestante - (int)(take * values[i]);
            used[i]  = (int)take;
            temp[i]  = temp[i] - take;
        }

        bool noSePudoCompletar = (montoRestante != 0);
        if (noSePudoCompletar == true) {
            return {-1};
        }

        notes = temp;
        return used;
    }
};

int main() {
    ATM atm;

    vector<int> billetesADepositar = {0, 0, 1, 2, 1};
    atm.deposit(billetesADepositar);

    int montoARetirar = 600;
    vector<int> resultado = atm.withdraw(montoARetirar);

    bool retiroFallido = (resultado.size() == 1 && resultado[0] == -1);

    if (retiroFallido == true) {
        cout << "Retiro fallido: -1" << endl;
    } else {
        int totalBilletes = (int)resultado.size();
        for (int i = 0; i < totalBilletes; i++) {
            cout << resultado[i] << " ";
        }
        cout << endl;
    }

    return 0;
}
