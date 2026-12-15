exec naluno (20XXXXXXXX);

--Escreva um comando que mostre quantos livros de Informática existem com preço de tabela superior a 25 euros. O resultado deve ser semelhante ao que se segue.

SELECT COUNT(*) as "Total livros de Informática"
FROM livros
WHERE UPPER(genero) = 'INFORMÁTICA'
  AND preco_tabela > 25;

EXEC SQLCHECK('FEVWOFPCULRBHZL');

SELECT COUNT(*) AS "Total de Livros",
       ROUND(AVG(preco_tabela), 2) AS "Preço Médio",
       SUM(unidades_vendidas) AS "Total de livros vendidos"
FROM livros
WHERE UPPER(genero) IN ('ROMANCE', 'POLICIAL');

EXEC SQLCHECK('FEJLKUNDMISOIMK');

SELECT genero, COUNT(*) as "Num. Livros"
FROM livros
GROUP BY genero
ORDER BY COUNT(*), genero;

EXEC SQLCHECK('FEHTQIEELYUPJVM');

SELECT livros.titulo,
       MAX(contem.preco_unitario) AS "P_MAIS_ALTO",
       MIN(contem.preco_unitario) AS "P_MAIS_BAIXO",
       ROUND(AVG(contem.preco_unitario), 1) AS "P_MEDIO"
FROM livros, contem, vendas
WHERE livros.codigo_livro = contem.codigo_livro
  AND contem.codigo_venda = vendas.codigo_venda
  AND UPPER(livros.genero) LIKE 'AVENTURA%'
  AND TO_CHAR(vendas.data_venda, 'MM-YYYY') = '12-2023'
GROUP BY livros.titulo
ORDER BY MAX(contem.preco_unitario), livros.titulo;

EXEC SQLCHECK('FEFYIXKFRQYPKRB');

--Para cada género, encontre a diferença entre os preços de tabela mais alto e mais baixo dos livros de cada género. 
--Mostre também o número de livros. Ordene pelo género.

SELECT genero,
       MAX(preco_tabela) - MIN(preco_tabela) AS "DIF_PRECOS",
       COUNT(*) AS "N_LIVROS"
FROM livros
GROUP BY genero
ORDER BY genero;

EXEC SQLCHECK('FEMTUDAGMJORLYW');

--Para cada livro com preco de tabela superior a 50 euros, mostre o seu preço de tabela, quantos livros foram vendidos no ano de 2025, a receita esperada 
--(por vender o livro ao preço de tabela) e a receita efectivamente realizada (receita obtida através da venda do livro a um preço diferente do preço de tabela)
--. Ordene pelo titulo

SELECT livros.titulo,
       livros.preco_tabela as "PRECO",
       SUM(contem.quantidade) AS "NUM_VENDIDOS",
       SUM(contem.quantidade * livros.preco_tabela) AS "REC_ESPERADA",
       SUM(contem.quantidade * contem.preco_unitario) AS "REC_EFECTIVA"
FROM livros, contem, vendas
WHERE livros.codigo_livro = contem.codigo_livro
  AND contem.codigo_venda = vendas.codigo_venda
  AND livros.preco_tabela > 50
  AND TO_CHAR(vendas.data_venda, 'YYYY') = '2025'
GROUP BY livros.titulo, livros.preco_tabela
ORDER BY livros.titulo;

EXEC SQLCHECK('FEUHRWEHLKMFMHQ');

SELECT genero,
       CEIL(AVG(preco_tabela)) AS "Preço Médio"
FROM livros
GROUP BY genero
HAVING COUNT(*) > 10
ORDER BY "Preço Médio" ASC, genero DESC;

EXEC SQLCHECK('FELZBJWIKNWLNKA');

SELECT autores.nome,
       MIN(livros.preco_tabela) AS "Preco do Mais Barato"
FROM autores, livros
WHERE autores.codigo_autor = livros.codigo_autor
GROUP BY autores.nome
HAVING MIN(livros.preco_tabela) >= 40
ORDER BY "Preco do Mais Barato", autores.nome;

EXEC SQLCHECK('FELGVJUJEECZOFA');

SELECT clientes.nome,
       SUM(contem.quantidade) AS "N.Livros",
       ROUND(AVG(contem.preco_unitario), 2) AS "Preco Medio",
       COUNT(DISTINCT livros.codigo_autor) AS "N.Autor Diferent"
FROM clientes, vendas, contem, livros
WHERE clientes.codigo_cliente = vendas.codigo_cliente
  AND vendas.codigo_venda = contem.codigo_venda
  AND contem.codigo_livro = livros.codigo_livro
  AND UPPER(clientes.morada) LIKE '%LISBOA%'
GROUP BY clientes.nome
HAVING SUM(contem.quantidade) < 30
   AND AVG(contem.preco_unitario) > 24
   AND COUNT(DISTINCT livros.codigo_editora) > 1
ORDER BY clientes.nome;

EXEC SQLCHECK('FEOQNODKNSNUPXC');

SELECT autores.nome AS "NOME",
       CASE 
           WHEN livros.genero IS NULL THEN 'Não escreveu Livros'
           ELSE 'Escreveu ' || COUNT(*) || ' livros de ' || livros.genero
       END AS "Num.de Livros que escreveu"
FROM autores, livros
WHERE autores.codigo_autor = livros.codigo_autor(+)
  AND UPPER(autores.genero_preferido) LIKE 'ROMANCE%'
  AND (EXTRACT(YEAR FROM SYSDATE) - EXTRACT(YEAR FROM autores.data_nascimento)) > 50
GROUP BY autores.nome, livros.genero
ORDER BY 1, 2;
EXEC SQLCHECK('FEIPFSYLCQDAQIE')

exec naluno (20XXXXXXXX);



