#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include "visualizer.h"
#include "algorithms.h"

// Gera um array aleatório com valores proporcionais ao terminal
void generate_array(int *array, int size)
{
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);
    (void)max_x;

    for (int i = 0; i < size; i++)
        array[i] = (rand() % (max_y - 4)) + 1;
}

int main(void)
{
    srand(time(NULL));  // semente aleatória

    init_screen();

    while (1)
    {
        // Mostra o menu e pega as configurações
        Config config = show_menu();

        // Gera array aleatório
        int *array = malloc(config.size * sizeof(int));
        generate_array(array, config.size);

        // Executa o algoritmo escolhido
        switch (config.algorithm)
        {
            case 0: bubble_sort(array, config.size, config.delay_ms);    break;
            case 1: selection_sort(array, config.size, config.delay_ms); break;
            case 2: insertion_sort(array, config.size, config.delay_ms); break;
            case 3: merge_sort(array, config.size, config.delay_ms);     break;
            case 4: quick_sort(array, config.size, config.delay_ms);     break;
        }

        // Aguarda tecla e volta ao menu
        getch();
        free(array);
    }

    end_screen();
    return 0;
}