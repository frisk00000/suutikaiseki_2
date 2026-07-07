#include <iostream>
#include <fstream>
#include <cmath>
#include <vector>
using namespace std;

double f(double x) { return sin(M_PI / 2 * x); }

int main()
{
    double a = 0.0, b = 1.0;
    double true_value = 2.0 / M_PI;
    int limit;

    cout << "Enter the number of limit: ";
    cin >> limit;

    ofstream file("errors2.csv");
    file << "n,N,err_T,err_L,err_S,err_R\n";

    vector<vector<double>> R(limit, vector<double>(limit, 0.0));

    double h = b - a;
    double T = h / 2 * (f(a) + f(b));
    double L = f(a) * h;
    R[0][0] = T;
    cout << "N = 1, T = " << T << ", L = " << L
         << ", Relative Error T = " << (T - true_value) / true_value
         << ", Relative Error L = " << (L - true_value) / true_value << endl;
    file << 0 << "," << 1 << ","
         << abs((T - true_value) / true_value) << ","
         << abs((L - true_value) / true_value) << ","
         << abs((T - true_value) / true_value) << ","
         << abs((R[0][0] - true_value) / true_value) << "\n";

    for (int n = 1; n < limit; n++)
    {
        int N = pow(2, n);
        h = (b - a) / N;

        double midsum = 0;
        for (int j = 0; j < N / 2; j++)
            midsum += f(a + (2 * j + 1) * h);
        double T_back = T;
        T = T / 2 + h * midsum;

        double Lsum = 0;
        for (int j = 0; j < N; j++)
            Lsum += f(a + j * h) * h;
        L = Lsum;

        double S = 4.0 / 3.0 * T - 1.0 / 3.0 * T_back;

        R[n][0] = T;
        for (int k = 1; k <= n; k++)
        {
            double p = pow(4.0, k);
            R[n][k] = (p * R[n][k - 1] - R[n - 1][k - 1]) / (p - 1);
        }

        cout << "N = " << N << ", T = " << T << ", L = " << L << ", S = " << S << ", R = " << R[n][n]
             << ", Relative Error T = " << (T - true_value) / true_value
             << ", Relative Error L = " << (L - true_value) / true_value
             << ", Relative Error S = " << (S - true_value) / true_value
             << ", Relative Error R = " << (R[n][n] - true_value) / true_value << endl;
        file << n << "," << N << ","
             << abs((T - true_value) / true_value) << ","
             << abs((L - true_value) / true_value) << ","
             << abs((S - true_value) / true_value) << ","
             << abs((R[n][n] - true_value) / true_value) << "\n";
    }
}
