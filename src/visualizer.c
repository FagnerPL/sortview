#include <ncurses.h>
#include <string.h>
#include <stdlib.h>
#include "visualizer.h"

void init_screen(void)
{
    initscr();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);  // habilita setas do teclado
    start_color();
    // nodelay(stdscr, FALSE);

    // idlok(stdscr, TRUE);
    // idcok(stdscr, TRUE);

    init_pair(1, COLOR_CYAN, COLOR_BLACK);    // barra normal
    init_pair(2, COLOR_RED, COLOR_BLACK);     // barra comparando
    init_pair(3, COLOR_GREEN, COLOR_BLACK);   // barra ordenada
    init_pair(4, COLOR_BLACK, COLOR_CYAN);    // item selecionado no menu
    init_pair(5, COLOR_YELLOW, COLOR_BLACK);  // destaques do menu
}

void end_screen(void)
{
    endwin();
}

void draw_array(int *array, int size, int highlight1, int highlight2)
{
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    erase();

    int bar_width = max_x / size;

    for (int i = 0; i < size; i++)
    {
        if (i == highlight1 || i == highlight2)
            attron(COLOR_PAIR(2));
        else
            attron(COLOR_PAIR(1));

        int bar_height = array[i];
        for (int row = 0; row < bar_height; row++)
        {
            int y = max_y - 1 - row;
            int x = i * bar_width;
            for (int w = 0; w < bar_width - 1; w++)
                mvaddch(y, x + w, ' ' | A_REVERSE);
        }

        attroff(COLOR_PAIR(1));
        attroff(COLOR_PAIR(2));
    }

    refresh();
}

Config show_menu(void)
{
    const char *algorithms[] = {
        "Bubble Sort",
        "Selection Sort",
        "Insertion Sort",
        "Merge Sort",
        "Quick Sort"
    };
    int num_algorithms = 5;

    Config config = {0, 20, 50};  // valores padrão
    int selected = 0;
    int ch;

    while (1)
    {
        int max_y, max_x;
        getmaxyx(stdscr, max_y, max_x);
        (void)max_y;

        clear();

        // Título
        attron(COLOR_PAIR(5) | A_BOLD);
        mvprintw(2, (max_x - 20) / 2, "== SORT VISUALIZER ==");
        attroff(COLOR_PAIR(5) | A_BOLD);

        // Lista de algoritmos
        mvprintw(4, (max_x - 20) / 2, "Algoritmo:");
        for (int i = 0; i < num_algorithms; i++)
        {
            if (i == selected)
            {
                attron(COLOR_PAIR(4) | A_BOLD);
                mvprintw(5 + i, (max_x - 20) / 2, "> %s", algorithms[i]);
                attroff(COLOR_PAIR(4) | A_BOLD);
            }
            else
            {
                mvprintw(5 + i, (max_x - 20) / 2, "  %s", algorithms[i]);
            }
        }

        // Configurações
        attron(COLOR_PAIR(5));
        mvprintw(11, (max_x - 20) / 2, "Tamanho do array: %d", config.size);
        mvprintw(12, (max_x - 20) / 2, "Velocidade:       %d ms", config.delay_ms);
        attroff(COLOR_PAIR(5));

        // Instruções
        mvprintw(14, (max_x - 20) / 2, "[UP/DOWN] Algoritmo");
        mvprintw(15, (max_x - 20) / 2, "[A/Z] Tamanho  (+/-)");
        mvprintw(16, (max_x - 20) / 2, "[S/X] Velocidade (+/-)");
        mvprintw(17, (max_x - 20) / 2, "[ENTER] Iniciar  [Q] Sair");

        refresh();

        ch = getch();

        switch (ch)
        {
            case KEY_UP:
                selected = (selected - 1 + num_algorithms) % num_algorithms;
                break;
            case KEY_DOWN:
                selected = (selected + 1) % num_algorithms;
                break;
            case 'a': case 'A':
                if (config.size < 60) config.size += 5;
                break;
            case 'z': case 'Z':
                if (config.size > 5) config.size -= 5;
                break;
            case 's': case 'S':
                if (config.delay_ms < 500) config.delay_ms += 10;
                break;
            case 'x': case 'X':
                if (config.delay_ms > 10) config.delay_ms -= 10;
                break;
            case '\n': case KEY_ENTER:
                config.algorithm = selected;
                return config;
            case 'q': case 'Q':
                end_screen();
                exit(0);
        }
    }
}