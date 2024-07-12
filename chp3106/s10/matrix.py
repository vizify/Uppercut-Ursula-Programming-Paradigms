import os
def computeMatrix(formula, **kwargs):
    compile_command = '"g++ -std=c++17 -Wall -Wextra -Wpedantic matrix.cpp -o matrix.exe"'
    os.system(compile_command)
    def writeFile(matrix, filename):
        with open(filename, 'w') as file:
            for row in matrix:
                row_str = ' '.join(map(str,row))
                file.write(row_str+'\n')
    for matrix_name, matrix_data in kwargs.items():
        writeFile(matrix_data, f'{matrix_name}.mat')
        
    os.system(f"./matrix.exe {formula} --compression=12")
    
