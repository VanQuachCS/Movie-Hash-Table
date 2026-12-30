// Van Quach 1002196157 //

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define HASHTABLESIZE 1000

typedef struct Movie
{
    char *title;

    float rating;

    char rating_code;

    int release_year;

    struct Movie *next_ptr;
}
MOVIE;

int MyHashFunction(char HashValue[])
{
    int i;

    int sum = 0;

    for (i = 0; i < strlen(HashValue); i++)
    {
        sum = sum + HashValue[i];
    }

    return sum % HASHTABLESIZE;
}

void AddNode(MOVIE *NewNode, MOVIE *IMDb[])
{
    int HashIndex = MyHashFunction(NewNode->title);

    MOVIE *TempPtr = IMDb[HashIndex];

    if (IMDb[HashIndex] == NULL)
    {
        #if PRINTINSERT
            printf("\nInserting %s at index %d\n", NewNode->title, HashIndex);
        #endif

        IMDb[HashIndex] = NewNode;
    }
    else
    {
        while (TempPtr->next_ptr != NULL)
        {
            TempPtr = TempPtr->next_ptr;
        }

        TempPtr->next_ptr = NewNode;

        #if PRINTINSERT
            printf("\nInserting %s at index %d\n", NewNode->title, HashIndex);
        #endif
    }
}

void FreeDynamicMemory(MOVIE *IMDb[])
{
    MOVIE *TempPtr = NULL;

    MOVIE *NextPtr = NULL;

    for (int i = 0; i < HASHTABLESIZE; i++)
    {
        TempPtr = IMDb[i];

        if (TempPtr != NULL)
        {
            while (TempPtr != NULL)
            {
                free(TempPtr->title);

                NextPtr = TempPtr->next_ptr;

                free(TempPtr);

                TempPtr = NextPtr;
            }
        }
    }
}

int DeleteNode(MOVIE *IMDb[])
{
    int result = 0;

    char LookupTitle[100] = {};

    printf("Enter the title of the movie to delete from the IMDb ");

    fgets(LookupTitle, sizeof(LookupTitle), stdin);

    if (LookupTitle[strlen(LookupTitle) - 1] == '\n')
    {
        LookupTitle[strlen(LookupTitle) - 1] = '\0';
    }

    int HashIndex = MyHashFunction(LookupTitle);

    MOVIE *TempPtr = IMDb[HashIndex];

    MOVIE *PrevPtr = NULL;

    if (TempPtr == NULL)
    {
        printf("\n\nMovie %s does not exist in the IMDb\n\n", LookupTitle);

        result = 0;
    }
    else
    {
        while (TempPtr != NULL)
        {
            if (strcmp(TempPtr->title, LookupTitle) == 0)
            {
                if (TempPtr == IMDb[HashIndex])
                {
                    IMDb[HashIndex] = TempPtr->next_ptr;

                    printf("\nMovie %s has been deleted from the IMDb\n\n", TempPtr->title);

                    free(TempPtr->title);

                    free(TempPtr);

                    TempPtr = NULL;
                }
                else
                {
                    PrevPtr->next_ptr = TempPtr->next_ptr;

                    printf("\nMovie %s has been deleted from the IMDb\n\n", TempPtr->title);

                    free(TempPtr->title);

                    free(TempPtr);

                    TempPtr = NULL;
                }

                result = 1;
            }
            else
            {
                PrevPtr = TempPtr;

                TempPtr = TempPtr->next_ptr;
            }
        }

        if (result == 0)
        {
            printf("\n\nMovie %s does not exist in the IMDb\n\n", LookupTitle);
        }
    }

    return result;
}

void DisplayHashTable(MOVIE *IMDb[])
{
    int i;

    MOVIE *TempPtr = NULL;

    for (i = 0; i < HASHTABLESIZE; i++)
    {
        TempPtr = IMDb[i];

        printf("\nIMDb[%d]-", i);

        if (TempPtr != NULL)
        {
            while (TempPtr != NULL)
            {
                printf("%s|", TempPtr->title);

                TempPtr = TempPtr->next_ptr;
            }
        }
    }
}

void ShowByLetter(MOVIE *IMDb[])
{
    int i;

    MOVIE *TempPtr = NULL;

    char LookupLetter = 'A';

    printf("\n\nEnter a letter of the alphabet ");

    scanf(" %c", &LookupLetter);

    LookupLetter = toupper(LookupLetter);

    for (i = 0; i < HASHTABLESIZE; i++)
    {
        TempPtr = IMDb[i];

        if (TempPtr != NULL)
        {
            while (TempPtr != NULL)
            {
                if (toupper(TempPtr->title[0]) == LookupLetter)
                {
                    printf("%s\n", TempPtr->title);
                }

                TempPtr = TempPtr->next_ptr;
            }
        }
    }
}

