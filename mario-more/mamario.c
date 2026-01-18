#include <stdio.h>
#include <cs50.h>
// this is the prototype for the function that you made.
void print_row(int spaces, int width);

int main (void)
{
    // you can only declare a variable once and it can be declared separately and assigned a value separately.
    // below is a do while loop.
    int n;
   do
    {
    n = get_int("Positive integer: ");
    }
    while (n < 1 || n > 8);
    // || is used for or in boolean expressions and && represents and betweem booelean expressions.

    for (int j = 0; j < n; j++)
    {
        // for (int z = 0; z < n - (j + 1) ; z++)
        // {
        // printf(" ");
        // }

        print_row(n - (j + 1), j + 1);
    }
}
// this is how you make your own function
// this is how you can run mario.c effectively with defining function having 2 inputs. code is executed down the lines.
void print_row(int spaces, int width)
{
    for (int z = 0; z < spaces; z++)
    {
        printf(" "); }

    for (int i = 0; i < width; i++)
    {
        printf("#");
    }
    printf("\n");
}
