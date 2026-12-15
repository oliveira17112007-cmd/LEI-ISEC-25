EXEC NALUNO( 20XXXXXXXX ); 

select genero, titulo, preco_tabela
from livros
where genero IN ('Policial', 'Aventura')
    and preco_tabela > 45
order by titulo DESC;

EXEC SQLCHECK('FBUNBWWCKYAXEWK');

select nome,idade, morada
from clientes
where idade between 30 and 55
    and morada LIKE '%Ovar'
order by nome asc;

EXEC SQLCHECK('FBNCOCCDHHDRFJB');


--Seleccione os géneros dos livros que tenham menos de 300 páginas ou preço de tabela inferior a 20. Ordene pelo género.

select distinct genero 
from livros
where paginas<300
    or preco_tabela < 20
order by genero;

EXEC SQLCHECK('FBCIOEQEBYAEGEQ');

-- Mostre o título e o preco de tabela de todos os livros de Informática, cujo preço, com um desconto de 20%, custem menos de 20 euros. Ordene ascendente pelo preço

select titulo, preco_tabela as preco
from livros
where genero in ('Informática')
    and (preco_tabela * 0.8) < 20
order by preco_tabela ASC;

EXEC SQLCHECK('FBSTJGQFCJKVHPM');

-- Mostre o ISBN, título, preco_tabela dos livros de Informática cujo preço arrendondado seja 40 euros.
--Ordene ascendentemente pelo preço de tabela e descendentemente pelas unidades vendidas .

select isbn, titulo, preco_tabela as preco
from livros
where genero IN ('Informática')
    and round(preco_tabela, 0) = 40
order by preco_tabela asc, unidades_vendidas desc;

EXEC SQLCHECK('FBSXBPIGPYSMITJ');

-- Mostre o código dos autores, considerando apenas os livros registados do genero Drama. Ordene descendentemente pelo código do autor

select distinct codigo_autor
from livros
where genero = 'Drama'
order by codigo_autor desc;

EXEC SQLCHECK('FBGCNLTHOJHOJGH');

--Seleccione o título de todos os livros excepto os Policiais, cujo preco de tabela seja superior a 50 euros. Ordene pelo preco de tabela

select titulo
from livros
where genero != 'Policial'
    and preco_tabela > 50
order by preco_tabela;
EXEC SQLCHECK('FBSSBDBIAFKUKAH');

--Considerando os livros com preco de tabela inferior a 20 euros, seleccione o título, isbn e o preco de tabela dos livros, excepto os de Aventuras e Policiais.
--Ordene pelo preco de tabela e codigo de livro. Use o NOT.

select titulo, isbn, preco_tabela
from livros 
where preco_tabela < 20
    and not ( genero ='Aventura' or genero = 'Policial')
order by preco_tabela, codigo_livro;

EXEC SQLCHECK('FBJPHPOJXSDDLNV');

--Quais os livros cujo título tem mais de 45 caracteres? Mostre o titulo, genero e número de paginas. Ordene pelo titulo.

select titulo, genero, paginas
from livros
where LENGTH(titulo) > 45
order by titulo;

EXEC SQLCHECK('FBKHPOYKLGTLMDO');

--Apresente o nome e a data de nascimento dos autores que contenham as letras ‘o’ e ‘u’. Ordene pela idade

select nome, data_nascimento
from autores
where nome like'%o%' 
    and nome like '%u%'
order by data_nascimento;

EXEC SQLCHECK('FBECMHRLJGFPNOE');

-- Seleccione o título e o género dos livros que começam por ‘O’ 
--e contêm a sequência de letras ‘st’ e também os que começam por ‘R’ e contém a sequência ‘eng’. Ordene pelo preco de tabela

select titulo, genero
from livros
where titulo like 'O%st%'
    or titulo like 'R%eng%'
order by preco_tabela;
    
EXEC SQLCHECK('FBTRISOMZLFNORD');

--Seleccione o título, o genero e o preço de tabela dos livros cujo titulo começa por 'A' que não sejam dos géneros policiais, romances e Drama. Ordene pelo titulo

select titulo, genero, preco_tabela
from livros
where not (genero= 'Policial' or genero = 'Romance' or genero = 'Drama')
    AND titulo like 'A%'
order by titulo;

EXEC SQLCHECK('FBTTGUNNAEXNPSE');

--Seleccione o título e o número de páginas dos livros de Drama com mais de 100 páginas. Mostra também o preço por página (arredondado aos centimos).
--Ordene pelo número de páginas.

select titulo, paginas as "Num de Paginas", round(preco_tabela/paginas, 2) as "Preco por página"
from livros
where genero = 'Drama'
    and paginas > 100
order by paginas;

EXEC SQLCHECK('FBURSNZOQWVBQRL');

--Assumindo que os livros Policiais estiveram à venda em 900 lojas, mostre o código, o título, o preço de tabela e o número médio (arredondado às unidades)
--de livros vendidos por loja (considere o atributo unidades vendidas).Ordene pelo titulo.

select codigo_livro, titulo, preco_tabela, round(unidades_vendidas/900, 0) as "Media por loja" 
from livros
where genero = 'Policial'
order by titulo;

EXEC SQLCHECK('FBOKXKTPNELURXN');

SELECT 'O livro "' || Titulo || '" com ' || Paginas || ' paginas, foi escrito pelo autor com o codigo ' || Codigo_Autor AS "Listagem paginas dos Livros"
FROM Livros
WHERE Genero = 'Aventura' 
  AND Preco_Tabela >= 40
ORDER BY Titulo;

EXEC SQLCHECK('FBMNQJEQKIBUSVO');


