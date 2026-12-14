#include <stdio.h>
#include "view.h"
#include "edit.h"

int main()
{
    int choice;
    char filename[100];
    while (1)
    {
        printf("\n");
        printf("================================\n");
        printf("          MP3 TAG READER\n");
        printf("================================\n");
        printf("1. View MP3 Tags\n");
        printf("2. Edit MP3 Tags\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
            case 1:
                printf("Enter MP3 file name: ");
                scanf("%99s", filename);
                view(filename);
                break;
            case 2:
                printf("Enter MP3 file name: ");
                scanf("%99s", filename);
                edit(filename);
                break;
            case 3:
                printf("\nExiting MP3 Tag Reader...\n");
                return 0;
            default:
                printf("\nInvalid choice!\n");
                printf("Please enter 1, 2 or 3.\n");
                break;
        }
    }
    return 0;
}