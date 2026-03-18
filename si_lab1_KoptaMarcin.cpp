#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip> 

using namespace std;

double sigmoid(double x) {
    return 1.0 / (1.0 + exp(-x));
}

double sigmoid_pochodna(double x) {
    return x * (1.0 - x);
}

void druk_wagi(double tab[][4]) {
    for (int y = 0; y <= 1; y++) {
        for (int x = 0; x <= 3; x++)
            cout << fixed << setprecision(3) << tab[y][x] << " ";
        cout << endl;
    }
}

int main() {
    srand(time(0));

    double tab1[5] = { 1,1,0,0,1, };
    double tab2[5] = { 2,3,4,5,5, };
    double wyniki[5] = { 0,1,0,0,1, };

    double wagi_wejscie[2][4]; 
    double wagi_wyjscie[4];    
    double lr = 0.3; 

    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 4; j++)
            wagi_wejscie[i][j] = (rand() / (double)RAND_MAX) * 2 - 1;

    for (int j = 0; j < 4; j++)
        wagi_wyjscie[j] = (rand() / (double)RAND_MAX) * 2 - 1;

    cout << "Trenowanie..." << endl;

    for (int epoka = 0; epoka < 3000; epoka++) { 
        for (int n = 0; n < 6; n++) {
            double x1 = tab1[n];
            double x2 = (tab2[n] - 2.0) / 3.0; 
            double target = wyniki[n];

            double hidden[4];
            for (int j = 0; j < 4; j++) {
                hidden[j] = sigmoid(x1 * wagi_wejscie[0][j] + x2 * wagi_wejscie[1][j]);
            }

            double output = 0;
            for (int j = 0; j < 4; j++) output += hidden[j] * wagi_wyjscie[j];
            output = sigmoid(output);

            double error = target - output;

            double delta_output = error * sigmoid_pochodna(output);

            double delta_hidden[4];
            for (int j = 0; j < 4; j++)
                delta_hidden[j] = delta_output * wagi_wyjscie[j] * sigmoid_pochodna(hidden[j]);

            for (int j = 0; j < 4; j++) {
                wagi_wyjscie[j] += lr * delta_output * hidden[j];
                wagi_wejscie[0][j] += lr * delta_hidden[j] * x1;
                wagi_wejscie[1][j] += lr * delta_hidden[j] * x2;
            }
        }
    }

    double liczba1, liczba2;
    cout << "Czy student chodzil na zajecia? (1/0): "; cin >> liczba1;
    cout << "Jaka student otrzymal ocene (2-5): "; cin >> liczba2;

    double x1 = liczba1;
    double x2 = (liczba2 - 2.0) / 3.0;

    double hidden[4];
    for (int j = 0; j < 4; j++)
        hidden[j] = sigmoid(x1 * wagi_wejscie[0][j] + x2 * wagi_wejscie[1][j]);

    double output = 0;
    for (int j = 0; j < 4; j++) output += hidden[j] * wagi_wyjscie[j];
    output = sigmoid(output);

    cout << "Student otrzymal zaliczenie? "
        << ((output > 0.5) ? "TAK" : "NIE")
        << " (pewnosc: " << fixed << setprecision(4) << output << ")" << endl;

    return 0;
}