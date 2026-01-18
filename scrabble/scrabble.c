#include <stdio.h>
#include <cs50.h>
#include <string.h>
#include <ctype.h>

int calculate_score(string words);

int Values[26] = {1, 3, 3, 2, 1, 4, 2, 4, 1, 8, 5, 1, 3, 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};

int main(void)
{
//Prompt for the user for two words
string word1 = get_string("Player 1: ");
string word2 = get_string("Player 2: ");
//Compute the score of each word
int score1 = calculate_score(word1);
int score2 = calculate_score(word2);
//Print the winner
if (score1 > score2)
{
    printf("Player 1 wins !\n");
}
else if (score1 < score2)
{
    printf("Player 2 wins !\n");
}
else if (score1 == score2)
{
    printf("Tie !\n");
}
}


int calculate_score(string words)
{
int scores = 0;
for (int i = 0, len = strlen(words); i < len; i++)
{
    if (isupper(words[i]))
    {
        scores += Values[words[i] - 'A'];
    }
    else if (islower(words[i])) // will check if its in range of small alphabets and vice versa with isupper.
    {
        scores += Values[words[i] - 'a'];
    }
    else
    {
        // just for sake of mental peace that all other characters other than alphabets will get 0 score.
        scores += 0;
    }
}
    return scores;
}
