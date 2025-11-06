# Batalha Naval

Um jogo clássico de Batalha Naval implementado em C para jogar contra o computador.

## Como Jogar

1. **Compilação**: Compile o programa usando um compilador C
   ```bash
   gcc batalhanaval.c -o batalhanaval
   ```

2. **Execução**: Execute o programa
   ```bash
   ./batalhanaval
   ```

3. **Posicionamento**: Posicione seus 3 navios no tabuleiro 5x5 digitando linha e coluna (ex: 1 2)

4. **Ataques**: Digite as coordenadas para atacar o tabuleiro inimigo

## Regras

- Tabuleiro 5x5
- 3 navios por jogador
- Símbolos:
  - `~` = Água
  - `N` = Navio
  - `X` = Navio atingido
  - `O` = Tiro na água
- Vence quem afundar todos os navios do oponente primeiro

## Requisitos

- Compilador C (GCC recomendado)
- Sistema operacional compatível com C padrão