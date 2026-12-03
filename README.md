# BetBask
# Campeonato de Basquete & Casino Virtual

## Integrantes

- Mariana Antônia Lima de Souza
- Rafaela Fernandes da Silva
- Laura Canabarro Schilling

## Descrição do sistema

Sistema em linguagem C, com menu de texto, que gerencia um **campeonato de basquete** com um **cassino virtual** de apostas.

O usuário pode cadastrar times e jogadores, listar, editar e excluir jogadores e simular partidas entre dois times. Antes de cada partida, ele escolhe em qual time quer apostar e quanto. O saldo do apostador sobe ou desce conforme o resultado. Os dados (times, jogadores e saldo) ficam guardados em arquivos de texto e são carregados ao iniciar o programa.

## Como compilar e executar

**Ambiente utilizado:** OnlineGDB (https://www.onlinegdb.com), linguagem C.

**Passo a passo no OnlineGDB:**

1. Acesse onlinegdb.com e selecione a linguagem **C**.
2. O projeto já começa com uma aba `main.c`. Cole nela o conteúdo do `main.c` deste repositório.
3. Crie uma nova aba para cada um dos outros arquivos (botão **+** ao lado das abas), com **exatamente** estes nomes, e cole o conteúdo de cada um: `tipos.h`, `arquivos.h`, `arquivos.c`, `times.h`, `times.c`, `jogadores.h`, `jogadores.c`, `apostas.h`, `apostas.c`.
4. (Opcional) Para iniciar com os dados de exemplo, crie também os arquivos `times.txt`, `jogadores.txt` e `apostador.txt` com o conteúdo dos arquivos de mesmo nome deste repositório. Se eles não existirem, o programa os cria sozinho com dados padrão.
5. Clique em **Run**. O OnlineGDB compila todos os arquivos `.c` juntos.

**Pelo terminal (todos os arquivos na mesma pasta):**

```
gcc main.c arquivos.c times.c jogadores.c apostas.c -o basquete
./basquete
```

No Windows, execute `basquete.exe`.

## Módulos do projeto

- **`main.c`**: menu principal e fluxo do programa (laço de repetição e chamada das funções de cada módulo).
- **`tipos.h`**: definição das structs `Time`, `Jogador` e `Apostador`. Contém apenas declarações, por isso não tem `.c`.
- **`arquivos.h` e `arquivos.c`**: leitura (`carregarDados`) e gravação (`salvarDados`) dos arquivos de texto.
- **`times.h` e `times.c`**: cadastro e listagem de times.
- **`jogadores.h` e `jogadores.c`**: cadastro (contratação), listagem, edição e exclusão de jogadores.
- **`apostas.h` e `apostas.c`**: simulação da partida, aposta e atualização de saldo e de vitórias/derrotas.

Todos os arquivos `.h` possuem include guards (`#ifndef`, `#define`, `#endif`).

## Principais structs utilizadas

- **`Time`**: `id`, `nome`, `cidade`, `vitorias`, `derrotas`.
- **`Jogador`**: `id`, `nome`, `posicao`, `numero`, `id_time`.
- **`Apostador`**: `saldo`.

O campo `id_time` do `Jogador` guarda o `id` do `Time` em que ele joga. Essa é a ligação entre os dois cadastros.

## Principais funções

- **`carregarDados`** (arquivos): lê os `.txt` ao iniciar; se não existirem, cria com dados padrão.
- **`salvarDados`** (arquivos): grava times, jogadores e saldo nos `.txt`.
- **`cadastrarTime`** (times): cadastra um novo time.
- **`listarTimes`** (times): mostra a tabela de times com vitórias e derrotas.
- **`cadastrarJogador`** (jogadores): contrata um jogador para um time (custa R$ 20,00).
- **`listarJogadores`** (jogadores): lista os jogadores e o nome do time de cada um.
- **`editarJogador`** (jogadores): altera nome, posição e número da camisa de um jogador (busca por ID).
- **`excluirJogador`** (jogadores): remove um jogador (busca por ID).
- **`simularPartidaEApostar`** (apostas): recebe a aposta, simula a partida e atualiza saldo e placar geral.

## Arquivos utilizados para armazenamento

Todos são arquivos de texto, com campos separados por `;` (ponto e vírgula), uma linha por registro.

- **`times.txt`**: formato `id;nome;cidade;vitorias;derrotas`. Exemplo: `1;Lakers;Los Angeles;0;0`
- **`jogadores.txt`**: formato `id;nome;posicao;numero;id_time`. Exemplo: `1;LeBron James;Ala;23;1`
- **`apostador.txt`**: contém apenas o saldo. Exemplo: `100.00`

Os dados são carregados ao abrir o programa e gravados ao escolher a opção **0 (Salvar e Sair)** ou quando o apostador vai à falência.

## Regras de negócio implementadas

- **Saldo inicial:** R$ 100,00.
- **Contratar jogador:** custa R$ 20,00 e exige saldo suficiente e pelo menos um time cadastrado.
- **Taxa de mesa:** 10% do valor apostado é cobrado antes da partida.
- **Simulação:** a partida tem 4 quartos. Em cada quarto, cada time marca de 15 a 29 pontos de forma aleatória.
- **Vantagem da casa:** em cada quarto, o time em que o apostador **não** apostou ganha de 0 a 5 pontos extras. Se houver empate, a prorrogação também favorece o time adversário ao apostado.
- **Resultado:** o vencedor ganha uma vitória e o perdedor uma derrota na tabela.
- **Prêmio:** se o apostador acertar, recebe lucro de 1,5 vezes o valor apostado. Se errar, perde o valor apostado.
- **Falência:** quando o saldo chega a zero ou menos, o programa exibe uma mensagem, salva os dados e encerra.

## Principais decisões tomadas durante o desenvolvimento

- **Tema:** unir campeonato de basquete e cassino virtual, para dar uma regra de negócio mais interessante (aposta, taxa e vantagem da casa) em cima dos cadastros.
- **Regras da casa:** o grupo definiu a lógica do cassino (taxa de mesa, bônus de pontos para o time não apostado, prêmio e falência) para que a casa tenha vantagem.
- **Separador `;` nos arquivos:** permite nomes com espaço, como "Los Angeles" e "LeBron James".
- **Arquivos criados automaticamente:** se os `.txt` não existirem, o programa cria com dados de exemplo, para funcionar já na primeira execução.
- **Vetores de tamanho fixo:** 10 times e 100 jogadores, por simplicidade.
- **`tipos.h` sem `.c`:** as structs ficam centralizadas em um só arquivo para serem usadas por todos os módulos.

### Limitações conhecidas

- O programa não verifica se o limite de 10 times ou de 100 jogadores foi atingido.
- O saldo pode ficar negativo, porque a taxa de 10% é cobrada além da aposta.
- O `id` de um novo jogador é calculado pela quantidade de jogadores; após excluir um jogador do meio, pode haver `id` repetido.
- A tabela de times não é ordenada por vitórias.
- Edição e exclusão existem apenas para jogadores.

## Registro do uso de ferramentas de IA

### Gemini

- **Para que foi usado:** gerou a maior parte do código do sistema (versão inicial em um único arquivo: structs, menu, cadastros, arquivos e simulação de apostas).
- **O que foi adaptado:** o grupo definiu as regras do cassino que o código deveria seguir (taxa de mesa, vantagem da casa, prêmio) e escolheu o tema.

### Claude (Anthropic)

- **Para que foi usado:** explicou o código em partes para estudo, dividiu o código original nos módulos `.h` e `.c`, orientou o uso do GitHub e ajudou a redigir este README.
- **O que foi adaptado:** foi adicionado o encerramento por falência no `main.c`, com mensagem e salvamento próprios do grupo, e os arquivos foram montados e testados no OnlineGDB.

O código e este README foram revisados pelo grupo antes da entrega.
