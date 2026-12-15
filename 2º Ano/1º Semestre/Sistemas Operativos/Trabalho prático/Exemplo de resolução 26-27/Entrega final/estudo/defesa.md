# Guia de estudo para a defesa

Só para estudar: não vai no zip e não é o relatório. Tapa as respostas e tenta responder primeiro, com o código aberto.

## Por onde ler o código

1. `include/mensagens.h`: o que passa em cada pipe.
2. `src/gerador.c`: o mais simples.
3. `src/estafeta.c`: `registar()` e `thread_central()`.
4. `src/central.c`: começa pela `main`, depois `thread_pipe`, `thread_estafeta` e `thread_prazo`.

## Threads da central

| Thread | O que faz | Onde está parada |
|---|---|---|
| `main` | Arranca tudo e, no fim, encerra | `read` do `pipe_encerra` |
| `thread_consola` | Comandos do administrador | `fgets` |
| `thread_pipe` | Pedidos e registos | `read` do named pipe da central |
| `thread_estafeta` (uma por estafeta) | Comandos desse estafeta | `read` do pipe dele |
| `thread_prazo` (uma por anúncio) | Faz expirar o pedido | `sleep` |

## Perguntas prováveis

**Dois estafetas aceitam o mesmo pedido ao mesmo tempo. Porque só um fica com ele?**
`tratar_aceita` corre com o mutex fechado. O primeiro vê `ESTADO_POR_ATRIBUIR` e muda-o para `ESTADO_EM_CURSO`. O segundo só entra depois e já vê o estado mudado.

**E se a aceitação chegar no instante em que o prazo acaba?**
É o mesmo mutex. Ou `thread_prazo` entra primeiro e o estafeta recebe "expirou", ou `tratar_aceita` entra primeiro e o prazo já não faz nada.

**Como gerem os prazos sem espera ativa?**
Cada anúncio lança uma thread que dorme com `sleep` até ao fim do prazo. Não gasta CPU. O preço é ter uma thread a dormir por pedido, mesmo que seja aceite cedo. A alternativa era uma só thread com `pthread_cond_timedwait` (ver `exemplos/despertadores.c`).

**O que acontece ao prazo quando um estafeta faz `sai`?**
Ao aceitar, guarda-se em `restante` quantos segundos faltavam. Ao sair, `fim` passa a ser agora + `restante`, e o pedido volta a ser anunciado.

**Como detetam que um estafeta morreu com `kill -9`?**
O kernel fecha os descritores do processo. Ele era o único escritor do seu pipe, por isso o `read` da central devolve 0 de imediato. Não há sinais nem mensagens periódicas. O estafeta deteta a morte da central da mesma forma.

**Para que serve o `fd_tmp`?**
Abrir um FIFO só para leitura bloqueia até haver um escritor. O `fd_tmp`, aberto com `O_RDWR`, conta como escritor. Depois tem de ser fechado, senão o `read` nunca devolvia 0 quando o outro lado morresse.

**Porque abrem o pipe da central com `O_RDWR`?**
Para o `open` não bloquear e para o `read` não devolver 0 sempre que não há geradores.

**Porque apagam os pipes do estafeta logo no registo?**
O `unlink` só apaga o nome. Quem já tem o pipe aberto continua a usá-lo. Assim não ficam em `/tmp`, nem com `kill -9`.

**Vários processos escrevem no mesmo pipe. As mensagens não se misturam?**
Não: cada mensagem vai num só `write` menor que `PIPE_BUF` (4096 bytes), e isso é atómico.

**Porque não basta o handler do `SIGINT` mudar uma variável?**
O sinal podia chegar mesmo antes de a `main` bloquear, e ela não dava por isso. Com um byte no `pipe_encerra`, o `read` encontra-o sempre. O `write` pode ser usado dentro de um handler; o `printf` não.

**O mutex é fechado no encerramento e nunca mais aberto. Não é um erro?**
É de propósito: nenhuma outra thread mexe em estafetas ou pedidos enquanto se limpa tudo. O `_exit` termina o processo logo a seguir.

**Porque `_exit` e não `return`?**
A thread da consola pode estar dentro do `fgets`, com o `stdin` bloqueado. O `exit` normal mexe no `stdin` e podia ficar à espera.

**Como garantem uma só central?**
Com `flock` num ficheiro em `/tmp`. Se a central for morta, o kernel liberta o lock.

**E se o named pipe tiver ficado de uma central morta?**
`mkfifo` dá `EEXIST`. Abrimos com `O_WRONLY | O_NONBLOCK`: se der `ENXIO`, não há leitores e pode ser reutilizado.

**Porque é que um estafeta parado com Ctrl+Z não bloqueia a central?**
A central escreve com `O_NONBLOCK`. Se o pipe encher, o `write` falha e a mensagem perde-se, mas a central continua.

## Limitações a admitir, se perguntarem

- Com prazos muito longos e muitos pedidos, acumulam-se threads a dormir.
- `atribuidos` conta atribuições: um pedido devolvido com `sai` e aceite outra vez conta duas vezes.
- Uma entrega devolvida com `sai` volta à lista mesmo que já haja 30 por atribuir.
- O gerador só percebe que a central terminou quando tenta enviar o pedido seguinte.
- Se uma central arrancar no instante exato em que outra apaga o lock, pode ficar com um lock já apagado. Se uma terceira usar o mesmo `CENTRAL_PIPE`, é recusada na criação do pipe.

## API a confirmar com o docente, se não foi dada nas aulas

`flock`, `getopt`, `pthread_detach` e `setbuf`.

## Para treinar: muda e vê o que acontece

1. Comenta o `close(fd_tmp)` em `thread_estafeta` e mata um estafeta com `kill -9`.
2. Comenta o `signal(SIGPIPE, SIG_IGN)` no gerador. Muda alguma coisa? Porquê?
3. Acrescenta o comando `expulsa <nome>` à consola (é opcional no enunciado).
4. Faz com que um estafeta receba os pedidos pendentes quando termina uma entrega.
