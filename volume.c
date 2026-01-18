// Modifies the volume of an audio file

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// Number of bytes in .wav header
const int HEADER_SIZE = 44;

int main(int argc, char *argv[])
{
    // Check command-line arguments
    if (argc != 4)
    {
        printf("Usage: ./volume input.wav output.wav factor\n");
        return 1;
    }

    // Open files and determine scaling factor
    FILE *input = fopen(argv[1], "r");
    if (input == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    FILE *output = fopen(argv[2], "w");
    if (output == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    float factor = atof(argv[3]);

    // TODO: Copy header from input file to output file
    uint8_t HBUFFER[HEADER_SIZE];

    fread(HBUFFER, HEADER_SIZE, 1, input);
    fwrite(HBUFFER, HEADER_SIZE, 1, output);
    // TODO: Read samples from input file and write updated data to output file
    // first 2 byte single buffer but signed.
    int16_t BBUFFER;
    // & used with buffer in this case to point the the buffers (body) location,
    // or may be we use & in the cases where the coded buffers are not defined as arrays.
    while (fread(&BBUFFER, sizeof(int16_t), 1, input) != 0)
    {
        BBUFFER *= factor;

        fwrite(&BBUFFER, sizeof(int16_t), 1, output);
    }
    // Close files
    fclose(input);
    fclose(output);
}
