#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "mp3.h"

void view_mp3(const char *filename)
{

    if (strstr(filename, ".mp3") == NULL)
    {
        printf("Error: Not an MP3 file.\n");
        return;
    }

    FILE *fp = fopen(filename, "rb");
    if (fp == NULL)
    {
        printf("Error: Unable to open file.\n");
        return;
    }

    char header[4] = {0};
    fread(header, 1, 3, fp);
    if (strcmp(header, "ID3") != 0)
    {
        printf("Error: No ID3 header found.\n");
        fclose(fp);
        return;
    }

    unsigned char ver[2];
    fread(ver, 1, 2, fp);
    if (ver[0] != 3)
    {
        printf("Error: Only ID3v2.3 supported.\n");
        fclose(fp);
        return;
    }

    unsigned char flags;
    fread(&flags, 1, 1, fp);

    unsigned char size_bytes[4];
    fread(size_bytes, 1, 4, fp);

    int tag_size =
        (size_bytes[0] << 21) | (size_bytes[1] << 14) | (size_bytes[2] << 7)  | (size_bytes[3]);

    long tag_start = ftell(fp);
    long tag_end = tag_start + tag_size;

    char title[100] = "";
    char artist[100] = "";
    char album[100] = "";
    char year[10] = "";
    char genre[50] = "";
    char composer[50] = "";

    while (ftell(fp) < tag_end)
    {
        char frame_id[5] = {0};
        fread(frame_id, 1, 4, fp);

        if (frame_id[0] == 0)
            break;

        unsigned char byte_size[4];
        fread(byte_size, 1, 4, fp);

        int size =
            (byte_size[0] << 24) | (byte_size[1] << 16) | (byte_size[2] << 8)  | (byte_size[3]);

        fseek(fp, 2, SEEK_CUR);

        if (size <= 1)
        {
            fseek(fp, size, SEEK_CUR);
            continue;
        }

        char *data = malloc(size + 1);
        fread(data, 1, size, fp);
        data[size] = '\0';
        char *value = data + 1;

        if (strcmp(frame_id, "TIT2") == 0)
        {
            strcpy(title, value);
        }

        else if (strcmp(frame_id, "TPE1") == 0)
        {
            strcpy(artist, value);
        }

        else if (strcmp(frame_id, "TALB") == 0)
        {
            strcpy(album, value);
        }

        else if (strcmp(frame_id, "TYER") == 0)
        {
            strcpy(year, value);
        }

        else if (strcmp(frame_id, "TCON") == 0)
        {
            strcpy(genre, value);
        }

        else if (strcmp(frame_id, "TCOM") == 0)
        {
            strcpy(composer, value);
        }

        else if (strcmp(frame_id, "COMM") == 0)
        {
            int index = 1;
            index += 3;
            while (index < size &&
                   data[index] != '\0')
            {
                index++;
            }

            index++;
            if (index < size)
            {
                strcpy(composer,
                       data + index);
            }
        }

        free(data);
    }

    printf("---------------------------------------\n");
    printf("MP3 TAG READER AND EDITOR FOR ID3V2\n");
    printf("----------------------------------------\n");
    printf("Title : %s\n", title);
    printf("Artist : %s\n", artist);
    printf("Album : %s\n", album);
    printf("Year : %s\n", year);
    printf("Genre : %s\n", genre);
    printf("Composer : %s\n", composer);
    printf("-----------------------------------------\n");

    fclose(fp);
}