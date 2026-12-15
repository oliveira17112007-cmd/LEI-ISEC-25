function T = regra_trapezios(f, a, b, n)
% f: função anónima, ex: @(x) x.^2
% a, b: limites de integração
% n: número de subintervalos

h = (b - a) / n;
x = a;
s = 0;

for i = 1:(n-1)
    x = x + h;
    s = s + f(x);
end

T = (h / 2) * (f(a) + 2*s + f(b));
end