#include <stdio.h>
#include <string.h>

#define HASHTABLESIZE 10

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

int main()
{
    char HashValue[20];

    printf("Enter value ");

    fgets(HashValue, sizeof(HashValue), stdin);

    if (HashValue[strlen(HashValue) - 1] == '\n')
    {
        HashValue[strlen(HashValue) - 1] = '\0';
    }

    printf("The hash value for %s is %d\n", HashValue, MyHashFunction(HashValue));

    return 0;
}
