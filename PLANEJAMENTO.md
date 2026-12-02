# Platye — Planejamento inicial

Versão 1 do planejamento — 02/12/2026

## 1. Visão geral

Platye é um jogo de plataforma 2D em **C** com a biblioteca **raylib**. A inspiração é o *Super Mario World* (Super Nintendo) em dois pontos:

- **Estrutura:** fases curtas, selecionáveis e revisitáveis, liberadas em sequência.
- **Estilo visual:** pixel art em baixa resolução, com cara de console de 16 bits.

O SMW é só referência. Personagens, sprites, músicas e nomes da Nintendo não entram no jogo: a arte e o áudio são próprios ou de fontes livres (CC0, OFL, NCS e similares), com os créditos no README.

Escopo da v1: um jogo pequeno e completo. São 5 fases curtas, sem vidas, com menu, configurações e três idiomas.

## 2. Regras do jogo

### Objetivo de cada fase
1. Pegar **todas as chaves** espalhadas pela fase.
2. Com todas as chaves, a **saída é liberada**.
3. Chegar na saída conclui a fase.

### Colecionáveis opcionais
- Cada fase tem itens escondidos que **não são obrigatórios** para concluir.
- A seleção de fases mostra quantos foram pegos em cada uma (ex.: `2/3`).
- Eles são o motivo para revisitar fases já concluídas.

### Morte
- Não há vidas nem game over.
- Morrer (cair num buraco, encostar num inimigo pelo lado) **reinicia a fase**.
- Chaves e colecionáveis pegos naquela tentativa voltam para a fase. Os colecionáveis só contam no progresso quando a fase é concluída.

### Progressão
- A fase 1 começa liberada. Concluir uma fase libera a próxima.
- Fases concluídas podem ser jogadas de novo a qualquer momento.
- O progresso (fases concluídas e colecionáveis de cada fase) é salvo em arquivo.

## 3. As 5 fases

Cada fase apresenta **um elemento novo** numa situação fácil e depois combina com os anteriores. Os elementos e a ordem podem mudar.

| Fase | Elemento novo | Ideia |
|---|---|---|
| 1 | Andar e pular | Sem perigo. Ensina o pulo e a mecânica das chaves. |
| 2 | Buracos | Cair reinicia a fase. Exige pulos mais precisos. |
| 3 | Inimigo que anda | Pisar em cima mata o inimigo; encostar pelo lado mata o jogador. |
| 4 | Plataformas que se movem | Subir nelas e ser carregado. |
| 5 | Tudo junto | A mais difícil, combinando todos os elementos. |

## 4. Visual

- **Resolução interna:** 320×180 pixels.
- **Blocos (tiles):** 16×16 pixels, ou seja, uma tela tem 20×11,25 blocos.
- **Técnica:** o jogo é desenhado numa textura pequena (`RenderTexture2D`) e depois ampliado para a janela, com filtro sem suavização. Assim os pixels ficam nítidos em qualquer tamanho.
- **Tela cheia:** suportada. A escala se ajusta ao tamanho da tela, com faixas pretas se a proporção não for 16:9.
- **Fonte:** fonte pixel art livre (licença OFL ou CC0) **com acentos** (á, é, ç, ñ, ¿, ¡), carregada com `LoadFontEx` e a lista de caracteres. A fonte padrão da raylib não tem acentos.
- **Consequência importante:** todas as medidas do jogo (tamanho do bloco, velocidade, gravidade, força do pulo) são pensadas em pixels da resolução 320×180, e não da janela.

## 5. Telas e menus

- **Menu principal:** Jogar, Configurações, Sair.
- **Seleção de fases:** uma lista simples (Fase 1 a 5), mostrando para cada fase se está bloqueada, liberada ou concluída, e os colecionáveis pegos. O mapa visual estilo "ilha" do SMW fica para o polimento.
- **Durante a fase:** contador de chaves (ex.: `Chaves: 2/4`) e pausa.
- **Pausa:** continuar, reiniciar a fase, voltar para a seleção.
- **Fase concluída:** mensagem curta e volta para a seleção.

## 6. Configurações

Salvas num arquivo de configuração e carregadas ao abrir o jogo.

| Configuração | Valores |
|---|---|
| Volume da música | 0% a 100% |
| Volume dos efeitos | 0% a 100% |
| Tela cheia | ligada / desligada |
| Nome do jogador | texto (como no HORDAS) |
| Idioma | português / inglês / espanhol |

## 7. Idiomas: preparação desde o início

O idioma é implementado no final (meta 14), mas o código **nasce preparado** para isso. Regras que valem desde a meta 1:

1. **Nenhum texto escrito direto no `DrawText`.** Todo texto da tela vem de uma tabela central.
2. **Cada texto tem um identificador no `enum`** (ex.: `TXT_JOGAR`, `TXT_CONFIGURACOES`, `TXT_FASE_CONCLUIDA`). A tabela fica em `textos.c`/`textos.h`, no formato `textos[IDIOMA][TEXTO]`.
3. **No começo, só a coluna do português é preenchida.** No final, basta preencher inglês e espanhol e criar a opção no menu.
4. **Textos com números** ficam na tabela como formato (`"Fase %d"`, `"Level %d"`, `"Nivel %d"`) e passam por `TextFormat`.
5. **Tudo centralizado pela medida do texto** (`MeasureTextEx`), nunca por uma posição ajustada no olho, porque o mesmo texto tem tamanhos diferentes em cada língua.
6. **Arquivos `.c` salvos em UTF-8** para os acentos funcionarem.

