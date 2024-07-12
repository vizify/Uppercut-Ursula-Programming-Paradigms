import os
import subprocess

#compile c++ program + check 
if not os.path.exists("matrix.exe"):
    compile_result = subprocess.run(["g++", "-std=c++17", "-Wall", "-Wextra", "-Wpedantic", "matrix.cpp", "-o", "matrix.exe"])
    if compile_result.returncode != 0:
        raise RuntimeError("Compilation of matrix.cpp failed")

def write_matrix_to_file(matrix, filename):
    with open(filename, 'w') as f:
        for row in matrix:
            f.write(" ".join(map(str, row)) + "\n")

def computeMatrix(formula, **kwargs):
    # .mat files
    for name, matrix in kwargs.items():
        write_matrix_to_file(matrix, f"{name}.mat")
    
    #c++ computation
    result = subprocess.run(["./matrix.exe", formula], capture_output=True, text=True)
    
    if result.returncode != 0:
        raise RuntimeError(f"Execution of matrix.exe failed: {result.stderr}")
    
    output = result.stdout.strip()
    return output

