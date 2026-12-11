clear; clc; close all;
N = 31;


g1 = gold(7, 14, N);  
g2 = gold(8, 9, N);    


a = 1 - 2*g1;
b = 1 - 2*g2;

fprintf('Код 1 (X=7, Y=14): %s\n', sprintf('%d', g1));
fprintf('Код 2 (X=8, Y=9):  %s\n\n', sprintf('%d', g2));


r = zeros(1, N + 1);
fprintf('Сдвиг | Последовательность              | Автокорреляция\n');
fprintf('------+---------------------------------+------------------\n');
for k = 0:N
    num = sum(a .* circshift(a, k));
    r(k + 1) = num / N;
    fprintf('%5d | %s | %3d/%d (%+.4f)\n', k, sprintf('%d', circshift(g1, k)), num, N, r(k + 1));
end


[ra, lag] = xcorr(a, a, 'coeff');
[rc, lagc] = xcorr(a, b, 'coeff');

fprintf('\n--- Сравнение с C ---\n');
fprintf('xcorr автокорреляция (lag=0):        %+.4f\n', ra(lag == 0));
fprintf('xcorr взаимная корреляция (lag=0):   %+.4f (в C: %d/%d)\n', rc(lagc == 0), sum(a .* b), N);
if exist('autocorr', 'file')
    ac = autocorr(a(:), 'NumLags', 30);
    fprintf('autocorr (lag=0):                    %+.4f\n', ac(1));
end


ones_cnt = sum(g1);
zeros_cnt = N - ones_cnt;
runs = zeros(1, N);
for i = 1:N
    if g1(i) == g1(mod(i - 2, N) + 1), continue; end
    len = 1;
    while len < N && g1(mod(i - 1 + len, N) + 1) == g1(i)
        len = len + 1;
    end
    runs(len) = runs(len) + 1;
end

fprintf('\n--- Проверка свойств ---\n');
fprintf('1) Сбалансированность: единиц = %d, нулей = %d -> %s\n', ...
    ones_cnt, zeros_cnt, string(abs(ones_cnt - zeros_cnt) <= 1));
fprintf('2) Цикличность (всего серий: %d):\n', sum(runs));
for len = 1:5
    fprintf('   длина %d: %d (%.2f%%)\n', len, runs(len), 100 * runs(len) / sum(runs));
end
fprintf('3) Корреляция (R(k) = -1/%d для k=1..%d): %s\n', ...
    N, N - 1, string(all(abs(r(2:N) + 1/N) < 1e-12)));


fig = figure('Color', 'w', 'Name', 'Автокорреляция последовательности Голда');
if isprop(fig, 'Theme')
    fig.Theme = 'light';
end

subplot(2, 1, 1);
stem(0:N, r, 'filled', 'LineWidth', 1.2, 'Color', [0.00 0.45 0.74]);
grid on;
xlim([-1 N + 1]); ylim([-0.2 1.15]);
xlabel('Задержка (lag), бит', 'Color', 'k');
ylabel('R_{cyc}', 'Color', 'k');
title('Циклическая автокорреляция (X=7, Y=14)', 'Color', 'k');
set(gca, 'Color', 'w', 'XColor', 'k', 'YColor', 'k');

subplot(2, 1, 2);
stem(lag, ra, 'filled', 'LineWidth', 1.2, 'Color', [0.15 0.55 0.35]);
grid on;
xlim([-30 30]); ylim([-0.3 1.15]);
xlabel('Задержка (lag), бит', 'Color', 'k');
ylabel('R_{auto}', 'Color', 'k');
title('Линейная автокорреляция xcorr (X=7, Y=14)', 'Color', 'k');
set(gca, 'Color', 'w', 'XColor', 'k', 'YColor', 'k');


function g = gold(x, y, N)
    rx = dec2bin(x, 5) - '0';
    ry = dec2bin(y, 5) - '0';
    g = zeros(1, N);
    for i = 1:N
        g(i) = xor(rx(5), ry(5));
        rx = [xor(rx(2), rx(5)), rx(1:4)];
        ry = [xor(ry(2), ry(5)), ry(1:4)];
    end
end