void ShowByTitle(MOVIE *IMDb[])
{
    int FoundIt = 0;

    MOVIE *TempPtr = NULL;

    char LookupTitle[100] = {};

    printf("\n\nEnter Movie's title ");

    fgets(LookupTitle, sizeof(LookupTitle), stdin);

    if (LookupTitle[strlen(LookupTitle) - 1] == '\n')
    {
        LookupTitle[strlen(LookupTitle) - 1] = '\0';
    }

    #if TIMING
        clock_t start, end;

        start = clock();
    #endif

    for (int i = 0; i < HASHTABLESIZE; i++)
    {
        TempPtr = IMDb[i];

        if (TempPtr != NULL)
        {
            while (TempPtr != NULL)
            {
                if (strcmp(TempPtr->title, LookupTitle) == 0)
                {
                    #if TIMING
                        end = clock();

                        printf("\n\nSearch took %ld tics\n\n", end - start);
                    #endif

                    FoundIt = 1;

                    printf("\n\n%s\n", TempPtr->title);

                    printf("Rating\t\t%.1f\n", TempPtr->rating);

                    printf("Rating Code\t%c\n", TempPtr->rating_code);

                    printf("Release Year\t%d\n", TempPtr->release_year);
                }

                TempPtr = TempPtr->next_ptr;
            }
        }
    }

    if (FoundIt == 0)
    {
        printf("\n\nMovie %s not found in IMDb\n\n", LookupTitle);
    }
}

void AddMovie(MOVIE *IMDb[])
{
    int HashIndex = 0;

    MOVIE *NewNode;

    char TempBuffer[100] = {};

    NewNode = malloc(sizeof(MOVIE));

    NewNode->next_ptr = NULL;

    printf("\n\nEnter new Movie's title ");

    fgets(TempBuffer, sizeof(TempBuffer), stdin);

    if (TempBuffer[strlen(TempBuffer) - 1] == '\n')
    {
        TempBuffer[strlen(TempBuffer) - 1] = '\0';
    }

    NewNode->title = malloc(strlen(TempBuffer) * sizeof(char) + 1);

    strcpy(NewNode->title, TempBuffer);

    printf("\n\nEnter %s's rating ", NewNode->title);

    scanf("%f", &(NewNode->rating));

    printf("\n\nEnter %s's rating code (G - General Audiences / P - Parental Guidance / R - Restricted) ", NewNode->title);

    scanf(" %c", &(NewNode->rating_code));

    if ((NewNode->rating_code != 'G') || (NewNode->rating_code != 'P') || (NewNode->rating_code != 'R'))
    {
        printf("Invalid code. Enter %s's rating code (G - General Audiences / P - Parental Guidance / R - Restricted) ", NewNode->title);

        scanf(" %c", &(NewNode->rating_code));
    }

    NewNode->rating_code = toupper(NewNode->rating_code);

    printf("\n\nEnter %s's releasing year ", NewNode->title);

    scanf("%d", &(NewNode->release_year));

    AddNode(NewNode, IMDb);
}

int ReadFileIntoHashTable(int argc, char *argv[], MOVIE *IMDb[])
{
    int counter = 0;

    int HashIndex = 0;

    MOVIE *NewNode;

    FILE *FH = NULL;

    char *token = NULL;

    char FileLine[100] = {};

    if (argc > 1)
    {
        FH = fopen(argv[1], "r");

        if (FH == NULL)
        {
            perror("Exiting ");

            exit(0);
        }

        while (fgets(FileLine, sizeof(FileLine) - 1, FH))
        {
            token = strtok(FileLine, "|");

            NewNode = malloc(sizeof(MOVIE));

            NewNode->next_ptr = NULL;

            NewNode->title = malloc(strlen(token) * sizeof(char) + 1);

            strcpy(NewNode->title, token);

            token = strtok(NULL, "|");

            NewNode->rating = atof(token);

            token = strtok(NULL, "|");

            NewNode->rating_code = (*token);

            token = strtok(NULL, "|");

            NewNode->release_year = atoi(token);

            AddNode(NewNode, IMDb);

            counter++;
        }
    }
    else
    {
        printf("File must be provided on command line...exiting\n");

        exit(0);
    }

    fclose(FH);

    return counter;
}

int main(int argc, char *argv[])
{
    int counter = 0;

    int MenuChoice = 0;

    MOVIE *IMDb[HASHTABLESIZE] = {};

    enum Menu {SHOWBYLETTER = 1, SHOWBYNAME, COUNT, DISPLAY, ADD, DELETE, EXIT};

    counter = ReadFileIntoHashTable(argc, argv, IMDb);

    do
    {
        printf("\n\nIMDb Menu\n\n"
               "1. Show all Movies in IMDb for a given letter\n"
               "2. Look up Movie by title\n"
               "3. How many Movies are in the IMDb?\n"
               "4. Display the IMDb\n"
               "5. Add a new Movie\n"
               "6. Delete a Movie from the IMDb\n"
               "7. Exit\n\n"
               "Enter menu choice ");

        scanf("%d", &MenuChoice);

        getchar();

        printf("\n\n");

        switch (MenuChoice)
        {
            case SHOWBYLETTER:
                ShowByLetter(IMDb);

                break;

            case SHOWBYNAME:
                ShowByTitle(IMDb);

                break;

            case COUNT:
                printf("Your IMDb contains %d Movies\n", counter);

                break;

            case DISPLAY:
                DisplayHashTable(IMDb);

                break;

            case ADD:
                AddMovie(IMDb);

                counter++;

                break;

            case DELETE:
                if (DeleteNode(IMDb))
                {
                    counter--;
                }

                break;

            case EXIT:
                break;

            default:
                printf("Invalid menu choice\n\n");
        }
    }
    while (MenuChoice != EXIT);

    FreeDynamicMemory(IMDb);

    return 0;
}
