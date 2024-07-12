import os
import subprocess

#compile c++ program
if not os.path.exists("matrix.exe"):
    compile_result = subprocess.run(["g++", "-std=c++17", "-Wall", "-Wextra", "-Wpedantic", "matrix.cpp", "-o", "matrix.exe"])
    if compile_result.returncode != 0:
        raise RuntimeError("Compilation of matrix.cpp failed")

def write_matrix_to_file(matrix, filename):
    with open(filename, 'w') as f:
        for row in matrix:
            f.write(" ".join(map(str, row)) + "\n")

def computeMatrix(formula, **kwargs):
    # Write matrices to .mat files
    for name, matrix in kwargs.items():
        write_matrix_to_file(matrix, f"{name}.mat")
    
    # Run the C++ program with the given formula
    result = subprocess.run(["./matrix.exe", formula], capture_output=True, text=True)
    
    if result.returncode != 0:
        raise RuntimeError(f"Execution of matrix.exe failed: {result.stderr}")
    
    # Capture the result from the console output
    output = result.stdout.strip()
    return output

if __name__ == "__main__":
    # Example usage
    A = [[1, 2], [3, 4]]
    B = [[0, 1], [1, 0]]
    result = computeMatrix("A*B", A=A, B=B)
    print(result)
