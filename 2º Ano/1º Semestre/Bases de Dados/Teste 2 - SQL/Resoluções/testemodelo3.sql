--ex1

select UPPER(c.name) as "Customer Name",
    o.orderDate as "Order Date",
    (o.deliveryDate-o.orderDate) as "Days",
    p.name as "Product",
    l.quantity as "Qty";
    (l.quantity*l.unitprice*(1-l.discount/100)) as "Line Value"
from linha l, product p, costumer c, orders o, warehouse w
where l.idProduct = p.idProduct
and l.idOrder = o.idOrder
and o.idCostumer = c.idCostumer
and w.idWarehouse = o.idWarehouse
and to_char(o.deliveryDate,'YYYY') = '2025'
and to_char(o.deliveryDate,'MM') = '12'
and UPPER(w.adress) LIKE '%, PORTO'
and UPPER(p.brand)= 'SAMSUNG'
and UPPER(c.adress) LIKE '%, COIMBRA'
and UPPER(o.payment) = 'MBWAY'
order by 2 asc, 6 desc