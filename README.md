# Tetris em C (GTK 3)

Implementação de Tetris em C com separação entre a lógica do jogo (`tetris.h` e `tetris.c`) e a interface gráfica com GTK 3 e Cairo (`main.c`).

## Pré-requisitos (Ubuntu / Debian)

```bash
sudo apt-get update
sudo apt-get install -y build-essential libgtk-3-dev pkg-config
```

## Como compilar e executar

```bash
make
./tetris
```

Para remover os arquivos compilados:

```bash
make clean
```

## Controles

* **Mover esquerda / direita:** `A` / `D` ou setas `←` / `→`
* **Girar peça:** `W` ou seta `↑`
* **Descer mais rápido:** `S` ou seta `↓`
* **Queda rápida (hard drop):** `Espaço`
* **Sair:** `Q` ou `ESC`

## Próximos passos

* Exibir pontuação, linhas eliminadas e aviso de Game Over na janela
* Adicionar previsão da próxima peça e aumento gradual de velocidade
* Implementar rotação com *wall kick* e peça *hold*
