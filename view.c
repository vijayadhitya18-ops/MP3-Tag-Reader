#include <stdio.h>
#include <string.h>
void view(char *filename)
{
    FILE *fp;
    unsigned char header[10];
    char title[256] = "";
    char artist[256] = "";
    char album[256] = "";
    char year[256] = "";
    char genre[256] = "";
    /*
     * Open MP3 file
     */
    fp = fopen(filename, "rb");
    if (fp == NULL)
    {
        printf("ERROR: Unable to open file\n");
        return;
    }
    /*
     * Read ID3 header
     */
    if (fread(header, 1, 10, fp) != 10)
    {
        printf("ERROR: Unable to read ID3 header\n");
        fclose(fp);
        return;
    }
    /*
     * Check ID3
     */
    if (header[0] != 'I' || header[1] != 'D' || header[2] != '3')
    {
        printf("ERROR: ID3 tag not found\n");
        fclose(fp);
        return;
    }
    /*
     * Display version
     */
    printf("\nID3 Version : 2.%d.%d\n", header[3], header[4]);

    /*
     * Calculate tag size
     */
    int tag_size;
    tag_size = ((header[6] & 0x7F) << 21) | ((header[7] & 0x7F) << 14) | ((header[8] & 0x7F) << 7) | (header[9] & 0x7F);
    printf("ID3 Tag Size: %d bytes\n", tag_size);
    /*
     * Count bytes processed
     */
    int bytes_read = 0;
    /*
     * Read frames
     */
    while (bytes_read + 10 <= tag_size)
    {
        char frame_id[5];
        unsigned char size_bytes[4];
        unsigned char flags[2];
        /*
         * Read frame ID
         */
        if (fread(frame_id, 1, 4, fp) != 4)
        {
            break;
        }
        frame_id[4] = '\0';
        /*
         * Padding
         */
        if (frame_id[0] == '\0')
        {
            break;
        }
        /*
         * Read frame size
         */
        if (fread(size_bytes, 1, 4, fp) != 4)
        {
            break;
        }
        /*
         * Read flags
         */
        if (fread(flags, 1, 2, fp) != 2)
        {
            break;
        }
        /*
         * Calculate frame size
         *
         * ID3v2.4 uses synchsafe integers.
         */
        int frame_size;
        frame_size = ((size_bytes[0] & 0x7F) << 21) | ((size_bytes[1] & 0x7F) << 14) | ((size_bytes[2] & 0x7F) << 7) | (size_bytes[3] & 0x7F);
        /*
         * Check frame size
         */
        if (frame_size > tag_size - bytes_read - 10)
        {
            break;
        }
        /*
         * Frame data
         */
        unsigned char data[256];
        if (frame_size == 0)
        {
            bytes_read = bytes_read + 10;
            continue;
        }
        if (frame_size < 256)
        {
            if (fread(data, 1, frame_size, fp) != (size_t)frame_size)
            {
                break;
            }
            /*
             * TXXX
             */
            if (strcmp(frame_id, "TXXX") == 0)
            {
                if (data[0] == 3)
                {
                    int i = 1;
                    printf("\nTXXX\n");
                    printf("Description : ");
                    while (i < frame_size && data[i] != '\0')
                    {
                        printf("%c", data[i]);
                        i++;
                    }
                    i++;
                    printf("\nValue       : ");
                    while (i < frame_size && data[i] != '\0')
                    {
                        printf("%c", data[i]);

                        i++;
                    }
                    printf("\n");
                }
            }
            /*
             * TIT2 = Title
             */
            else if (strcmp(frame_id, "TIT2") == 0)
            {
                int i = 1;
                int j = 0;
                while (i < frame_size && data[i] != '\0' && j < 255)
                {
                    title[j] = data[i];
                    i++;
                    j++;
                }
                title[j] = '\0';
            }
            /*
             * TPE1 = Artist
             */
            else if (strcmp(frame_id, "TPE1") == 0)
            {
                int i = 1;
                int j = 0;
                while (i < frame_size && data[i] != '\0' && j < 255)
                {
                    artist[j] = data[i];
                    i++;
                    j++;
                }
                artist[j] = '\0';
            }
            /*
             * TALB = Album
             */
            else if (strcmp(frame_id, "TALB") == 0)
            {
                int i = 1;
                int j = 0;
                while (i < frame_size && data[i] != '\0' && j < 255)
                {
                    album[j] = data[i];
                    i++;
                    j++;
                }
                album[j] = '\0';
            }
            /*
             * TDRC = Year
             */
            else if (strcmp(frame_id, "TDRC") == 0)
            {
                int i = 1;
                int j = 0;
                while (i < frame_size && data[i] != '\0' && j < 255)
                {
                    year[j] = data[i];
                    i++;
                    j++;
                }
                year[j] = '\0';
            }
            /*
             * TCON = Genre
             */
            else if (strcmp(frame_id, "TCON") == 0)
            {
                int i = 1;
                int j = 0;
                while (i < frame_size && data[i] != '\0' && j < 255)
                {
                    genre[j] = data[i];
                    i++;
                    j++;
                }
                genre[j] = '\0';
            }
            /*
             * TSSE = Encoder
             */
            else if (strcmp(frame_id, "TSSE") == 0)
            {
                printf("\nFrame ID   : TSSE\n");
                printf("Frame Data : ");
                for (int i = 1; i < frame_size; i++)
                {
                    if (data[i] >= 32 &&
                        data[i] <= 126)
                    {
                        printf("%c", data[i]);
                    }
                }

                printf("\n");
            }
        }
        else
        {
            /*
             * Large frame
             */
            fseek(fp, frame_size, SEEK_CUR);
        }
        /*
         * Frame header = 10 bytes
         *
         * Frame data = frame_size
         */
        bytes_read = bytes_read + 10 + frame_size;
    }
    /*
     * Display final information
     */
    printf("\n");
    printf("--------------------------------\n");
    printf("        MP3 TAG DETAILS\n");
    printf("--------------------------------\n");
    printf("Title   : %s\n", title);
    printf("Artist  : %s\n", artist);
    printf("Album   : %s\n", album);
    printf("Year    : %s\n", year);
    printf("Genre   : %s\n", genre);
    printf("--------------------------------\n");
    /*
     * Close file
     */
    fclose(fp);
}