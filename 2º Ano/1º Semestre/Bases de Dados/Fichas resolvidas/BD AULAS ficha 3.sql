EXEC NALUNO(20XXXXXXXX); 

--Mostre o título e o preço de tabela dos livros de Informática do autor Marta Fonseca . Ordene por titulo.

select titulo, preco_tabela
from livros,autores
where livros.codigo_autor = autores.codigo_autor
    and autores.nome = 'Marta Fonseca'
    and genero = 'Informática'
order by titulo;

EXEC SQLCHECK('FCCZPAOCIGQRFWJ');

CALL NALUNO ( 20XXXXXXXX  );


--Mostre o título e a morada dos livros de Aventuras escritos por autores de Portalegre. Ordene pelo titulo

select titulo,morada
from livros,autores
where livros.codigo_autor = autores.codigo_autor 
and genero = 'Aventura'
and morada like '%Portalegre'
order by titulo;

EXEC SQLCHECK('FCDOVORDVBDYGYC');

--Qual o nome e o ano da data de nascimento dos autores que escreveram livros do seu género preferido. Ordene pela data de nascimento e pelo nome.

select DISTINCT nome, to_char(data_nascimento,'yyyy') as "ANO_DE_NASCIMENTO"
from livros,autores
where livros.codigo_autor = autores.codigo_autor
and livros.genero = autores.genero_preferido
order by ANO_DE_NASCIMENTO, nome;

EXEC SQLCHECK('FCZNODMEIXEJHZJ');

--Mostre o título, o genero e o preço de tabela dos livros adquiridos por clientes de Lisboa. Ordene pelo Titulo.

select distinct titulo, genero, preco_tabela
from livros, clientes, vendas, contem
where clientes.codigo_cliente = vendas.codigo_cliente 
and  vendas.codigo_venda = contem.codigo_venda
and contem.codigo_livro = livros.codigo_livro
and clientes.morada like '%Lisboa'
order by titulo;

EXEC SQLCHECK('FCRBLZVFBDUWIVB');

--Mostre a idade dos autores que incluem o nome RAMOS (independentemente de como foi escrito). Ordene por data de nascimento.

select nome as "Nome completo", trunc(months_between(SYSDATE, data_nascimento)/12) as "IDADE"
from autores
where upper(nome) like '%RAMOS%'
order by data_nascimento;

EXEC SQLCHECK('FCUSADAGIOXZJUN');

--Mostre, para cada autor, quais os livros que escreveu, com preco de tabela superior a 50 euros, cujos géneros não são o género preferido do autor.
--Ordene o resultado pelo nome do autor, e pelo titulo.

select distinct nome,genero_preferido, titulo, genero, preco_tabela 
from livros, autores
where preco_tabela > 50
and livros.codigo_autor = autores.codigo_autor
and livros.genero != autores.genero_preferido
order by autores.nome, titulo;

EXEC SQLCHECK('FCMCECYHVMWOKFI');

--Supondo que o autor recebe 5% do preço de tabela de cada livro, quanto rendeu cada livro ao seu autor (arredondado a 2 casas decimais) ? Odene por titulo

select distinct titulo,preco_tabela, unidades_vendidas, round((preco_tabela*0.05) * unidades_vendidas, 2) as "Rendeu"
from livros, autores
order by titulo;

EXEC SQLCHECK('FCFFKUCICKZULQR');



EXEC NALUNO( 20XXXXXXXX ); 
--Obtenha o título dos livros que renderam mais de 14000 euros ao seu autor (o autor recebe 30% do preço de tabela de cada livro). Mostre o rendimento em euros (número inteiro).
--Ordene o resultado por género e preço de tabela.

select titulo, trunc((preco_tabela * 0.30) * unidades_vendidas) as "Rendimento"
from livros
where trunc((preco_tabela * 0.30) * unidades_vendidas, 2) > 14000
order by genero, preco_tabela;

EXEC SQLCHECK('FCIIBDCJGDETMIH');


--Para os livros com um número de páginas entre 200 e 500, calcule o custo por página arredondado à 2ª casa decimal e o valor inteiro (em euros) superior e inferior.
--O resultado deve ser ordenado pelo titulo

select titulo, round((preco_tabela/paginas),2) as "Custo página", ceil(preco_tabela/paginas) as "Custo pág.(sup)", floor(preco_tabela/paginas) as "Custo pág.(inf)"
from livros
where paginas between 200 and 500
order by titulo;

EXEC SQLCHECK('FCNKGLCKMQQWNEE');

--Obtenha o título em maiúsculas, em minúsculas, e com a primeira letra de cada palavra em maiúscula
--e restantes letras em minúsculas dos livros editados. Ordene pelo titulo

select upper(titulo) as "Titulo (em maisculas)", lower(titulo) as "Titulo (em minusculas)", initcap(titulo) as "Titulo (1a letra maiúscula)"
from livros
order by titulo;
EXEC SQLCHECK('FCKTZWWLBVZOOAW');

--Obtenha o título, o número de páginas e o preço de tabela dos livros de Drama, independentemente do modo como o género foi escrito
--(maiúsculas ou minúsculas) com mais de 200 paginas . Ordene pelo número de páginas.

select titulo as "Titulo", paginas, preco_tabela
from livros
where (upper(genero) = 'DRAMA'
and paginas > 200)
order by paginas;

EXEC SQLCHECK('FCLGQSUMWLNVPWM');

--Para cada autor com idade superior a 35 anos, obtenha o nome completo, o seu primeiro e o último nome. Ordene pela data de nascimento

SELECT NOME AS "Nome completo",
       SUBSTR(NOME, 1, INSTR(NOME, ' ') - 1) AS "Primeiro Nome",
       SUBSTR(NOME, INSTR(NOME, ' ', -1) + 1) AS "Ultimo Nome"
FROM AUTORES
WHERE TRUNC(MONTHS_BETWEEN(SYSDATE, DATA_NASCIMENTO) / 12) > 35
ORDER BY DATA_NASCIMENTO;

EXEC SQLCHECK('FCOTEJMNNRLTQKF');

--Mostre o título, o género e o nome do autor dos livros editados pela editora ‘Dom Quixote’, que possuem mais do que 100 páginas.
--O título do livro deverá aparecer em maiúsculas, o género em minúsculas e o nome do autor com a primeira letra de cada palavra do nome em maiúsculas e 
--o resto em minúsculas. Ordene o resultado descendentemente pelo titulo

select upper(titulo) as "Titulo (em maisculas)", lower(genero) as "genero (min.)", initcap(autores.nome) as "Nome Autor (1a letra)"
from editoras, livros, autores
where editoras.nome = 'Dom Quixote'
and autores.codigo_autor = livros.codigo_autor
and editoras.codigo_editora = livros.codigo_editora
and paginas > 100
order by titulo DESC;

EXEC SQLCHECK('FCWYJKCOZCBERIZ');


--f3ex16
select titulo, genero
from livros
where LENGTH(titulo) > 30
and titulo like '%power%'
order by titulo;

EXEC SQLCHECK('FCSEATCPOBCXSOT');

--f3ex17
select titulo, preco_tabela as "PRECO", round(preco_tabela * 1.06,1) as PRECO_COM_AUMENTO
from livros
where upper(genero) = 'DRAMA'
and round(preco_tabela * 1.06,1) - preco_tabela > 2
order by titulo;

EXEC SQLCHECK('FCRFKISQBNSNTCC');







