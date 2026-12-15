--ex1 

select UPPER(s.name) as "Member Name",
    trunc(months_bettwen(sysdate, s.birthdate)/12) as "Age",
    to_char(a.startDateTime, 'DD-MM-YYYY HH24:MI') as "Class Date",
    i.name as "Instructor",
    g.name as "Gym"
from gymmember s, instructor i, gymclass a, gym g, booking r  
where s.idMember = r.idMember
and r.idClass = a.idClass
and a.idInstructor = i.idInstructor
and a.idGym = g.idGym
and to_char(a.startDateTime,'YYYY') = '2026'
and to_char(a.startDateTime,'MM') = '10'
and UPPER(g.address) LIKE '%, COIMBRA'
and UPPPER(s.plan) = 'STUDENT'
and UPPER(r.attended) = 'Y'
order by "Class Date" desc, "Member Name" asc;

--ex2

select i.idInstructor as "Id Instructor",
    i.name as "Name",
    sum(price) as "Total Revenue",
    sum(price*0.15) as "Bonus",
    avg(rating) as "Average Rating"
from instructor i, gymclass a, booking r,gym g  
where i.idInstructor = a.idInstructor
and a.idClass = r.idClass
and g.idGym = a.idGym
and to_char(a.startDateTime,'YYYY') = to_char(sysdate, 'YYYY')-1
and UPPER(g.adress) like '%, PORTO'
and UPPER(r.attended) = 'Y'
and count(UPPER(r.attended) = 'Y') >= 20
order by 4 desc, 5 DESC

--ex4 

create Table GYMCLASS(
    idClass number,
    idInstructor number,
    idGym number,
    modality varchar(30),
    startDateTime date,
    endDateTime date,
    maxplaces number,
    price number,

    primary key(idClass),
    foreign key(idGym) references gym(idGYm),
    foreign key(idCLass) references boocking(idClass),
    foreign key(idInstructor) references instructor(idIstructor),

    check (price>=0),
    check (maxPlaces > 0),
    check (endDateTime>startDateTime),
    check (lower(modality) IN ('yoga', pilates, crossfit, spinning, zumba))
);

--ex5 

update gymclass
set price = (select a.price*1.10
    from gymclass a, gym g
    where UPPER(modality) = 'SPINNING'
    and startDateTime > SYSDATE
    and upper(g.adress) LIKE '%, COIMBRA'
    and price < avg(price)
);

'DD-MM-YYYY HH24:MI'