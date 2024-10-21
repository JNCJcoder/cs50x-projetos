#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 512

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: ./recover FILE\n");
        return 1;
    }

    FILE *card = fopen(argv[1], "r");
    FILE *output = NULL;

    uint8_t buffer[BUFFER_SIZE];
    char imageName[8];
    int images = 0;

    while (fread(buffer, 1, BUFFER_SIZE, card) == BUFFER_SIZE)
    {
        if (buffer[0] == 0xFF && buffer[1] == 0xD8 && buffer[2] == 0xFF)
        {
            if (buffer[3] >= 0xE0 && buffer[3] <= 0xEF)
            {
                if (images > 0)
                {
                    fclose(output);
                }

                sprintf(imageName, "%03d.jpg", images);

                output = fopen(imageName, "w");

                if (output == NULL)
                {
                    fprintf(stderr, "Could not create %s.\n", imageName);
                    return 3;
                }

                images++;
            }
        }

        if (output != NULL)
        {
            fwrite(buffer, BUFFER_SIZE, 1, output);
        }
    }

    fclose(output);
    fclose(card);
}