## 8. Organização do código (proposta)

Mesma ideia de módulos do HORDAS, ajustada para o Platye. Pode mudar conforme o projeto cresce.

| Arquivo | Responsabilidade |
|---|---|
| `main.c` | janela, laço principal e máquina de estados |
| `platye.h` | structs, enums e protótipos |
| `constantes.h` | resolução, tamanho do bloco, física, velocidades |
| `jogador.c` | entrada, gravidade, pulo e movimento |
| `fase.c` | mapa da fase, colisão com blocos, chaves, saída e colecionáveis |
| `inimigo.c` | inimigos e plataformas móveis |
| `render.c` | desenho do jogo e escala da resolução interna |
| `menu.c` | menu principal, seleção de fases, pausa e configurações |
| `save.c` | progresso e arquivo de configurações |
| `textos.c` / `textos.h` | tabela de textos dos idiomas |
| `fases/` | arquivos `.txt` das fases (a partir da meta 11) |
| `sons/`, `imagens/`, `fontes/` | recursos do jogo |

### Formato das fases (ideia)
Cada fase é uma matriz de caracteres, em que cada caractere é um bloco de 16×16:

```
....................
..........C.........
....###.......###...
.P..........K.....S.
####################
```

`#` bloco, `.` vazio, `P` início do jogador, `K` chave, `C` colecionável, `S` saída. Depois aparecem `E` inimigo, `M` plataforma móvel e assim por diante.

## 9. Metas

Cada meta tem um critério de "pronto". Só se passa para a próxima com a anterior funcionando e commitada.

| # | Meta | Pronto quando... | Conceito novo |
|---|---|---|---|
| 1 | Gravidade e pulo básico | um quadrado cai, para num chão fixo e pula só quando está no chão | velocidade que muda a cada frame |
| 2 | Pulo estilo Mario | segurar o botão pula mais alto, e soltar no meio corta o pulo | controle fino do pulo |
| 3 | Resolução pixelada e tela cheia | o jogo roda em 320×180 ampliado e alterna tela cheia sem distorcer | `RenderTexture2D`, escala |
| 4 | Fase com blocos | uma fase em matriz é desenhada, e o jogador colide com os blocos por cima, por baixo e pelos lados | colisão AABB, lado da colisão |
| 5 | Chaves e saída | pegar todas as chaves libera a saída, a saída conclui a fase, e cair num buraco reinicia | fluxo da fase |
| 6 | Câmera | uma fase mais larga que a tela, com a câmera seguindo o jogador sem sair dos limites | `Camera2D` |
| 7 | Colecionáveis | itens opcionais com contagem própria | contagem por fase |
| 8 | Menu e seleção de fases | menu principal, seleção com bloqueadas/liberadas/concluídas, progresso salvo e fases revisitáveis | estados + persistência |
| 9 | Configurações | volumes, tela cheia e nome, salvos e carregados do arquivo | arquivo de configuração |
| 10 | Inimigo e plataforma móvel | inimigo que anda e morre pisado; plataforma que carrega o jogador | interação por lado |
| 11 | Fases em arquivo | as fases são lidas de `fases/*.txt` | arquivo → matriz |
| 12 | Conteúdo | as 5 fases desenhadas e testadas | design de fase |
| 13 | Polimento | sprites pixel art, fonte com acentos, sons, música e mapa visual da ilha | |
| 14 | Idiomas | inglês e espanhol preenchidos na tabela e opção no menu | tabela de textos |
| 15 | Release v1.0 | `.zip` no GitHub testado fora da pasta, README com GIF e créditos | |

## 10. Reaproveitado do HORDAS

- Máquina de estados com `enum` e detecção de troca com `estado_anterior`
- Delta time e timers acumuladores
- `constantes.h` em vez de números mágicos
- Função de texto centralizado (agora com `Font` e `MeasureTextEx`)
- Música por estado e efeitos sonoros
- Organização em módulos `.c`/`.h`, `.gitignore`, release com `.zip`

## 11. Antes de começar a meta 1

- **Repositório:** clonar o repositório `platye` do GitHub para esta pasta (ou ligar esta pasta a ele com `git init` + `git remote add`).
- **`.gitignore`:** `*.exe`, `save.txt` e o arquivo de configurações.
- **`.vscode`:** os arquivos atuais vêm do modelo antigo, que compila só um arquivo. Eles precisam listar todos os `.c`, como foi feito no HORDAS.
- **Regra dos textos:** desde o primeiro `DrawText`, usar a tabela de textos.

## 12. Forma de trabalho

- O Pedro escreve o código. O Claude revisa, aponta erros com exemplos numéricos e orienta, sem entregar soluções prontas.
- Conteúdo novo: primeiro o essencial, depois perguntas e detalhes.
- Uma mudança por vez, com commit a cada meta concluída.
