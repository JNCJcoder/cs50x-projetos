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

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    int Gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};

    int Gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    RGBTRIPLE temporary[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int Gx_blue = 0;
            int Gx_green = 0;
            int Gx_red = 0;

            int Gy_blue = 0;
            int Gy_green = 0;
            int Gy_red = 0;

            for (int Gi = -1; Gi < 2; Gi++)
            {
                for (int Gj = -1; Gj < 2; Gj++)
                {

                    if (((i + Gi) < 0) || ((i + Gi) > (height - 1)))
                    {
                        continue;
                    }

                    if (((j + Gj) < 0) || ((j + Gj) > (width - 1)))
                    {
                        continue;
                    }

                    int G_blue = image[i + Gi][j + Gj].rgbtBlue;
                    int G_green = image[i + Gi][j + Gj].rgbtGreen;
                    int G_red = image[i + Gi][j + Gj].rgbtRed;

                    int G_x = Gx[Gi + 1][Gj + 1];
                    int G_y = Gy[Gi + 1][Gj + 1];

                    Gx_blue += G_blue * G_x;
                    Gx_green += G_green * G_x;
                    Gx_red += G_red * G_x;

                    Gy_blue += G_blue * G_y;
                    Gy_green += G_green * G_y;
                    Gy_red += G_red * G_y;
                }
            }

            int red = round(sqrt(Gx_red * Gx_red + Gy_red * Gy_red));
            int green = round(sqrt(Gx_green * Gx_green + Gy_green * Gy_green));
            int blue = round(sqrt(Gx_blue * Gx_blue + Gy_blue * Gy_blue));

            temporary[i][j].rgbtBlue = (uint8_t) ((blue > 255) ? 255 : blue);
            temporary[i][j].rgbtGreen = (uint8_t) ((green > 255) ? 255 : green);
            temporary[i][j].rgbtRed = (uint8_t) ((red > 255) ? 255 : red);
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j] = temporary[i][j];
        }
    }
}
