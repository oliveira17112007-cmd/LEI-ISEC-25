function [prog_2, reg_2, prog_3, reg_3, cent_3, d_segunda] = diferencas_finitas(f, xk, h)
% Fórmulas em 2 pontos
prog_2 = (f(xk + h) - f(xk)) / h;
reg_2 = (f(xk) - f(xk - h)) / h;

% Fórmulas em 3 pontos
prog_3 = (-3*f(xk) + 4*f(xk + h) - f(xk + 2*h)) / (2*h);
reg_3 = (f(xk - 2*h) - 4*f(xk - h) + 3*f(xk)) / (2*h);
cent_3 = (f(xk + h) - f(xk - h)) / (2*h);

% 2ª Derivada
d_segunda = (f(xk + h) - 2*f(xk) + f(xk - h)) / (h^2);
end