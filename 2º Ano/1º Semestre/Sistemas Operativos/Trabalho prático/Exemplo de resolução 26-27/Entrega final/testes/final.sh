#!/bin/bash
# Testa a entrega final. Correr na raiz do projeto, sem outra central aberta:
#   make && bash testes/final.sh
CENTRAL=${CENTRAL:-./bin/central}
D=$(mktemp -d)   # registos de cada programa; ficam em /tmp
LOCK=/tmp/entrega_so_central.lock
export CENTRAL_PIPE=$D/cp BINDIR=binarios_externos INTMIN=1 INTMAX=1
declare -A FD PID
falhas=0
num=0
trap '' PIPE
chmod +x binarios_externos/*

if pgrep -x 'central|estafeta|gerador' > /dev/null; then
    echo "Fecha primeiro a central, os estafetas e os geradores."; exit 1
fi

verifica() {  # verifica "descricao" comando...
    local desc=$1; shift
    if "$@"; then echo "OK     $desc"; else echo "FALHOU $desc"; falhas=$((falhas + 1)); fi
}
contem() { grep -q -- "$1" <<< "$2"; }
espera() {  # espera registo texto [segundos]: o texto tem de aparecer
    for _ in $(seq $((${3:-3} * 10))); do grep -q -- "$2" "$D/$1" && return 0; sleep 0.1; done
    return 1
}
sem() { ! grep -q -- "$2" "$D/$1"; }
morto() {  # morto pid [segundos]
    for _ in $(seq $((${2:-3} * 10))); do kill -0 "$1" 2> /dev/null || return 0; sleep 0.1; done
    return 1
}
sumiu() {  # sumiu nome: nenhum processo com esse nome
    for _ in $(seq 40); do pgrep -x "$1" > /dev/null || return 0; sleep 0.1; done
    return 1
}
lanca() {  # lanca nome programa args...: em background, com o stdin num pipe
    local nome=$1 f; shift
    num=$((num + 1))
    local entrada=$D/entrada$num
    mkfifo "$entrada"
    "$@" < "$entrada" > "$D/$nome" 2>&1 &
    PID[$nome]=$!
    exec {f}> "$entrada"
    FD[$nome]=$f
}
diz() { local nome=$1; shift; echo "$*" >&"${FD[$nome]}"; }
est() { lanca "$1" ./bin/estafeta "$1"; }
mata() { disown "${PID[$1]}"; kill -9 "${PID[$1]}"; }
sem_avisos() {  # so conta quando a central foi compilada com -fsanitize=thread
    [ -n "$TSAN" ] || return
    verifica "ThreadSanitizer sem avisos" sem c "WARNING: ThreadSanitizer"
    grep -A14 "WARNING: ThreadSanitizer" "$D/c" | head -40
}
pid_de() { grep -o 'pid [0-9]*' "$D/$1" | cut -d' ' -f2; }

echo "--- sem central"
verifica "estafeta recusa sem central" contem "nao esta em funcionamento" "$(./bin/estafeta x 2>&1)"
verifica "gerador recusa sem central"  contem "nao esta em funcionamento" "$(./bin/gerador 1 2>&1)"
verifica "sem tarifador nao arranca"   contem "nao foi possivel lancar" "$(BINDIR=/nada $CENTRAL 2>&1 < /dev/null)"
verifica "e nao deixa nada"            test ! -e "$LOCK" -a ! -e "$CENTRAL_PIPE"
touch "$D/ficheiro"
verifica "CENTRAL_PIPE nao e um pipe"  contem "nao e um named pipe" "$(CENTRAL_PIPE=$D/ficheiro $CENTRAL 2>&1 < /dev/null)"
verifica "e o ficheiro nao e apagado"  test -e "$D/ficheiro"

echo "--- consola"
lanca c $CENTRAL -m 3 -p 20
verifica "central arranca"             espera c "Central pronta (max. estafetas: 3, prazo: 20 s"
sem c "Central pronta" && { echo "A central nao arrancou:"; cat "$D/c"; exit 1; }
verifica "segunda central recusada"    contem "ja existe uma instancia" "$($CENTRAL 2>&1 < /dev/null)"
verifica "a primeira mantem o pipe"    test -p "$CENTRAL_PIPE"
for p in "a b nan" "a b inf" "a b 1e300" "a b 2.4xyz" "a b -1" "a b" "a b 1 extra" "nome_com_mais_de_15 b 1"; do
    diz c "pedido $p"
done
diz c ""; diz c "prazo 0"; diz c "prazo"; diz c "stats x"; diz c stats
verifica "comandos invalidos ignorados" espera c "recebidos:  0"
echo "isto nao e uma mensagem valida para a central" > "$CENTRAL_PIPE"

echo "--- estafetas"
diz c pedido isec estadio 2.4
verifica "pedido tarifado e anunciado" espera c "Pedido 1 anunciado a 0"
est ana;             verifica "entra e recebe pendentes" espera ana "novo pedido 1\]"
est rui;             verifica "segundo estafeta entra"   espera rui "novo pedido 1\]"
lanca ana2 ./bin/estafeta ana
verifica "nome repetido recusado"      espera ana2 "Ja existe um estafeta"
est eva; espera eva Ligado
est ivo;             verifica "maximo de estafetas"   espera ivo "Numero maximo"
diz ana aceita 1;    verifica "aceita"                espera ana "pedido 1 e seu"
diz rui aceita 1;    verifica "ja atribuido"          espera rui "1 ja foi atribuido"
diz rui aceita 99;   verifica "nao existe"            espera rui "99 nao existe"
diz rui aceita x;    verifica "parametro invalido"    espera rui "parametros invalidos"
diz rui entregue;    verifica "entregue sem entrega"  espera rui "Nao tem nenhuma"
diz c pedido solum celas 1; espera rui "pedido 2\]"
verifica "ocupado nao recebe anuncios"  sem ana "pedido 2\]"
diz ana aceita 2;    verifica "ocupado nao aceita"    espera ana "Nao pode aceitar"
diz ana estado;      verifica "estado ocupado"        espera ana "Ocupado com o pedido 1"
diz c pedidos;       verifica "pedidos em curso"      espera c "1: isec -> estadio, com ana"
diz ana entregue;    verifica "entregue"              espera ana "Entrega 1 concluida"
diz ana ganhos;      verifica "ganhos"                espera ana "1 entrega(s) concluida"
diz ana estado;      verifica "estado livre"          espera ana "Livre"
diz c estafetas;     verifica "lista de estafetas"    espera c "ana: livre, 1 entrega"

echo "--- prazos, saidas e desaparecimentos"
diz c prazo 2; diz c pedido portagem isec 1; espera rui "pedido 3\]"
verifica "pedido expira"               espera c "Pedido 3 expirou" 4
verifica "o anterior mantem o prazo"   sem c "Pedido 2 expirou"
diz rui aceita 3;    verifica "resposta: expirou"     espera rui "3 expirou"
diz c prazo 6; diz c pedido sul norte 1; espera rui "pedido 4\]"; sleep 2
diz rui aceita 4; espera rui "4 e seu"; sleep 5
diz rui sai
verifica "sai confirma"                espera rui "Saiu do sistema"
verifica "e o processo termina"        morto "${PID[rui]}"
verifica "entrega volta com 3-4 s"     espera ana "pedido 4\].* [34] s para"
verifica "e expira no tempo restante"  espera c "Pedido 4 expirou" 6
diz c prazo 60; diz c pedido leste oeste 1; espera eva "pedido 5\]"
diz eva aceita 5; espera eva "5 e seu"
mata eva
verifica "kill -9: desapareceu"        espera c "Estafeta eva desapareceu"
verifica "kill -9: entrega perdida"    espera c "Pedido 5 perdido"
est eva;             verifica "o nome fica livre"     espera eva "Ligado"

echo "--- geradores"
./bin/gerador 4 > "$D/g4" 2>&1
./binarios_externos/gerador 7 > "$D/g7" 2>&1 < /dev/null
verifica "o nosso gerador"             espera c "Pedido 4002 recebido" 5
verifica "o gerador dos docentes"      espera c "Pedido 7002 recebido" 5
kill "$(pid_de g4)"
verifica "SIGTERM termina o gerador"   morto "$(pid_de g4)"
for _ in $(seq 35); do diz c pedido a b 1; done
verifica "limite de 30 por atribuir"   espera c "descartado: ja existem 30"

echo "--- encerramento"
./bin/gerador 5 > "$D/g5" 2>&1
T=$(pgrep -P "${PID[c]}" tarifador)
kill -INT "$T"; sleep 0.3
verifica "tarifador ignora Ctrl+C"     kill -0 "$T"
# O ThreadSanitizer adia os sinais de threads bloqueadas num read: com ele usa-se "encerra".
if [ -n "$TSAN" ]; then diz c encerra; else kill -INT "${PID[c]}"; fi
verifica "SIGINT encerra a central"    morto "${PID[c]}"
verifica "estafetas avisados"          espera ana "A central encerrou"
verifica "estafetas terminam"          sumiu estafeta
verifica "tarifador termina"           sumiu tarifador
verifica "geradores terminam"          sumiu gerador
verifica "lock e pipe apagados"        test ! -e "$LOCK" -a ! -e "$CENTRAL_PIPE"
verifica "sem pipes de estafetas"      test -z "$(ls /tmp | grep '^estafeta_')"
sem_avisos

echo "--- central morta com kill -9"
lanca c $CENTRAL; espera c "Central pronta"
est ana; espera ana Ligado
mata c
verifica "estafeta deteta e termina"   espera ana "A central desapareceu"
sumiu tarifador
lanca c $CENTRAL -m 20
verifica "nova central arranca"        espera c "Central pronta"

echo "--- 15 estafetas a aceitar ao mesmo tempo, 20 pedidos"
for i in $(seq 15); do est "e$i"; done
for i in $(seq 15); do espera "e$i" Ligado; done

# todos r n: os estafetas e1..en aceitam o pedido r em simultaneo
# ve se todos tem resposta; "ok" fica com o numero de vencedores
todos() {
    local r=$1 n=$2 i p=()
    for i in $(seq "$n"); do diz "e$i" aceita "$r" & p+=($!); done
    wait "${p[@]}"
    ok=0
    for i in $(seq "$n"); do
        espera "e$i" "pedido $r \(e seu\|ja foi\|expirou\)" || maus=$((maus + 1))
        if grep -q "pedido $r e seu" "$D/e$i"; then
            ok=$((ok + 1))
            diz "e$i" entregue
            espera "e$i" "Entrega $r concluida" || maus=$((maus + 1))
        fi
    done
}
maus=0
for r in $(seq 20); do
    diz c pedido a b 1
    for i in $(seq 15); do espera "e$i" "pedido $r\]"; done
    todos "$r" 15
    [ "$ok" = 1 ] || maus=$((maus + 1))
done
verifica "sempre um so vencedor, todos com resposta" test "$maus" = 0

echo "--- aceitar no instante em que expira"
diz c prazo 1
maus=0
for r in $(seq 21 32); do
    diz c pedido a b 1; espera e1 "pedido $r\]"
    ms=$((940 + (r - 21) * 12))   # de 0.940 a 1.072 s: antes e depois do fim do prazo
    sleep "$(printf '%d.%03d' $((ms / 1000)) $((ms % 1000)))"
    todos "$r" 4
    espera c "Pedido $r \(expirou\|entregue\)" 4 || maus=$((maus + 1))
    # ou expirou sem vencedor, ou teve um vencedor e nao expirou
    if grep -q "Pedido $r expirou" "$D/c"; then certo=0; else certo=1; fi
    [ "$ok" = "$certo" ] || maus=$((maus + 1))
done
verifica "respostas coerentes ($(grep -c expirou "$D/c") de 12 expiraram)" test "$maus" = 0
diz c stats; espera c "Valor total"
valor() { grep "$1:" "$D/c" | tail -1 | grep -o '[0-9]*$'; }
verifica "estatisticas batem certo"    test "$(valor recebidos)" = 32 -a $(($(valor concluidos) + $(valor expirados))) = 32
diz c encerra
verifica "encerra termina a central"   morto "${PID[c]}"
verifica "todos os processos terminam" sumiu 'tarifador|estafeta|gerador'
verifica "nada ficou para tras"        test -z "$(ls /tmp | grep '^estafeta_'; ls "$LOCK" "$CENTRAL_PIPE" 2> /dev/null)"

sem_avisos
echo
echo "Falhas: $falhas   (registos em $D)"
exit $((falhas > 0))
