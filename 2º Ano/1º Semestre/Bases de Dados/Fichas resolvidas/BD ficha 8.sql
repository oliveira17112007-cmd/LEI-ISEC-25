EXEC NALUNO( 20XXXXXXXX );

-- ex3
SELECT C.Nome                              AS NOME,
       L.Titulo                            AS TITULO,
       TO_CHAR(V.Data_Venda, 'DD-MM-YYYY') AS DATA_DA_VENDA
FROM CLIENTES C
JOIN VENDAS V  ON V.Codigo_Cliente = C.Codigo_Cliente
JOIN CONTEM CT ON CT.Codigo_Venda  = V.Codigo_Venda
JOIN LIVROS L  ON L.Codigo_Livro   = CT.Codigo_Livro
WHERE UPPER(TRIM(C.Morada)) LIKE '%, MOURA'
  AND V.Data_Venda = (SELECT MAX(V2.Data_Venda)
                      FROM VENDAS V2
                      WHERE V2.Codigo_Cliente = C.Codigo_Cliente)
ORDER BY C.Nome, L.Titulo;
EXEC SQLCHECK('FHWBSWSCMNKSKYN');

--ex 4
SELECT A.Nome   AS NOME,
       L.Titulo AS TITULO,
       (SELECT COUNT(*)
        FROM LIVROS L3
        JOIN EDITORAS E3 ON E3.Codigo_Editora = L3.Codigo_Editora
        WHERE L3.Codigo_Autor = A.Codigo_Autor
          AND UPPER(E3.Nome) = 'LEYA')    AS LIVROS_LEYA,
       (SELECT COUNT(*)
        FROM LIVROS L4
        WHERE L4.Codigo_Autor = A.Codigo_Autor) AS TOTAL_DE_LIVRO
FROM LIVROS L
JOIN AUTORES A  ON A.Codigo_Autor  = L.Codigo_Autor
JOIN EDITORAS E ON E.Codigo_Editora = L.Codigo_Editora
WHERE UPPER(E.Nome) = 'LEYA'
  AND L.Preco_Tabela = (SELECT MIN(L2.Preco_Tabela)
                        FROM LIVROS L2
                        JOIN EDITORAS E2 ON E2.Codigo_Editora = L2.Codigo_Editora
                        WHERE UPPER(E2.Nome) = 'LEYA');
EXEC SQLCHECK('FHJXDSVDOVZNLPX');

--ex 5
SELECT A.Nome AS NOME,
       SUM(CASE WHEN UPPER(TRIM(L.Genero)) = UPPER(TRIM(A.Genero_Preferido))
                THEN 1 ELSE 0 END) AS "Genero Preferido",
       COUNT(*)                    AS "Total de Livros"
FROM AUTORES A
JOIN LIVROS L ON L.Codigo_Autor = A.Codigo_Autor
GROUP BY A.Codigo_Autor, A.Nome, A.Genero_Preferido
HAVING COUNT(*) > 5
ORDER BY A.Nome;

EXEC SQLCHECK('FHYRJNSEXQQNMIZ');

--ex 6
SELECT 'O autor ' || A.Nome || ' escreveu '
       || (SELECT COUNT(*)
           FROM LIVROS L3
           JOIN EDITORAS E3 ON E3.Codigo_Editora = L3.Codigo_Editora
           WHERE L3.Codigo_Autor = A.Codigo_Autor
             AND UPPER(E3.Nome) = 'LEYA')
       || ' de '
       || (SELECT COUNT(*)
           FROM LIVROS L4
           WHERE L4.Codigo_Autor = A.Codigo_Autor)
       || ' livros para a editora Leya.' AS RESULTADO
FROM AUTORES A
WHERE EXISTS (SELECT 1
              FROM LIVROS L5
              JOIN EDITORAS E5 ON E5.Codigo_Editora = L5.Codigo_Editora
              WHERE L5.Codigo_Autor = A.Codigo_Autor
                AND UPPER(E5.Nome) = 'LEYA')
ORDER BY A.Nome;
EXEC SQLCHECK('FHCVLJRFNGFANAM');

--ex 7
SELECT 'top ' || n AS TOP,
       titulo      AS TITULO,
       soma        AS SOMA
FROM (SELECT ROW_NUMBER() OVER (ORDER BY SUM(C.Quantidade) DESC, L.Titulo) AS n,
             L.Titulo               AS titulo,
             SUM(C.Quantidade)      AS soma
      FROM LIVROS L
      JOIN CONTEM C ON C.Codigo_Livro = L.Codigo_Livro
      JOIN VENDAS V ON V.Codigo_Venda = C.Codigo_Venda
      WHERE V.Data_Venda > DATE '2025-01-10'
      GROUP BY L.Codigo_Livro, L.Titulo)
WHERE n <= 3
ORDER BY n;

EXEC SQLCHECK('FHEMLBVGUMMSOKC');

--ex 8
SELECT MES, VENDAS_DO_MES, VARIACAO_PERCENT
FROM (SELECT MES,
             VENDAS_DO_MES,
             ROUND((VENDAS_DO_MES - LAG(VENDAS_DO_MES) OVER (ORDER BY MES))
                   / NULLIF(LAG(VENDAS_DO_MES) OVER (ORDER BY MES), 0) * 100, 2) AS VARIACAO_PERCENT
      FROM (SELECT TO_CHAR(V.Data_Venda, 'YYYY/MM') AS MES,
                   SUM(C.Quantidade)                 AS VENDAS_DO_MES
            FROM VENDAS V
            JOIN CONTEM C ON C.Codigo_Venda = V.Codigo_Venda
            GROUP BY TO_CHAR(V.Data_Venda, 'YYYY/MM')))
WHERE VARIACAO_PERCENT < 50
ORDER BY MES;

EXEC SQLCHECK('FHNWPVJHJITGPJC');
