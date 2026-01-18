#include <stdio.h>
#include <ctype.h>
#include <cs50.h>
#include <string.h>
#include <math.h>

int count_letters(string text);
int count_words(string text);
int count_sentences(string text);


int main (void)
{
//Prompt the user for some text
string text = get_string("Text: ");
//Count the number of letters, words, and sentences in the text
int letters = count_letters(text);
int Words = count_words(text);
int sentences = count_sentences(text);
//Compute the Coleman-Liau index
float L = (float)letters / (float)Words * 100;
float S = (float)sentences / (float)Words * 100;
int index = round(0.0588 * L - 0.296 * S - 15.8);
//Print the grade level
if (index < 1)
{
    printf("Before grade 1");
}
else if (index > 16)
{
    printf("Grade 16+");
}
else{
printf("Grade: %i\n", index);
}
}

int count_letters(string text)
{
    int level = 0;
    for (int i = 0, len = strlen(text); i < len; i++)
    {
        if (isalpha(text[i]))
        {
            level++;
        }
        else
        {
            level += 0;
        }
    }
    return level;
}

int count_words(string text)
{
int level = 1;
    for (int i = 0, len = strlen(text); i < len; i++)
    {
        if (isspace(text[i]))
        {
            level ++;
        }
        else
        {
            level += 0;
        }
    }
    return level;
}

int count_sentences(string text)
{
    int level = 0;
    for (int i = 0, len = strlen(text); i < len; i++)
    {
        if (ispunct(text[i]))
        {
            level ++;
        }
        else
        {
            level += 0;
        }
    }
    return level;
}
