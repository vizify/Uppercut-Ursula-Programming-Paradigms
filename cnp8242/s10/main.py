from matrix import computeMatrix    # automatically compile C++ program, if not done already

A = [[1, 2], [3, 4]]
B = [[0, 1], [1, 0]]
C = [[1,1], [1, 1]]

result = computeMatrix("A*B*C", A=A, B=B, C=C)
print(result)