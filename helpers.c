#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    // loop all over the pixels, using 2 loops as 2 dimentional arrangement of pixels.
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Calculating the average of all the channel values.
            int average = round((image[i][j].rgbtRed + image[i][j].rgbtGreen + image[i][j].rgbtBlue) / 3.0);
            // updating the channel values of the pixels.
            image[i][j].rgbtRed = average;
            image[i][j].rgbtGreen = average;
            image[i][j].rgbtBlue = average;
        }
    }
    return;
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
     for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // calculating channel values for sepia filter.
            int sepiaRed = round(.393 * image[i][j].rgbtRed + .769 * image[i][j].rgbtGreen + .189 * image[i][j].rgbtBlue);
            int sepiaGreen = round(.349 * image[i][j].rgbtRed + .686 * image[i][j].rgbtGreen + .168 * image[i][j].rgbtBlue);
            int sepiaBlue = round(.272 * image[i][j].rgbtRed + .534 * image[i][j].rgbtGreen + .131 * image[i][j].rgbtBlue);
            // Updating pixels whilst taking into account the greater than 255 channel values
            if(sepiaRed < 255)
            {
                image[i][j].rgbtRed = sepiaRed;
            } else if(sepiaRed > 255)
            {
                image[i][j].rgbtRed = 255;
            }

            if(sepiaGreen < 255)
            {
                image[i][j].rgbtGreen = sepiaGreen;
            } else if(sepiaGreen > 255)
            {
                image[i][j].rgbtGreen = 255;
            }

            if(sepiaBlue < 255)
            {
                image[i][j].rgbtBlue = sepiaBlue;
            } else if(sepiaBlue > 255)
            {
                image[i][j].rgbtBlue = 255;
            }
        }
        }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            // we will use temporary variable to store info from pixel to make it empty for swapping to take place.
            // Buffer is the temporary variable created to store image[i][j] data temporarily, always created by
            // initiallizing with the data type, in this case RGBTRIPLE.
            RGBTRIPLE Buffer = image[i][j];
            image[i][j] = image[i][(width - 1) - j];
            image[i][(width - 1) - j] = Buffer;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE temp[height][width];
// for storing the original values of image array into a temporary array for avoiding technical errors, due to already blurred.
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            temp[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int total_red = 0;
            int total_blue = 0;
            int total_green = 0;
            float counter = 0.0;

        for (int y = -1; y < 2; y++)
    {
        for (int x = -1; x < 2; x++)
        {
            int X = j + x;
            int Y = i + y;
// used for times when we donot have a 3 by 3 grid e.g corner values.
            if(X < 0 || X > (width - 1) || Y < 0 || Y > (height - 1))
            {
// In CS50, the continue statement is used in loops to skip the rest of the current iteration and move on to the next iteration
                continue;
            }
            total_red += image[Y][X].rgbtRed;
            total_blue += image[Y][X].rgbtBlue;
            total_green += image[Y][X].rgbtGreen;
            counter++;
        }
    }
            temp[i][j].rgbtRed = round(total_red / counter);
            temp[i][j].rgbtBlue = round(total_blue / counter);
            temp[i][j].rgbtGreen = round(total_green / counter);

        }
    }

     for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j] = temp[i][j];
        }
    }
    return;
}
