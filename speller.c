#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 45   // max length từ
#define DICT_SIZE 100000  // dự kiến số từ

// Simple hash table with chaining
typedef struct node
{
    char word[MAX_WORD_LEN + 1];
    struct node *next;
} node;

node *table[DICT_SIZE];

// Hash function (djb2)
unsigned int hash(const char *word)
{
    unsigned long hash = 5381;
    int c;
    while ((c = tolower(*word++)))
    {
        hash = ((hash << 5) + hash) + c;
    }
    return hash % DICT_SIZE;
}

// Load dictionary vào hash table
int load_dictionary(const char *dictionary_file)
{
    FILE *file = fopen(dictionary_file, "r");
    if (!file) return 0;

    char word[MAX_WORD_LEN + 1];
    while (fscanf(file, "%45s", word) != EOF)
    {
        node *n = malloc(sizeof(node));
        if (!n) return 0;
        strcpy(n->word, word);
        unsigned int h = hash(word);
        n->next = table[h];
        table[h] = n;
    }
    fclose(file);
    return 1;
}

// Check từ
int check_word(const char *word)
{
    unsigned int h = hash(word);
    node *cursor = table[h];
    while (cursor)
    {
        if (strcasecmp(cursor->word, word) == 0)
            return 1; // found
        cursor = cursor->next;
    }
    return 0; // not found
}

// Free memory
void unload_dictionary(void)
{
    for (int i = 0; i < DICT_SIZE; i++)
    {
        node *cursor = table[i];
        while (cursor)
        {
            node *tmp = cursor;
            cursor = cursor->next;
            free(tmp);
        }
    }
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: ./speller dictionary_file\n");
        return 1;
    }

    if (!load_dictionary(argv[1]))
    {
        printf("Could not load dictionary.\n");
        return 1;
    }

    char word[MAX_WORD_LEN + 1];
    printf("Enter word to check: ");
    scanf("%45s", word);

    if (check_word(word))
        printf("'%s' is spelled correctly!\n", word);
    else
        printf("'%s' is NOT in the dictionary.\n", word);

    unload_dictionary();
    return 0;
}

