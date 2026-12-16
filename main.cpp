#include <fstream>
#include <iostream>
#include <string>

using namespace std;

double calcY(double x, int n) {
  double y = 0;

  if (x < 0) {
    for (int i = 0; i <= n; i++) {
      double p = 1;
      for (int j = 1; j <= n - 1; j++) {
        p *= (i - j);
      }
      y += p;
    }
  } else {
    for (int i = 1; i <= n - 2; i++) {
      y += (i - x) * (i - x);
    }
  }

  return y;
}

bool CheckValidParams(int n) { return n >= 3; }

bool CheckValidInput(double a, double b, double h) { return a < b && h > 0; }

#ifndef UNIT_TEST

int main() {
  int n;
  double a, b, h;

  cout << "Enter n (n >= 3): ";
  if (!(cin >> n) || !CheckValidParams(n)) {
    cout << "Error: n must be >= 3.\n";
    return 1;
  }

  cout << "Enter a and b: ";
  if (!(cin >> a >> b)) {
    cout << "Error: incorrect input.\n";
    return 1;
  }

  cout << "Enter step h: ";
  if (!(cin >> h) || !CheckValidInput(a, b, h)) {
    cout << "Error: need a < b and h > 0.\n";
    return 1;
  }

  char answer;
  cout << "Save results to file? (y/n): ";
  cin >> answer;

  ofstream fout;
  if (answer == 'y' || answer == 'Y') {
    string fileName;
    cout << "Enter file name: ";
    cin >> fileName;
    fout.open(fileName);
    if (!fout.is_open()) {
      cout << "Could not open file.\n";
    }
  }

  // x рахуємо через номер кроку, щоб не накопичувалась похибка
  int steps = (int)((b - a) / h + 1e-9);
  for (int k = 0; k <= steps; k++) {
    double x = a + k * h;
    double y = calcY(x, n);

    cout << "x = " << x << ", y = " << y << '\n';
    if (fout.is_open()) {
      fout << "x = " << x << ", y = " << y << '\n';
    }
  }

  if (fout.is_open()) {
    fout.close();
    cout << "Results saved to file.\n";
  }

  cout << "Goodbye! Thank you for using the program." << endl;
  return 0;
}

#endif
