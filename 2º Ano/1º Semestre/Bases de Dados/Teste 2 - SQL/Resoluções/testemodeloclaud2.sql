--ex1

select UPPER(p.name) as "Patient Name",
    trunc(months_betwen(sysdate, p.birthDate)/12) as "Age",
    to_char(a.apptDateTime, 'DD-MM-YYYY HH24:MI') as "Appointment",
    m.name as "Doctor",
    e.examType as "Exam Type",
    (e.requestDate - e.resultDate) as "Days"
from patient p, appointment a, exam e, doctor m, clinic c 
where p.idPatient = a.idPatient
and a.idAppointment = e.idAppointment
and m.idDoctor = a.idDoctor
and c.idClinic = a.idClinic
and to_char(a.apptDateTime,'YYYY')= '2026' and to_char(a.apptDateTime,'MM')= '03'
and UPPPER(m.specialty) = 'CARDIOLOGY'
and UPPER(c.address) LIKE "%, LISBOA"
and UPPER(p.insurance) = 'MEDIS'
and UPPER(e.urgent) = 'Y'
order by a.apptDateTime asc, 6 desc;

--ex2 

select d.idDoctor as "Id Doctor",
    p.name as "Name",
    COUNT(*) as "Num Appointments",
    sum(a.price) as "Total Revenue",
    sum(a.price)*0.2 as "Commission",
    avg(a.price) as "Average Price"
from patient p, appointment a, doctor d, clinic c
where p.idPatient = a.idPatient
and  d.idDoctor = a.idDoctor
and c.idClinic = a.idClinic
and to_char(a.apptDateTime,'YYYY')= to_char(sysdate,'YYYY')-1
and UPPER(c.address) LIKE "%, BRAGA"
and avg(a.price) > 40
group by d.idDoctor, d.name  
order by 5 desc, 2 asc;

--ex3



--ex4

create Table APPOINTMENT(
    idAppointment Number,
    idPatient Number,
    idDoctor Number,
    idClinic Number,
    bookingDate Date,
    apptDateTime Date,
    duration Number,
    price number,
    status Varchar(10),

    primary key(idAppointment),
    FOREIGN key(idPatient) references patient(idPatient),
    FOREIGN key(idDoctor) references doctor(idDoctor),
    FOREIGN key(idAppointment) references exam(idAppointment),
    FOREIGN key(idClinic) references clinic(idClinic),

    check (price >= 0),
    check (duration > 0),
    check (appDateTime > bookingDate)
    check (status) IN ('scheduled', 'done', 'cancelled')
    
);

--ex5

delete from Exam
where (resultDate = NULL and months_bettwen(sysdate, requestDate) > 6)
where address = (select addres from clinic where upper(adress)='%, AVEIRO')
and cost > (select cost from exam where avg(cost));


