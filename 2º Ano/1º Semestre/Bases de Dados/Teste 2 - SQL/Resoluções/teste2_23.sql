--ex 1

select c2.name as "Clã Adversário",
    b.location as "Local da batalha",
    b.battleDate as "Data da batalha"
from battle b, clan c1, clan c2,player p
where c2.idclan = b.idClan2
and p.idClan = c1.idClan 
and UPPER(p.username) = "SCAR FACE"
and c1.region = c2.region
order by "Data da batalha" DESC;

--ex2

select c.name as "Nome do Clã",
    p.username as "Nome do jogador",
    TO_CHAR(attackDate,'YYYY-MM-DD 24HH:MI') as "Data Ataque em que foi morto"
from clan c, player p, battle b, playerattack pa  
where p.idClan = c.idclan
and c.idclan = idClan1
and c.idclan = idClan2
and pa.idBattle = b.idBattle
and UPPER(b.location) = 'SOUTH BAY'
and to_char(b.battleDate,'YYYY') = to_char(sysdate,'YYYY')-1
and to_char(b.battleDate,'MM') = '12'
and p.grade = 1
and pa.healthRemoved = 100
order by "Data Ataque em que foi morto" ASC 


--ex3 

select p.username as "Nome do Jogador"
from player p, playerattack pa, clan c, battle b  
where p.idplayer = pa.idplayer2
and p.idClan = c.idClan
and b.idclan1 = c.idclan
and b.idclan2 = c.idclan
and UPPER(c.name) = "THE VIKINGS"
and UPPER(b.location) = "JOSHUA HILL"
group by p.username 
having count(*)= (select MIN(pa.healthRemoved)
    from  playerattack pa, clan c
    where p.idplayer = pa.idplayer2
    and p.idClan = c.idClan
    and b.idclan1 = c.idclan
    and b.idclan2 = c.idclan
    and UPPER(c.name) = "THE VIKINGS"
    and UPPER(b.location) = "JOSHUA HILL" 
    group by p.username
)

-- ex4

DELETE FROM playerattack
WHERE playerattack.idbattle = battle.idbattle
and player.idPlayer = playerattack.idPlayer1
and player.idPlayer = playerattack.idPlayer2
and UPPER(battle.location) = 'SOUTH BAY'
and 
