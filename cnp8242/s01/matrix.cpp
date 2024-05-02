#include <array>
#include <fstream>
#include <iostream>
using std::array, std::cout, std::endl, std::cin;

class Matrix {
  array<array<double, 2>, 2> values;

public:
  Matrix(double a11, double a12, double a21, double a22)
      : values({{{a11, a12}, {a21, a22}}}) {}
  Matrix() : Matrix(0, 0, 0, 0) {}

  const double &coeff(const int &i, const int &j) const {
    return values.at(i).at(j);
  }

  double &coeff(const int &i, const int &j) { return values.at(i).at(j); }

  bool load(const char &name) {
    std::string file_name = std::string() + name + ".mat";
    std::ifstream file(file_name);
    if (!file) {
      std::cout << "ERROR : could not open " << file_name << std::endl;
      return false;
    }
    for (int i = 0; i < 2; ++i) {
      for (int j = 0; j < 2; ++j) {
        file >> values.at(i).at(j);
      }
    }

    return true;
  }

  Matrix &operator+=(const Matrix &other) {
    for (int i = 0; i < 2; ++i) {
      for (int j = 0; j < 2; ++j) {
        values.at(i).at(j) += other.values.at(i).at(j);
      }
    }
    return *this;
  }

  Matrix &operator-=(const Matrix &other) {
    for (int i = 0; i < 2; ++i) {
      for (int j = 0; j < 2; ++j) {
        values.at(i).at(j) -= other.values.at(i).at(j);
      }
    }
    return *this;
  }

  Matrix &operator*=(const Matrix &other) {
    array<array<double, 2>, 2> new_values = {0, 0, 0, 0};
    for (int i = 0; i < 2; ++i) {
      for (int j = 0; j < 2; ++j) {
        for (int k = 0; k < 2; ++k) {
          new_values.at(i).at(j) +=
              values.at(i).at(k) * other.values.at(k).at(j);
        }
      }
    }
    values = new_values;
    return *this;
  }
};

std::ostream &operator<<(std::ostream &os, const Matrix &mat) {
  for (int i = 0; i < 2; ++i) {
    for (int j = 0; j < 2; ++j) {
      os << mat.coeff(i, j);
      if (j != 1) {
        os << " ";
      }
    }
    if (i != 1) {
      os << "\n";
    }
  }
  return os;
}

std::istream &operator>>(std::istream &is, Matrix &mat) {
  for (int i = 0; i < 2; ++i) {
    for (int j = 0; j < 2; ++j) {
      is >> mat.coeff(i, j);
    }
  }
  return is;
}

#include <iostream>
#include <string>
using std::cout, std::endl, std::string;

int main(int argc, char *argv[]) {

  if (argc != 2) {
    cout << "ERROR : program must be run with one formula in arguments (only)"
         << endl;
    return 1;
  }
  string formula = argv[1];
  cout << "Formula : " << formula << endl;

  Matrix res;
  if (not res.load(formula[0])) {
    return 1;
  }

  string op;
  Matrix mat;
  for (const char &c : formula.substr(1)) {
    if (c == '+') {
      op = c;
    } else if (c == '-') {
      op = c;
    } else if (c == '*') {
      op = c;
    } else {
      if (not mat.load(c)) {
        return 1;
      }
      if (op == "+") {
        res += mat;
      }
      if (op == "-") {
        res -= mat;
      }
      if (op == "*") {
        res *= mat;
      }
    }
  }
  cout << "Result :" << endl << res << endl;
}
