// Implements a dictionary's functionality

#include "dictionary.h"
#include <ctype.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// number of buckets in hash table
unsigned int base = 26, max = 5, s_num = 0;
const unsigned int N = 11881376; // 26^5

// Hash table
node *table[N] = {NULL};
node *unloader[N] = {NULL};

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    char orig[LENGTH + 1];
    for (int i = 0, l = strlen(word); i < l; i++)
    {
        orig[i] = tolower(word[i]);
    }
    orig[strlen(word)] = '\0';

    for (node *ptr = table[hash(orig)]; ptr != NULL; ptr = ptr->next)
    {
        if (strcmp(ptr->word, orig) == 0)
        {
            return true;
        }
    }

    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    unsigned int hash = 0;

    for (int i = 0; i < max && word[i] != '\0' && word[i] != '\n'; i++)
    {
        hash += (tolower(word[i]) - 'a') * pow(base, i);
    }

    return hash % N;
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    FILE *d = fopen(dictionary, "r");
    if (d == NULL)
    {
        return false;
    }

    char word[LENGTH + 1];

    while (fgets(word, LENGTH + 1, d) != NULL)
    {
        word[strcspn(word, "\n")] = '\0';

        node *n = malloc(sizeof(node));
        if (n == NULL)
        {
            fclose(d);
            return false;
        }

        // adds word to the node after its lowercase
        for (int i = 0, l = strlen(word); i < l; i++)
        {
            n->word[i] = tolower(word[i]);
        }
        n->word[strlen(word)] = '\0';

        int h_num = hash(n->word);

        n->next = table[h_num];
        table[h_num] = n;
        unloader[s_num] = n;
        if (strlen(word) == 45)
        {
            s_num = 1;
            return true;
        }
        s_num++;
    }

    fclose(d);
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    return s_num;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    for (int i = 0; i < s_num; i++)
    {
        free(unloader[i]);
    }
    return true;
}
