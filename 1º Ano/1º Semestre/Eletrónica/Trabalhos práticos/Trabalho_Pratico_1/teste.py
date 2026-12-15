import numpy as np

A = np.array([
    [2000, 0, 0, 1000, 0],
    [0, 3000, 0, 0, 2000],
    [0, 0, 0, 1000, 2000]
])

b = np.array([3.75, 8.75, 14])

# Resolver sistema
x = np.linalg.solve(A, b)

I2, I3, _, I5, I6 = x
I4 = 0.25  # dado

print(f"I2 = {I2:.4f} mA")
print(f"I3 = {I3:.4f} mA")
print(f"I4 = {I4:.4f} mA")
print(f"I5 = {I5:.4f} mA")
print(f"I6 = {I6:.4f} mA")
