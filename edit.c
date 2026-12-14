#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void edit(char *filename)
{
    FILE *fp;
    FILE *temp;

    unsigned char header[10];

    int choice;
    char new_value[200];
    char target_frame[5];

    /* Open MP3 for reading */
    fp = fopen(filename, "rb");

    if (fp == NULL)
    {
        printf("ERROR: Unable to open file\n");
        return;
    }

    /* Read ID3 header */
    if (fread(header, 1, 10, fp) != 10)
    {
        printf("ERROR: Unable to read ID3 header\n");
        fclose(fp);
        return;
    }

    /* Check ID3 signature */
    if (header[0] != 'I' ||
        header[1] != 'D' ||
        header[2] != '3')
    {
        printf("ERROR: ID3 tag not found\n");
        fclose(fp);
        return;
    }

    /*
     * Calculate old ID3 tag size.
     */
    int old_tag_size;

    old_tag_size = ((header[6] & 0x7F) << 21) |
                   ((header[7] & 0x7F) << 14) |
                   ((header[8] & 0x7F) << 7) |
                   (header[9] & 0x7F);

    /*
     * Display edit menu.
     */
    printf("\nWhat do you want to edit?\n");
    printf("1. Title\n");
    printf("2. Artist\n");
    printf("3. Album\n");
    printf("4. Year\n");
    printf("5. Genre\n");
    printf("6. Exit\n");

    printf("Enter your choice: ");
    scanf("%d", &choice);

    /*
     * Select corresponding ID3 frame.
     */
    switch (choice)
    {
        case 1:
            strcpy(target_frame, "TIT2");
            break;

        case 2:
            strcpy(target_frame, "TPE1");
            break;

        case 3:
            strcpy(target_frame, "TALB");
            break;

        case 4:
            strcpy(target_frame, "TDRC");
            break;

        case 5:
            strcpy(target_frame, "TCON");
            break;

        case 6:
            fclose(fp);
            return;

        default:
            printf("Invalid choice\n");
            fclose(fp);
            return;
    }

    /*
     * Get new value.
     */
    printf("Enter new value: ");
    scanf(" %199[^\n]", new_value);

    /*
     * New text frame data:
     *
     * 1 byte = encoding
     * text
     * 1 byte = NULL
     */
    int new_frame_data_size =
        1 + strlen(new_value) + 1;

    /*
     * Allocate memory for old tag.
     */
    unsigned char *old_tag;

    old_tag = malloc(old_tag_size);

    if (old_tag == NULL)
    {
        printf("ERROR: Memory allocation failed\n");
        fclose(fp);
        return;
    }

    /*
     * Read complete ID3 tag.
     */
    if (fread(old_tag, 1, old_tag_size, fp)
        != (size_t)old_tag_size)
    {
        printf("ERROR: Unable to read tag\n");

        free(old_tag);
        fclose(fp);
        return;
    }

    /*
     * Find how many bytes contain
     * actual frames.
     *
     * Padding starts with zero bytes.
     */
    int position = 0;

    while (position + 10 <= old_tag_size)
    {
        /*
         * Check for padding.
         */
        if (old_tag[position] == 0)
        {
            break;
        }

        /*
         * Read frame ID.
         */
        char frame_id[5];

        frame_id[0] = old_tag[position];
        frame_id[1] = old_tag[position + 1];
        frame_id[2] = old_tag[position + 2];
        frame_id[3] = old_tag[position + 3];
        frame_id[4] = '\0';

        /*
         * Read frame size.
         */
        int frame_size;

        frame_size =
            ((old_tag[position + 4] & 0x7F) << 21) |
            ((old_tag[position + 5] & 0x7F) << 14) |
            ((old_tag[position + 6] & 0x7F) << 7) |
            (old_tag[position + 7] & 0x7F);

        /*
         * Check that frame fits inside tag.
         */
        if (frame_size > old_tag_size - position - 10)
        {
            printf("ERROR: Invalid frame size\n");

            free(old_tag);
            fclose(fp);
            return;
        }

        /*
         * Move to next frame.
         */
        position = position + 10 + frame_size;
    }

    /*
     * 'position' is now the end of the
     * existing frames and beginning of padding.
     */
    int old_frames_size = position;

    /*
     * We will keep 100 bytes of padding.
     */
    int padding = 100;

    /*
     * New tag size:
     *
     * Existing frames
     * + new frame
     * + padding
     */
    int new_tag_size =
        old_frames_size +
        10 +
        new_frame_data_size +
        padding;

    /*
     * Create temporary MP3.
     */
    temp = fopen("temp.mp3", "wb");

    if (temp == NULL)
    {
        printf("ERROR: Unable to create temporary file\n");

        free(old_tag);
        fclose(fp);
        return;
    }

    /*
     * Update ID3 tag size in header.
     */
    header[6] = (new_tag_size >> 21) & 0x7F;
    header[7] = (new_tag_size >> 14) & 0x7F;
    header[8] = (new_tag_size >> 7) & 0x7F;
    header[9] = new_tag_size & 0x7F;

    /*
     * Write ID3 header.
     */
    fwrite(header, 1, 10, temp);

    /*
     * Copy existing frames,
     * EXCEPT the frame we want to edit.
     */
    position = 0;

    while (position < old_frames_size)
    {
        char frame_id[5];

        frame_id[0] = old_tag[position];
        frame_id[1] = old_tag[position + 1];
        frame_id[2] = old_tag[position + 2];
        frame_id[3] = old_tag[position + 3];
        frame_id[4] = '\0';

        /*
         * Get current frame size.
         */
        int frame_size;

        frame_size =
            ((old_tag[position + 4] & 0x7F) << 21) |
            ((old_tag[position + 5] & 0x7F) << 14) |
            ((old_tag[position + 6] & 0x7F) << 7) |
            (old_tag[position + 7] & 0x7F);

        int complete_frame_size =
            10 + frame_size;

        /*
         * If this is the frame being edited,
         * skip it.
         */
        if (strcmp(frame_id, target_frame) != 0)
        {
            fwrite(&old_tag[position],
                   1,
                   complete_frame_size,
                   temp);
        }

        /*
         * Move to next frame.
         */
        position = position + complete_frame_size;
    }

    /*
     * Now add the new frame.
     */
    fwrite(target_frame, 1, 4, temp);

    /*
     * Convert frame size to synchsafe format.
     */
    unsigned char frame_size_bytes[4];

    frame_size_bytes[0] =
        (new_frame_data_size >> 21) & 0x7F;

    frame_size_bytes[1] =
        (new_frame_data_size >> 14) & 0x7F;

    frame_size_bytes[2] =
        (new_frame_data_size >> 7) & 0x7F;

    frame_size_bytes[3] =
        new_frame_data_size & 0x7F;

    fwrite(frame_size_bytes, 1, 4, temp);

    /*
     * Frame flags.
     */
    unsigned char flags[2] = {0, 0};

    fwrite(flags, 1, 2, temp);

    /*
     * Encoding:
     *
     * 03 = UTF-8
     */
    unsigned char encoding = 3;

    fwrite(&encoding, 1, 1, temp);

    /*
     * Write new text.
     */
    fwrite(new_value,
           1,
           strlen(new_value),
           temp);

    /*
     * NULL terminator.
     */
    unsigned char zero = 0;

    fwrite(&zero, 1, 1, temp);

    /*
     * Write padding.
     */
    for (int i = 0; i < padding; i++)
    {
        fwrite(&zero, 1, 1, temp);
    }

    /*
     * Move original file pointer to
     * beginning of audio data.
     *
     * File structure:
     *
     * 10 bytes header
     * old_tag_size bytes ID3 tag
     * audio data
     */
    fseek(fp,
          10 + old_tag_size,
          SEEK_SET);

    /*
     * Copy audio data.
     */
    unsigned char buffer[1024];

    int count;

    while ((count = fread(buffer,
                          1,
                          sizeof(buffer),
                          fp)) > 0)
    {
        fwrite(buffer, 1, count, temp);
    }

    /*
     * Close files.
     */
    fclose(fp);
    fclose(temp);

    /*
     * Free memory.
     */
    free(old_tag);

    /*
     * Replace original MP3.
     */
    if (remove(filename) != 0)
    {
        printf("ERROR: Unable to remove old file\n");
        remove("temp.mp3");
        return;
    }

    if (rename("temp.mp3", filename) != 0)
    {
        printf("ERROR: Unable to replace original file\n");
        return;
    }

    printf("\n%s updated successfully!\n", target_frame);
}