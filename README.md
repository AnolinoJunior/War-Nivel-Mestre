🗺️ Mini Jogo de Conquista de Territórios

Um jogo simples em C inspirado no estilo War, onde dois jogadores recebem missões aleatórias e competem para cumpri-las atacando territórios e administrando suas tropas.

⚙️ Funcionalidades

Criação dinâmica de um mapa com 10 territórios.

Cada território possui:

Nome (ex: "Território 1")

Cor ("Vermelho" ou "Azul")

Quantidade aleatória de tropas (1 a 10)

Dois jogadores recebem missões aleatórias dentre cinco possíveis.

O jogador pode escolher quais territórios vão atacar e defender.

O sistema de ataque usa rolagem de dados simulada (de 1 a 6).

O jogo segue por turnos, até que alguém cumpra sua missão.

Toda a memória alocada dinamicamente é liberada corretamente ao final.

🎯 Missões possíveis

Conquistar 3 territórios seguidos

Eliminar todas as tropas da cor Vermelho

Conquistar 2 territórios da cor Azul

Ter mais de 20 tropas no total

Manter 3 territórios com mais de 5 tropas

Cada jogador recebe uma dessas missões de forma aleatória no início da partida.

🧠 Regras básicas

Cada território tem uma cor (Vermelho ou Azul).

Jogadores se alternam nos turnos.

O ataque é feito entre dois territórios escolhidos pelo jogador:

Um atacante e um defensor (não podem ter a mesma cor).

Cada lado rola um dado (número aleatório entre 1 e 6).

Se o atacante vencer:

O defensor muda de cor.

As tropas são redistribuídas (metade do atacante vai para o novo território).

Se o defensor vencer:

O atacante perde 1 tropa.

O jogo termina quando um jogador atinge sua missão.

🧩 Estruturas e conceitos usados

Structs:

typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;


Alocação dinâmica:
Utiliza malloc() e calloc() para criar o mapa e as missões dos jogadores.

Funções principais:

atribuirMissao() → escolhe uma missão aleatória.

atacar() → executa o sistema de ataque entre territórios.

verificarMissao() → checa se o jogador completou sua missão.

exibirMapa() → mostra o estado atual dos territórios.

liberarMemoria() → libera toda a memória alocada.

🧮 Compilação e execução
💻 Compilando no terminal:
gcc jogo_territorios.c -o jogo

▶️ Executando:
./jogo

🧹 Boas práticas aplicadas

Uso de calloc e free para evitar vazamentos de memória.

Funções separadas e bem definidas (princípio de modularização).

strcpy_s e sprintf_s para maior segurança ao lidar com strings.

Verificação de ponteiros nulos antes do uso.

Loop de jogo com controle de turnos e encerramento limpo.

🧩 Melhorias possíveis

Permitir que o jogador escolha sua cor.

Adicionar mais jogadores.

Incluir reforços por turno.

Sistema de pontuação.

Interface gráfica simples (usando SDL ou ncurses).

👨‍💻 Anolino

Feito em linguagem C com o objetivo de praticar:

Estruturas (struct)

Manipulação de strings

Alocação dinâmica

Modularização e funções

Controle de fluxo com loops e condições
