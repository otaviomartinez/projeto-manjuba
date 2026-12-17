Jogo de RPG de turno com cartas rotativas, desenvolvido em C com interface gráfica em **raylib** para a disciplina de Estruturas de Dados (UFSCar 2026/2).

Autores:
- Gabriel Cotrim Lemos
- Rhédy Marques
- Otávio Martinez
- Felipe Pezzato

# Implementação atual

O projeto está organizado nos seguintes TADs e módulos em `src/`:

- `Personagem`: controla nome, vida, vida máxima, iniciativa, estado vivo/derrotado e vínculo com um baralho.
- `Carta`: representa cartas de ataque e cura, com efeito individual ou em área.
- `Baralho`: implementa uma fila circular de cartas, armazenadas como IDs inteiros, com suporte para consulta da mão atual, rotação e uso das cartas disponíveis.
- `Turno`: organiza os personagens por iniciativa e controla o avanço circular dos turnos.
- `Batalha`: controla jogadores, inimigos, estado da batalha e seleção de alvos.
- `Jogo`: encapsula o estado completo da partida (combates, baralhos, catálogo de cartas, histórico de log e regras de turno).
- `Interface`: implementa a janela e o loop gráfico com `raylib`, desenhando a arena, personagens, barras de vida, cartas clicáveis e telas de vitória/derrota.
- `main.c`: inicializa a interface, executa o loop principal do jogo e finaliza os recursos ao sair.

# Fluxo do jogo

Ao iniciar, o programa cria o catálogo de cartas, os 3 personagens aliados (`Ana`, `Bruno` e `Carla`) e um baralho próprio para cada um.

Em seguida, o jogador enfrenta até **3 combates** consecutivos:

1. **Combate 1:** 3 inimigos (30 de vida cada).
2. **Combate 2:** 2 inimigos (45 de vida cada).
3. **Combate 3 (Chefe):** 1 chefe (90 de vida).

Durante cada combate:

1. Os participantes são ordenados por iniciativa no `Turno`.
2. Na vez de um herói, o jogador clica em uma das 3 cartas da mão para usá-la; a carta utilizada vai para o final da fila do baralho daquele herói.
3. Na vez de um inimigo, ele aguarda um breve intervalo e utiliza a carta `Soco` contra um herói vivo aleatório.
4. Após cada ação, o jogo verifica vitória ou derrota; caso contrário, avança o turno pulando personagens derrotados.
5. Ao vencer um combate intermediário, é possível avançar para a próxima leva mantendo a vida e os baralhos dos aliados.

# Cartas implementadas

- `Espadada`: ataque individual de 12 de dano no primeiro inimigo vivo.
- `Curativo`: cura 10 de vida do próprio personagem.
- `Terremoto`: ataque em área de 7 de dano em todos os inimigos vivos.
- `Investida`: ataque individual de 15 de dano no primeiro inimigo vivo.
- `Bandagem`: cura 6 de vida do próprio personagem.
- `Soco`: ataque individual de 10 de dano utilizado pelos inimigos contra um herói vivo aleatório.

# Interface

A interface gráfica utiliza a biblioteca **raylib** (`1280x720`) e separa a apresentação da lógica do `Jogo` por meio de funções de consulta e ação declaradas em `src/jogo.h`.

Atualmente a tela exibe:
- indicador do combate atual;
- cartões dos heróis e dos inimigos com destaque no personagem da vez e barra de vida proporcional;
- as 3 cartas disponíveis na mão do herói atual, com seleção por clique do mouse;
- telas de transição para vitória de combate, vitória final e derrota (com reinício).

# Compilação e execução

> **Importante:** execute o jogo sempre a partir da **pasta raiz do repositório** (onde está o `Makefile` e a pasta `assets/`), para que os sprites sejam carregados corretamente.

## Pré-requisitos

É necessário ter o compilador **GCC** e a biblioteca **raylib** instalados:

- **Windows (opção recomendada):** instalar a raylib pelo instalador oficial em `C:\raylib` (ele já vem com `w64devkit`, `gcc` e `make` prontos) ou via **MSYS2** (`pacman -S mingw-w64-ucrt-x86_64-raylib`). Também funciona colocando `raylib/include` e `raylib/lib` dentro da pasta do projeto.
- **Linux:** instalar o `gcc` e a `raylib` em `/usr/local` (com dependências X11/OpenGL).
- **macOS:** instalar a `raylib` via Homebrew (`brew install raylib`).

## Como compilar e rodar

Na raiz do projeto:

```bash
make
make run
```

Ou executando o binário gerado diretamente da raiz:

```bash
./jogo.exe
```

**No Windows (alternativas):**
- Se estiver usando CMD/PowerShell com MinGW, use `mingw32-make` no lugar de `make`, e rode `.\jogo.exe`.
- Se a raylib estiver em outro diretório no Windows, passe o caminho: `make RAYLIB_PATH=D:/seu/caminho`.
- Pelo **VS Code**, basta abrir a pasta do projeto e pressionar `Ctrl+Shift+B` para compilar.

Para limpar os arquivos de build e executáveis:

```bash
make clean
```

# Testes

Para compilar e executar todos os testes unitários:

```bash
make test
```

Os testes em `tests/` cobrem:
- `tests/test_personagem.c`: criação, dano e cura de personagens.
- `tests/test_turno.c`: ordenação por iniciativa, estabilidade em empates, avanço circular e casos limite.
- `tests/test_batalha.c`: seleção de alvos, troca de alvo após derrota e estados de vitória/derrota.
- `tests/test_baralho.c`: inserção, rotação, uso de cartas e casos de erro/limite na fila circular.
