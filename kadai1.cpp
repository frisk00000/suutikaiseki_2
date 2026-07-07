#include <iostream>
#include <fstream>
#include <cmath>
using namespace std;

double f1(double x) { return 3 * x * x + 2 * x + 1; }
double f2(double x) { return sin(M_PI / 2 * x); }
double f3(double x) { return 2 * x + 1; }
double f4(double x) { return sin(M_PI * x); }

void integrate(double (*f)(double), double a, double b, double true_value, int limit,
               const string &label, ofstream &file)
{
    double h, T, L, midsum;

    h = b - a;
    T = h / 2 * (f(a) + f(b));
    L = f(a) * h;
    cout << "N = 1, T = " << T << ", L = " << L
         << ", Relative Error T = " << (T - true_value) / true_value
         << ", Relative Error L = " << (L - true_value) / true_value << endl;
    file << label << ",0,1,"
         << abs((T - true_value) / true_value) << ","
         << abs((L - true_value) / true_value) << "\n";

    for (int n = 1; n < limit; n++)
    {
        int N = pow(2, n);
        h = (b - a) / N;

        midsum = 0;
        for (int j = 0; j < N / 2; j++)
            midsum += f(a + (2 * j + 1) * h);
        T = T / 2 + h * midsum;

        double Lsum = 0;
        for (int j = 0; j < N; j++)
            Lsum += f(a + j * h) * h;
        L = Lsum;

        cout << "N = " << N << ", T = " << T << ", L = " << L
             << ", Relative Error T = " << (T - true_value) / true_value
             << ", Relative Error L = " << (L - true_value) / true_value << endl;
        file << label << "," << n << "," << N << ","
             << abs((T - true_value) / true_value) << ","
             << abs((L - true_value) / true_value) << "\n";
    }
}

int main()
{
    int limit;
    cout << "Enter the number of limit: ";
    cin >> limit;

    ofstream file("errors.csv");
    file << "func,n,N,err_T,err_L\n";

    cout << "\n--- f(x) = 3x^2 + 2x + 1, [0,1], true = 3 ---" << endl;
    integrate(f1, 0, 1, 3.0, limit, "3x2+2x+1", file);

    cout << "\n--- f(x) = sin(pi/2 * x), [0,1], true = 2/pi ---" << endl;
    integrate(f2, 0, 1, 2.0 / M_PI, limit, "sin(pi/2*x)", file);

    cout << "\n--- f(x) = 2x + 1, [0,1], true = 2 ---" << endl;
    integrate(f3, 0, 1, 2.0, limit, "2x+1", file);

    cout << "\n--- f(x) = sin(pi * x), [0,1], true = 2/pi ---" << endl;
    integrate(f4, 0, 1, 2.0 / M_PI, limit, "sin(pi*x)", file);
}
