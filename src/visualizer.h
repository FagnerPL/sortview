#ifndef VISUALIZER_H
#define VISUALIZER_H

// Configurações escolhidas pelo usuário no menu
typedef struct
{
    int algorithm;  // 0-4 (bubble, selection, insertion, merge, quick)
    int size;       // tamanho do array
    int delay_ms;   // velocidade da animação
} Config;

// Inicializa a tela ncurses
void init_screen(void);

// Encerra a tela ncurses
void end_screen(void);

// Desenha o array como barras no terminal
void draw_array(int *array, int size, int highlight1, int highlight2);

// Exibe o menu e retorna as configurações escolhidas
Config show_menu(void);

#endif