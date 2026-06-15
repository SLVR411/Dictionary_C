// Implements a dictionary's functionality

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <strings.h>

#include "dictionary.h"

//number of words in dictionary
int word_count = 0;

// Represents a node in a hash table size
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// TODO: Choose number of buckets in hash table
#define N 15011 //prime number close to 15,000

// Hash table
node *table[N];

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // TODO
    int hfcnt = hash(word);
    node *cursor = table[hfcnt];
    while (cursor != NULL)
    {
        if (strcasecmp(cursor->word, word) == 0)
        {
            return true;
        }
        cursor = cursor->next;
    }
    return false;
    
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    unsigned long hash = 0;
    int c;

    // Iterate through each character in the word
    while ((c = *word++))
    {
        hash = (hash * 31) + tolower(c); // Multiply hash by 31 and add the character
    }

    // Return the hash value modulo the number of buckets
    return hash % N;
    
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // TODO
    //open the dictionary file
    FILE *input = fopen(dictionary, "r");
    if(input == NULL)
    {
        printf("dictionary unable to be opened\n");
        return false;
    }

    //read each word in the file
    char W[LENGTH + 2];
    while(fgets(W,LENGTH+2,input))
    {
        //remove \n
        W[strcspn(W, "\n")] = '\0';

        node *n = malloc(sizeof(node));
        if(n == NULL)
        {
            printf("Memory allocation failed");
            fclose(input);
            return false;
        }
        // copy the word into the node
        strcpy(n->word, W);
        n->next = NULL;
        
        //add each word to the hash table
        unsigned int index = hash (W);
        n->next = table[index];
        table[index]= n;
        word_count ++;
    }


    //close the dictionary
    fclose(input);
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    // TODO
    if(word_count < 1)
    {
        return 0;
    }
    else
    {
        return word_count;
    }
   
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    // Iterate through each bucket in the hash table
    for (int i = 0; i < N; i++)
    {
        // Set a cursor to the head of the linked list in the current bucket
        node *cursor = table[i];

        // Traverse the linked list and free each node
        while (cursor != NULL)
        {
            node *temp = cursor;  // Store the current node in a temporary pointer
            cursor = cursor->next; // Move to the next node
            free(temp);           // Free the current node
        }
    }

    return true; // Return true if all memory is successfully freed
}
