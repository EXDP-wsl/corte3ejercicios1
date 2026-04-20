#include <iostream>
#include <string>
using namespace std;

class Clock {
    int minutes;

public:
    Clock(int h, int m) {
        int totalMinutos = (h * 60) + m;
        int minutosPorDia = 24 * 60;

        minutes = totalMinutos % minutosPorDia;

        bool esNegativo = (minutes < 0);
        if (esNegativo == true) {
            minutes = minutes + minutosPorDia;
        }
    }

    string toString() {
        int horas    = minutes / 60;
        int minutos  = minutes % 60;

        char buffer[6];
        sprintf(buffer, "%02d:%02d", horas, minutos);

        string resultado = string(buffer);
        return resultado;
    }

    Clock add(int m) {
        int nuevosMinutos = minutes + m;
        Clock nuevoReloj(0, nuevosMinutos);
        return nuevoReloj;
    }
};

int main() {
    Clock c(10, 30);

    string horaInicial = c.toString();
    cout << horaInicial << endl;

    int minutosASumar = 40;
    c = c.add(minutosASumar);

    string horaFinal = c.toString();
    cout << horaFinal << endl;

    return 0;
}
