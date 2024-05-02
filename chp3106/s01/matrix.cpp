#include <iostream>
#include <fstream>
#include <array>
#include <string>
using std::array, std::cout, std::endl, std::cin, std::string;

class Matrix {
    array<array<double, 2>, 2> values;
public:
    Matrix(double a11, double a12, double a21, double a22) :
        values({ {{a11, a12}, {a21, a22}} })
    {}
    Matrix(): Matrix(0,0,0,0) {}
    const double& coeff(int i, int j) const {                           //Function for reading the coefficients
        return values.at(i).at(j);
    }
    double& coeff(int i, int j) {                                       //Function for modifying the coefficients
        return values.at(i).at(j);
    }

    bool load(const char& name){                                        //Function for loading a file into a matrix
        std::string fileName = std::string() + name + ".mat";
        std::ifstream file(fileName);
        if (file.good()){                                               //File opened
            for (int i = 0; i < 2; i++){
                for (int j = 0; j < 2; j++){
                    if (!(file >> values.at(i).at(j))){
                        file.close();
                        return false;
                    }
                }
            }
            return true;
        } else {                                                        //File could not be opened
            cout << "ERROR: could not open " << fileName << endl;
            return false;
        }
    }

    Matrix& operator += (const Matrix& other) {                         //Overloading the += operator
        for (int i = 0; i < 2; i++){
            for (int j = 0; j < 2; j++){
                this->coeff(i, j) += other.coeff(i, j);
            }
        }
        return *this;
    }

    Matrix& operator -= (const Matrix& other) {                         //Overloading the -= operator
        for (int i = 0; i < 2; i++){
            for (int j = 0; j < 2; j++){
                this->coeff(i, j) -= other.coeff(i, j);
            }
        }
        return *this;
    }

    Matrix& operator *= (const Matrix& other) {                         //Overloading the *= operator
        Matrix r;
        for (int i = 0; i < 2; i++){
            for(int j = 0; j < 2; j++){
                r.coeff(i,j) = (this->coeff(i, 0) * other.coeff(0, j)) + (this->coeff(i,1) * other.coeff(1, j));
            }
            
        }
        *this = r;
        return *this;
    }
};

std::ostream& operator << (std::ostream& output, const Matrix& mat) {   //Overloading cout operator
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            output << mat.coeff(i, j);
            if (j != 1){
                output << ' ';
            }
        }
        if (i == 0){
            output << endl;
        }
    }
    return output;
}

std::istream& operator >> (std::istream& input, Matrix& mat){           //Overloading cin operator
    for (int i = 0; i < 2; i++){
        for (int j = 0; j < 2; j++){
            input >> mat.coeff(i, j);
        }
    }
    return input;
}

int main(int argc, char* argv[]) {

    if (argc != 2) {
        cout << "ERROR : program must be run with one formula in arguments (only)" << endl;
        return 1;
    }
    string formula = argv[1];
    cout << "Formula : " << formula << endl;

    Matrix res;
    if (not res.load(formula[0])) { return 1; }
    
    string op;
    Matrix mat;
    for (const char& c: formula.substr(1)) {
        if (c == '+') { op = c; } 
        else if (c == '-') { op = c; } 
        else if (c == '*') { op = c; } 
        else { 
            if (not mat.load(c)) { return 1; } 
            if (op == "+") { res += mat; }
            if (op == "-") { res -= mat; }
            if (op == "*") { res *= mat; }
        }
    }
    cout << "Result :" << endl 
         << res << endl;
}