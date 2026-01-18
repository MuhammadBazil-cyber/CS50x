#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

int main(int argc, char *argv[])
{
    // Accept a single command-line argument
    if(argc != 2)
    {
        printf("Usage: ./recover FILE\n");
        return 1;
    }
    // Open the memory card
    FILE *card = fopen(argv[1],"r");
    // safety precautions from programmers end.
    if(card == NULL) //fopen returning NULL typically indicates that the file could not be opened.
    {
        printf("FILE WAS NOT OPENED PROPERLY, ERROR NULL\n");
        return 2;
    }
    // While there's still data left to read from the memory card
    uint8_t Buffer[512];
    bool found_jpg = false;
    char jpg_name[8];
    //jpg_name is an array that stores the file name as a string.
    int counter = 0;
    FILE *img = NULL;
    //In simple words, FILE *img = NULL; is a line of code in C that declares a pointer to a file.
    //The FILE *img part means that img is a pointer to a file, and the = NULL part means that it currently points to nothing.
    //This is often done to initialize a pointer before it is used to open a file.
    while (fread(Buffer, 1, 512, card) == 512)
    {
        if(Buffer[0] == 0xff && Buffer[1] == 0xd8 && Buffer[2] == 0xff && (Buffer[3] & 0xf0) == 0xe0)
        {
            // Create JPEGs from the data
            if(found_jpg)
            {
                fclose(img);
            }
            else
            {
                found_jpg = true;
            }
            //The sprintf function is used to format and store a string in a character array.
            //It’s similar to printf, but instead of printing to the screen, it writes to a string.
            sprintf(jpg_name, "%03i.jpg", counter);
            img = fopen(jpg_name, "w");
            //when you use fopen, you’re passing the string stored in jpg_name as the file name to open.
            if(img == NULL)
            {
                fclose(img);
                printf("File was not created %s\n", jpg_name);
                return 1;
            }
            counter++;
        }
       if (found_jpg)
       {
         fwrite(Buffer, 1, 512, img);
       }
    }
    fclose(card);
    fclose(img);
}
