exec naluno (20XXXXXXXX);

select titulo,autores.nome,genero ,paginas
from livros,autores
where livros.codigo_autor = autores.codigo_autor
and to_char(data_edicao, 'YYYY') = '2023'
and upper(autores.nome) like'%SANTOS%'
order by data_edicao,preco_tabela;

EXEC SQLCHECK('FDKZRRJCNNGAGKC');

select titulo as "Titulo",autores.nome, preco_tabela as "Preço",
to_char(data_edicao, 'DD Mon YYYY') as data_edicao
from livros,autores
where livros.codigo_autor = autores.codigo_autor
and trunc((sysdate-data_edicao)) < 90
order by titulo;

EXEC SQLCHECK('FDQVQBUEJUOPIPW');

select distinct titulo,preco_tabela,genero
from livros,contem,vendas,clientes
where vendas.codigo_venda = contem.codigo_venda
and contem.codigo_livro = livros.codigo_livro
and vendas.codigo_cliente = clientes.codigo_cliente
and data_venda between to_date('14-07-2024', 'DD-MM-YYYY') 
                    and to_date ('30-09-2025','DD_MM_YYYY')
and upper(morada) like '%COIMBRA%'
order by titulo;

EXEC SQLCHECK('FDFITVLFTISTJFN');

select distinct  to_char(data_edicao, 'YYYY-MM') as "ANO_MES",titulo
from livros,vendas,contem
where upper(genero) = 'ROMANCE'
and vendas.codigo_venda = contem.codigo_venda
and contem.codigo_livro = livros.codigo_livro
and to_char (data_venda, 'YYYY-MM') = to_char(data_edicao, 'YYYY-MM')
order by "ANO_MES", titulo;


EXEC SQLCHECK('FDDUVTYGQKOXKDO');

select genero,titulo as "Titulo",
        to_char(data_edicao,'DD-MM-YYYY') as data_edicao, 
        trunc(months_between (sysdate,data_edicao) /12) as "Num. de anos"
from livros,editoras,autores
where editoras.codigo_editora = livros.codigo_editora
and autores.codigo_autor = livros.codigo_autor
and genero in ('Policial','Aventura')
and upper(editoras.nome) = 'EDITORIAL PRESENÇA'
and genero = genero_preferido
order by  genero, titulo;

EXEC SQLCHECK('FDHHHXWIUZXXMRW');

exec naluno (20XXXXXXXX);

--Mostre quais os autores que editaram livros no Inverno de 2024, com menos de 100 páginas.
--Considere que o Inverno vai de 21 de Dezembro a 21 de Março. Ordene pelo nome e pelo titulo

SELECT DISTINCT autores.nome,genero_preferido, livros.titulo
FROM autores, livros
WHERE autores.codigo_autor = livros.codigo_autor
  AND livros.data_edicao BETWEEN TO_DATE('21-12-2024', 'DD-MM-YYYY')
                             AND TO_DATE('21-03-2025', 'DD-MM-YYYY')
  AND livros.paginas < 100
ORDER BY autores.nome, livros.titulo;

EXEC SQLCHECK('FDHWIHZHNFFLLML');

--Mostre o nome e a idade dos clientes que compraram livros num primeiro sábado do mês, após as 12h. Ordene pelo nome.

SELECT DISTINCT c.nome, c.idade
FROM clientes c, vendas v
WHERE c.codigo_cliente = v.codigo_cliente
  AND TO_CHAR(v.data_venda, 'D') = '7'
  AND TO_CHAR(v.data_venda, 'DD') <= '07'
  AND TO_CHAR(v.data_venda, 'HH24') >= '12'
ORDER BY c.nome;

EXEC SQLCHECK('FDAKPXLJDOILNNB');

--Mostre o nome e a idade dos clientes, com menos de 30 anos, que não compraram livros. Ordene pelo nome.

select clientes.nome, idade
from clientes,vendas
where idade < 30
and vendas.codigo_cliente = clientes.codigo_cliente
and total_venda = 0
order by clientes.nome;

SELECT nome, idade
FROM clientes
WHERE idade < 30
  AND codigo_cliente NOT IN (
      SELECT codigo_cliente 
      FROM vendas 
      WHERE codigo_cliente IS NOT NULL
  )
ORDER BY nome;

EXEC SQLCHECK('FDRNWQPKZJSDOZL');

--Mostre o nome dos autores que não tenham livros publicados, ou que tenham publicado livros apenas no ano passado . Utilize MINUS. Ordene pelo nome.

SELECT nome, genero_preferido
FROM autores
WHERE codigo_autor IN (
    -- 1. Autores sem livros publicados
    SELECT codigo_autor FROM autores
    MINUS
    SELECT codigo_autor FROM livros
    
    UNION
    
    -- 2. Autores com livros APENAS no ano passado
    (
        SELECT codigo_autor 
        FROM livros 
        WHERE EXTRACT(YEAR FROM data_edicao) = EXTRACT(YEAR FROM sysdate) - 1
        
        MINUS
        
        SELECT codigo_autor 
        FROM livros 
        WHERE EXTRACT(YEAR FROM data_edicao) <> EXTRACT(YEAR FROM sysdate) - 1
    )
)
ORDER BY nome;

EXEC SQLCHECK('FDWCPAULXOOOPYH');

SELECT TO_CHAR(SYSDATE, 'DDTH, Month, YYYY') AS "Data Atual",
       TO_CHAR(SYSDATE, 'HH24:MI:SS AM') AS "Hora Atual"
FROM DUAL;
EXEC SQLCHECK('FDSLHMYDUZDBHBF');















