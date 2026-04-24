#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include "algorithms.h"
#include "visualizer.h"

// Troca dois elementos do array
static void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(int *array, int size, int delay_ms)
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            // Destaca os dois elementos sendo comparados
            draw_array(array, size, j, j + 1);
            napms(delay_ms); // pausa em ms

            if (array[j] > array[j + 1])
                swap(&array[j], &array[j + 1]);
        }
    }

    // Desenha o array final ordenado
    draw_array(array, size, -1, -1);
}

void selection_sort(int *array, int size, int delay_ms)
{
    for (int i = 0; i < size - 1; i++)
    {
        int min_idx = i;

        for (int j = i + 1; j < size; j++)
        {
            draw_array(array, size, min_idx, j);
            napms(delay_ms);

            if (array[j] < array[min_idx])
                min_idx = j;
        }

        if (min_idx != i)
            swap(&array[i], &array[min_idx]);
    }

    draw_array(array, size, -1, -1);
}

void insertion_sort(int *array, int size, int delay_ms)
{
    for (int i = 1; i < size; i++)
    {
        int key = array[i];
        int j = i - 1;

        while (j >= 0 && array[j] > key)
        {
            draw_array(array, size, j, j + 1);
            napms(delay_ms);

            array[j + 1] = array[j];
            j--;
        }
        array[j + 1] = key;
    }
    draw_array(array, size, -1, -1);
}

// Merge Sort — função auxiliar de merge
static void merge(int *array, int left, int mid, int right, int delay_ms)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *L = malloc(n1 * sizeof(int));
    int *R = malloc(n2 * sizeof(int));

    for (int i = 0; i < n1; i++) L[i] = array[left + i];
    for (int j = 0; j < n2; j++) R[j] = array[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2)
    {
        draw_array(array, right + 1, left + i, mid + 1 + j);
        napms(delay_ms);

        if (L[i] <= R[j])
            array[k++] = L[i++];
        else
            array[k++] = R[j++];
    }

    while (i < n1) array[k++] = L[i++];
    while (j < n2) array[k++] = R[j++];

    free(L);
    free(R);
}

static void merge_sort_recursive(int *array, int left, int right, int size, int delay_ms)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;
        merge_sort_recursive(array, left, mid, size, delay_ms);
        merge_sort_recursive(array, mid + 1, right, size, delay_ms);
        merge(array, left, mid, right, delay_ms);
        draw_array(array, size, left, right);
        napms(delay_ms);
    }
}

void merge_sort(int *array, int size, int delay_ms)
{
    merge_sort_recursive(array, 0, size - 1, size, delay_ms);
    draw_array(array, size, -1, -1);
}

// Quick Sort — função auxiliar de partição
static int partition(int *array, int low, int high, int size, int delay_ms)
{
    int pivot = array[high];
    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        draw_array(array, size, j, high);
        napms(delay_ms);

        if (array[j] <= pivot)
        {
            i++;
            swap(&array[i], &array[j]);
        }
    }
    swap(&array[i + 1], &array[high]);
    return i + 1;
}

static void quick_sort_recursive(int *array, int low, int high, int size, int delay_ms)
{
    if (low < high)
    {
        int pi = partition(array, low, high, size, delay_ms);
        quick_sort_recursive(array, low, pi - 1, size, delay_ms);
        quick_sort_recursive(array, pi + 1, high, size, delay_ms);
    }
}

void quick_sort(int *array, int size, int delay_ms)
{
    quick_sort_recursive(array, 0, size - 1, size, delay_ms);
    draw_array(array, size, -1, -1);
}