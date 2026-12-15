import numpy as np

R1 = 1000
R2 = 2000
R3 = 3000
R4 = 4000
R5 = 5000
R6 = 6000
V1 = 1
V2 = 2

A = np.array([
    [0, 0, R6, -R1, -R2, 0],
    [-R3, R4, 0, R1, 0, 0],
    [0, -R4, 0, 0, R2, -1],
    [1, 0, 1, 1, 0, 0],
    [0, 1, 0, -1, 1, 0],
    [0, 0, 1, 0, 1, 0]
])

b = np.array([0, -V1-V2, -V1, 0, 0, 0])

# Resolver sistema
x = np.linalg.solve(A, b)
I2, I3, I4, I5, I6, V1, V2 = x

print(f"I2 = {I2:.4f} mA")
print(f"I3 = {I3:.4f} mA")
print(f"I4 = {I4:.4f} mA")
print(f"I5 = {I5:.4f} mA")
print(f"I6 = {I6:.4f} mA")
print(f"V1 = {V1:.4f} V")
print(f"V2 = {V2:.4f} V")
