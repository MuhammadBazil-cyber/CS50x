#include <stdio.h>
#include <cs50.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

int main (int argc, string argv[])
{
    //Counting Command-Line Arguments

    if(argc < 2 || argc > 2)
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }

    //Checking the Key

    string keys = argv[1];

    for(int i = 0; i < strlen(keys); i++)
    {
        if(isalpha(keys[i]))
        {
            printf("Usage: ./caesar key\n");
                    return 1;
        }
    }

// one step Done and is working perfectly fine.
int key;
key = atoi(keys); // converts a string into a number.

string plaintext = get_string("plaintext: ");
printf("ciphertext: ");

for(int i = 0, len = strlen(plaintext); i < len; i++)
{
    if (isupper(plaintext[i]))
    {
        printf("%c", ((plaintext[i] - 65 + key) % 26) + 65);
    }
    else if (islower(plaintext[i]))
    {
        printf("%c", ((plaintext[i] - 97 + key) % 26) + 97);

    }
    else
    {
        printf("%c", plaintext[i]);
    }
}
printf("\n");



}
