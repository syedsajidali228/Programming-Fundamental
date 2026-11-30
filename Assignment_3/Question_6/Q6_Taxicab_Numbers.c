 // Name: Syed Sajid Ali
// Section: BAI-1A
// Assignment: 3
// Question: Q6 - TAXICAB NUMBERS

#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    unsigned long long first_number;
    unsigned long long second_number;
    unsigned long long sum;
} Node;

void add_to_heap(Node **heap, int *heap_size, int *heap_capacity, Node node)
{
    int index, parent;

    if (*heap_size == *heap_capacity)
    {
        *heap_capacity = *heap_capacity * 2;
        *heap = (Node *)realloc(*heap, *heap_capacity * sizeof(Node));
    }

    index = *heap_size;
    (*heap)[index] = node;
    (*heap_size)++;

    while (index > 0)
    {
        parent = (index - 1) / 2;

        if ((*heap)[index].sum < (*heap)[parent].sum)
        {
            Node temp = (*heap)[index];
            (*heap)[index] = (*heap)[parent];
            (*heap)[parent] = temp;
            index = parent;
        }
        else
        {
            break;
        }
    }
}


Node remove_min(Node *heap, int *heap_size)
{
    Node min_node;
    int index, left, right, smallest;

    min_node = heap[0];
    heap[0] = heap[*heap_size - 1];
    (*heap_size)--;

    index = 0;
    while (1)
    {
        left = 2 * index + 1;
        right = 2 * index + 2;
        smallest = index;

        if (left < *heap_size && heap[left].sum < heap[smallest].sum)
        {
            smallest = left;
        }

        if (right < *heap_size && heap[right].sum < heap[smallest].sum)
        {
            smallest = right;
        }

        if (smallest != index)
        {
            Node temp = heap[index];
            heap[index] = heap[smallest];
            heap[smallest] = temp;
            index = smallest;
        }
        else
        {
            break;
        }
    }

    return min_node;
}


int main(int argc, char *argv[])
{
    int N, found_count;
    int heap_size, heap_capacity;

    Node *heap;
    Node current_node;

    unsigned long long previous_sum;
    unsigned long long first_a, first_b, second_a, second_b;

    int pair_count;

    if (argc != 2)
    {
        printf("Please enter N as a command-line argument.\n");
        return 1;
    }

    N = atoi(argv[1]);

    if (N < 1)
    {
        printf("N must be at least 1.\n");
        return 1;
    }

    heap_capacity = 8;
    heap_size = 0;

    heap = (Node *)malloc(heap_capacity * sizeof(Node));


    Node start_node;

    start_node.first_number = 1;
    start_node.second_number = 1;
    start_node.sum = 1ULL * 1 * 1 + 1ULL * 1 * 1;

    add_to_heap(&heap, &heap_size, &heap_capacity, start_node);


    found_count = 0;
    previous_sum = 0;
    pair_count = 0;

    first_a = first_b = second_a = second_b = 0;


    while (found_count < N)
    {
        current_node = remove_min(heap, &heap_size);

        if (pair_count == 0)
        {
            previous_sum = current_node.sum;
            first_a = current_node.first_number;
            first_b = current_node.second_number;
            pair_count = 1;
        }
        else if (current_node.sum == previous_sum)
        {
            pair_count++;

            if (pair_count == 2)
            {
                second_a = current_node.first_number;
                second_b = current_node.second_number;
            }
        }
        else
        {
            if (pair_count >= 2)
            {
                found_count++;

                printf("%d. %llu = %llu^3 + %llu^3 = %llu^3 + %llu^3\n",
                       found_count, previous_sum,
                       first_a, first_b,
                       second_a, second_b);
            }

            previous_sum = current_node.sum;
            first_a = current_node.first_number;
            first_b = current_node.second_number;
            pair_count = 1;
        }


        unsigned long long next_number = current_node.second_number + 1;

        Node next_node;

        next_node.first_number = current_node.first_number;
        next_node.second_number = next_number;

        next_node.sum =
            current_node.first_number * current_node.first_number * current_node.first_number +
            next_number * next_number * next_number;

        add_to_heap(&heap, &heap_size, &heap_capacity, next_node);


        if (current_node.first_number == current_node.second_number)
        {
            Node diagonal_node;

            diagonal_node.first_number = current_node.first_number + 1;
            diagonal_node.second_number = current_node.first_number + 1;

            diagonal_node.sum =
                diagonal_node.first_number * diagonal_node.first_number * diagonal_node.first_number +
                diagonal_node.second_number * diagonal_node.second_number * diagonal_node.second_number;

            add_to_heap(&heap, &heap_size, &heap_capacity, diagonal_node);
        }
    }


    if (pair_count >= 2 && found_count < N)
    {
        found_count++;

        printf("%d. %llu = %llu^3 + %llu^3 = %llu^3 + %llu^3\n",
               found_count, previous_sum,
               first_a, first_b,
               second_a, second_b);
    }

    free(heap);

    return 0;
}