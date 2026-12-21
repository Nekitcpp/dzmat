#include <iostream>
#include <vector>

using namespace std;

vector<double> calculate_coeffs(
    const vector<double>& X,
    const vector<double>& Y)
{
    int n = X.size();

    vector<double> div_diff = Y;
    vector<double> a = { div_diff[0] };

    for (int k = 1; k < n; k++)
    {
        for (int i = 0; i < n - k; i++)
        {
            div_diff[i] =
                (div_diff[i + 1] - div_diff[i]) /
                (X[i + k] - X[i]);
        }

        div_diff.pop_back();
        a.push_back(div_diff[0]);
    }

    return a;
}

double newton_interpolate(
    const vector<double>& X,
    const vector<double>& Y,
    double x_to_find)
{
    vector<double> a = calculate_coeffs(X, Y);

    cout << "Coefficients: ";

    for (int i = 0; i < a.size(); i++)
    {
        cout << a[i] << " ";
    }

    cout << endl;

    double result = 0;
    double multiplier = 1;

    int n = X.size();

    for (int i = 0; i < n; i++)
    {
        result += a[i] * multiplier;
        multiplier *= (x_to_find - X[i]);
    }

    return result;
}

int main()
{
    vector<double> X = { -2, 0, 1, 3 };
    vector<double> Y = { -1, -1, 2, 14 };

    double x = 2;

    double result = newton_interpolate(X, Y, x);

    cout << "P(" << x << ") = " << result << endl;

    return 0;
}

/*
2.2 Задание.

В Python для создания независимой копии списка используется команда:

div_diff = Y[:]

В C++ для копирования вектора используется команда:
vector<double> div_diff = Y;

При выполнении данной команды создаётся независимая копия вектора Y. Изменение элементов вектора div_diff не влияет на исходный вектор Y.

Вывод: алгоритм первой интерполяционной формулы Ньютона реализован на языке C++. Результат программного вычисления совпадает с ручным решением.
*/