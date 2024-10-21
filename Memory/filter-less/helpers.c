#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            uint8_t blue = image[i][j].rgbtBlue;
            uint8_t green = image[i][j].rgbtGreen;
            uint8_t red = image[i][j].rgbtRed;

            uint8_t gray = round((blue + green + red) / 3.0);

            image[i][j].rgbtBlue = gray;
            image[i][j].rgbtGreen = gray;
            image[i][j].rgbtRed = gray;
        }
    }
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            uint8_t blue = image[i][j].rgbtBlue;
            uint8_t green = image[i][j].rgbtGreen;
            uint8_t red = image[i][j].rgbtRed;

            int newBlue = round((0.272 * red) + (0.534 * green) + (0.131 * blue));
            int newGreen = round((0.349 * red) + (0.686 * green) + (0.168 * blue));
            int newRed = round((0.393 * red) + (0.769 * green) + (0.189 * blue));

            int sepiaBlue = newBlue > 255 ? 255 : newBlue;
            int sepiaGreen = newGreen > 255 ? 255 : newGreen;
            int sepiaRed = newRed > 255 ? 255 : newRed;

            image[i][j].rgbtBlue = sepiaBlue;
            image[i][j].rgbtGreen = sepiaGreen;
            image[i][j].rgbtRed = sepiaRed;
        }
    }
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    int half_width = width / 2;

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < half_width; j++)
        {
            int reflect_j = width - j - 1;

            uint8_t blue = image[i][j].rgbtBlue;
            uint8_t green = image[i][j].rgbtGreen;
            uint8_t red = image[i][j].rgbtRed;

            image[i][j].rgbtBlue = image[i][reflect_j].rgbtBlue;
            image[i][j].rgbtGreen = image[i][reflect_j].rgbtGreen;
            image[i][j].rgbtRed = image[i][reflect_j].rgbtRed;

            image[i][reflect_j].rgbtBlue = blue;
            image[i][reflect_j].rgbtGreen = green;
            image[i][reflect_j].rgbtRed = red;
        }
    }
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            float blue = 0;
            float green = 0;
            float red = 0;

            int counter = 0;

            for (int h = -1; h < 2; h++)
            {
                for (int w = -1; w < 2; w++)
                {
                    if (((i + h) < 0) || ((i + h) > (height - 1)))
                    {
                        continue;
                    }

                    if (((j + w) < 0) || ((j + w) > (width - 1)))
                    {
                        continue;
                    }

                    blue += image[i + h][j + w].rgbtBlue;
                    red += image[i + h][j + w].rgbtRed;
                    green += image[i + h][j + w].rgbtGreen;

                    counter++;
                }
            }

            copy[i][j].rgbtBlue = round(blue / counter);
            copy[i][j].rgbtGreen = round(green / counter);
            copy[i][j].rgbtRed = round(red / counter);
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j].rgbtBlue = copy[i][j].rgbtBlue;
            image[i][j].rgbtGreen = copy[i][j].rgbtGreen;
            image[i][j].rgbtRed = copy[i][j].rgbtRed;
        }
    }
}
