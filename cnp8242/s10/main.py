from matrix import computeMatrix    # automatically compile C++ program, if not done already

A = [[1, 2], [3, 4]]
B = [[0, 1], [1, 0]]

result = computeMatrix("A*B", A=A, B=B)
print(result)