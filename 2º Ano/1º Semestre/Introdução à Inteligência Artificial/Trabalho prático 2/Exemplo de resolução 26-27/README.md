# TP2 IIA: Seleção de Projetos Incompatíveis

## Ficheiros

| Ficheiro | Conteúdo |
|---|---|
| `utils.c/.h` | Estruturas `Dados` e `Config`, leitura da instância, números aleatórios, solução inicial |
| `funcao.c/.h` | Benefício, contagem de conflitos, reparação e função de avaliação |
| `pesquisa_local.c/.h` | Duas vizinhanças, Trepa-Colinas first-choice e Recristalização Simulada |
| `genetico.c/.h` | Algoritmo genético (2 seleções, 2 recombinações, 2 mutações) e os 2 híbridos |
| `main.c` | Plano de experiências, 10 execuções por configuração, estatísticas e CSV |
| `gera_excel.py` | Cria `estudo_experimental.xlsx` a partir dos CSV (só usa a biblioteca padrão do Python) |
| `exemplo.txt` | Exemplo do enunciado (ótimo = 85) |

## Compilar e correr

```powershell
gcc -Wall -O2 -o tp2.exe main.c utils.c funcao.c pesquisa_local.c genetico.c -lm
```

```powershell
.\tp2.exe inst1.txt inst2.txt inst3.txt inst4.txt
```

```powershell
python gera_excel.py
```

O programa corre o plano de experiências completo para cada instância indicada e cria:

- `resultados_execucoes.csv`: uma linha por execução (benefício, conflitos, se é válida, avaliações, % de soluções geradas inválidas);
- `resultados_resumo.csv`: uma linha por instância e configuração (melhor válido, média, desvio-padrão, % finais inválidas, % geradas inválidas, média de avaliações);
- `melhores_solucoes.txt`: a melhor solução válida de cada configuração (lista de projetos).

Com as 4 instâncias do Moodle (pasta `Test Files\Test Files`) demora cerca de 45 segundos:

```powershell
.\tp2.exe "Test Files\Test Files\projets_10.txt" "Test Files\Test Files\projets_30.txt" "Test Files\Test Files\projets_70.txt" "Test Files\Test Files\projets_150.txt"
```

O `gera_excel.py` acrescenta a métrica "% do lucro ótimo", usando os ótimos dados no Moodle (530, 429, 805 e 2442).

## Decisões de implementação

**Representação.** Vetor binário `sol[N]`, em que `sol[i] = 1` significa que o projeto i é escolhido.

**Avaliação.** `calcula_beneficio` soma os benefícios dos projetos escolhidos. `conta_conflitos` percorre os M pares e conta os que têm os dois projetos escolhidos. A solução é válida se houver 0 conflitos.

**Soluções inválidas.**
- *Penalização*: `qualidade = benefício − conflitos × P`, com `P = maior benefício + 1`. Como cada conflito custa mais do que qualquer projeto vale, retirar um projeto em conflito melhora sempre a qualidade.
- *Reparação*: em cada par em conflito retira-se o projeto com menor benefício. Basta uma passagem, porque só se retiram projetos.
- `avalia` conta quantas soluções geradas eram inválidas antes de serem reparadas.

**Vizinhanças.**
1. *Inverte*: troca o valor de um bit ao acaso, ou seja, acrescenta ou retira um projeto. Com reparação, acrescentar um projeto também retira os que estão em conflito com ele, se valerem menos.
2. *Troca*: troca um projeto escolhido por um não escolhido. O número de projetos mantém-se, por isso esta vizinhança explora substituições mas não consegue fazer crescer a solução.

**Trepa-Colinas first-choice.** Em cada iteração gera um vizinho ao acaso e aceita-o se for melhor, ou igual quando `aceita_iguais = 1`.

**Recristalização Simulada.** Aceita um vizinho pior com probabilidade `exp(delta / T)`. A temperatura começa em `tmax`, é multiplicada por `alfa` em cada iteração e nunca desce abaixo de `tmin`. Guarda a melhor solução encontrada.

**Algoritmo genético.**
- Seleção: torneio binário ou roleta. Na roleta o peso é `fitness − pior + 1`, porque com penalização o fitness pode ser negativo.
- Recombinação: um ponto de corte, ou uniforme.
- Mutação: inverter cada gene com probabilidade `pm`, ou trocar cada gene, com probabilidade `pm`, com outro gene ao acaso.
- Elitismo de 1 indivíduo: o melhor encontrado passa sempre à geração seguinte.

**Híbridos.**
1. *Híbrido 1*: cada indivíduo da população inicial é melhorado com trepa-colinas (500 iterações) antes do AG.
2. *Híbrido 2*: a melhor solução final do AG é refinada com a melhor configuração da Recristalização Simulada.

**Plano de experiências.** Parte de configurações base (`TC_BASE`, `RS_BASE`, `AG_BASE`) e varia um fator de cada vez. Cada configuração é executada 10 vezes com as sementes 1 a 10, e cada execução começa numa solução ou população inicial aleatória diferente. As configurações usadas na comparação final são `MELHOR_PL` e `MELHOR_AG`, no início de `main.c`.

## Escolha das configurações da comparação final

Em cada família escolheu-se a configuração com maior média, em % do lucro ótimo, nas 4 instâncias, considerando só as que deram sempre soluções válidas:

- `MELHOR_PL` = RS com alfa = 0.9999 (95,6% do ótimo, em média);
- `MELHOR_AG` = AG com população 200 (97,4% do ótimo, em média).

Os gráficos fazem-se a partir das tabelas de cada folha do Excel: cada folha de estudo tem tabelas configuração × instância.
