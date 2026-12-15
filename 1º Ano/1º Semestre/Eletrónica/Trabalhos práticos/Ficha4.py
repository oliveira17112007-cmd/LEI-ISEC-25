R1= 1000
R2= 1000
R3= 500
R4 = 1000
R5 = 100
R6 = 400
R7 = 2000
R8 = 1000
R9 = 1000

R78 = R7+R8
R23456 = R2+R3+R4+R5+R6
R2345678 = 1/((1/R23456)+(1/R78))
Rtotal= R1+R2345678+R9
print("O resultado em ohm é: ", Rtotal)