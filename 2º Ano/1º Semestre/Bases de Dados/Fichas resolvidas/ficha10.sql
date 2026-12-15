-- Q3: SEQUÊNCIA
CREATE SEQUENCE exp_sequencia;                    -- cria a sequência (começa em 1, incremento 1)
SELECT exp_sequencia.CURRVAL FROM DUAL;           -- ERRO ORA-08002: CURRVAL ainda não definido nesta sessão (é preciso um NEXTVAL antes)
SELECT exp_sequencia.NEXTVAL FROM DUAL;           -- devolve 1 (primeiro valor)
SELECT exp_sequencia.NEXTVAL FROM DUAL;           -- devolve 2
SELECT exp_sequencia.NEXTVAL FROM DUAL;           -- devolve 3
SELECT exp_sequencia.CURRVAL FROM DUAL;           -- devolve 3 (último valor gerado, sem avançar)
DROP SEQUENCE exp_sequencia;                      -- elimina a sequência

-- Q4
CREATE TABLE EDITORAS_BACKUP AS SELECT * FROM EDITORAS;

-- Q5 (só o que a original tiver e que o CTAS não copiou; confirma com a query acima)
ALTER TABLE EDITORAS_BACKUP ADD CONSTRAINT PK_EDITORAS_BACKUP PRIMARY KEY (CODIGO_EDITORA);
ALTER TABLE EDITORAS_BACKUP ADD CONSTRAINT UK_EDITORAS_BACKUP UNIQUE (N_CONTRIBUINTE);

-- Q6
CREATE SEQUENCE seq_editback
  START WITH 11 INCREMENT BY 1 NOMAXVALUE NOCYCLE;

-- Q7 (sem FAX, pois a tabela não o tem)
INSERT INTO EDITORAS_BACKUP (CODIGO_EDITORA, NOME, N_CONTRIBUINTE, MORADA, TELEFONE)
VALUES (seq_editback.NEXTVAL, 'D.Quixote', 901111111,
        'Rua Cidade de Córdova, n.2 2610-038 Alfragide, Portugal', '707252252');

-- Q8
INSERT INTO EDITORAS_BACKUP (CODIGO_EDITORA, NOME, N_CONTRIBUINTE, MORADA, TELEFONE)
VALUES (seq_editback.NEXTVAL, 'Almedina', 901212121,
        'Rua Fernandes Tomás, n.º 76 a 80, 3000-167 Coimbra, Portugal', '239851903');

-- Q9
SELECT seq_editback.CURRVAL FROM DUAL;   -- 12
SELECT seq_editback.NEXTVAL FROM DUAL;   -- 13
SELECT seq_editback.CURRVAL FROM DUAL;   -- 13

-- Q10
DROP SEQUENCE seq_editback;

-- Q11
CREATE TABLE LIVROS_BACKUP AS SELECT * FROM LIVROS;

-- Q12
CREATE VIEW LIVROS_INFORMATICA AS
SELECT * FROM LIVROS_BACKUP WHERE GENERO = 'Informática';

-- Q13
-- 1) Insere na tabela base LIVROS_BACKUP através da vista (as restantes colunas ficam NULL).
--    O livro é visível na vista. (Falha com ORA-01400 se alguma coluna omitida for NOT NULL.)
INSERT INTO livros_informatica (codigo_livro, titulo, isbn, genero)
VALUES (500, 'Uma noite de Verão', '8000000001', 'Informática');

-- 2) Insere com sucesso na tabela base, mas o género é 'Romance', logo NÃO aparece na vista.
--    Isto acontece porque a vista não tem WITH CHECK OPTION.
INSERT INTO livros_informatica (codigo_livro, titulo, isbn, genero)
VALUES (501, 'O céu é azul', '8000000002', 'Romance');

-- 3) Insere diretamente na tabela; como é 'Informática', aparece também na vista.
INSERT INTO livros_backup (codigo_livro, codigo_editora, codigo_autor, titulo, isbn, genero)
VALUES (502, 2, 2, 'Longe de tudo', '8000000003', 'Informática');

-- Q14
DELETE FROM LIVROS_BACKUP WHERE CODIGO_LIVRO IN (500, 501, 502);

-- Q15
DROP VIEW LIVROS_INFORMATICA;

-- Q16
CREATE VIEW AUTOR_LIVRO AS
SELECT UPPER(A.NOME) AS NOME, UPPER(L.TITULO) AS TITULO
FROM AUTORES A, LIVROS_BACKUP L
WHERE A.CODIGO_AUTOR = L.CODIGO_AUTOR;

-- Q17
SELECT * FROM AUTOR_LIVRO;

-- Q18
DELETE FROM LIVROS_BACKUP;

-- Q19: a vista devolve 0 linhas (a vista não guarda dados, reflete a tabela base)
SELECT * FROM AUTOR_LIVRO;

-- Q20
DROP TABLE LIVROS_BACKUP;

-- Q21: ERRO ORA-04063 (a vista ficou INVALID, pois a tabela base já não existe)
SELECT * FROM AUTOR_LIVRO;

-- Q22
CREATE VIEW LIVROS_VENDIDOS AS
SELECT LJ.NOME AS NOME_LOJA, L.TITULO AS TITULO, A.NOME AS NOME_AUTOR,
       SUM(C.QUANTIDADE) AS QUANTIDADE_VENDIDA
FROM LOJAS LJ, VENDAS V, CONTEM C, LIVROS L, AUTORES A
WHERE LJ.CODIGO_LOJA = V.CODIGO_LOJA
  AND V.CODIGO_VENDA = C.CODIGO_VENDA
  AND C.CODIGO_LIVRO = L.CODIGO_LIVRO
  AND L.CODIGO_AUTOR = A.CODIGO_AUTOR
GROUP BY LJ.CODIGO_LOJA, LJ.NOME, L.CODIGO_LIVRO, L.TITULO, A.CODIGO_AUTOR, A.NOME
ORDER BY QUANTIDADE_VENDIDA DESC, TITULO, NOME_LOJA;

-- Q23
SELECT TABLE_NAME FROM USER_TABLES;

-- Q24
SELECT * FROM USER_CONSTRAINTS WHERE TABLE_NAME = 'CONTEM';