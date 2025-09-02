//Kinda Dwikat/1243263/lecture section(5)/lab section(9)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXSIZE 100
#define NAMESIZE 50

void addBook(char names[][NAMESIZE], int bins[], double prices[], int *size);
void removeBook(char names[][NAMESIZE], int bins[], double prices[], int *size);
void searchForBook(char names[][NAMESIZE], int bins[], double prices[], int size);
void uploadDataFile(char names[][NAMESIZE], int bins[], double prices[], int *size);
void updateDataFile(char names[][NAMESIZE], int bins[], double prices[], int size);
void printBooks(char names[][NAMESIZE], int bins[], double prices[], int size);

void displayMainMenu()
{
    int bins[MAXSIZE], size = 0, choice;
    double prices[MAXSIZE];
    char names[MAXSIZE][NAMESIZE];

    uploadDataFile(names, bins, prices, &size);

    do
    {
        printf("\nPlease select an operation (1-5):\n");
        printf("1) Add a Book\n");
        printf("2) Remove a Book\n");
        printf("3) Search for a Book\n");
        printf("4) Print Book List\n");
        printf("5) Exit System\n");
        printf("Choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            addBook(names, bins, prices, &size);
            break;
        case 2:
            removeBook(names, bins, prices, &size);
            break;
        case 3:
            searchForBook(names, bins, prices, size);
            break;
        case 4:
            printBooks(names, bins, prices, size);
            break;
        case 5:
            updateDataFile(names, bins, prices, size);
            printf("Data saved. Exiting system.\n");
            break;
        default:
            printf("Error: Please select a number between 1 and 5.\n");
        }
    } while (choice != 5);
}

int main()
{
    displayMainMenu();
    return 0;
}

void uploadDataFile(char names[][NAMESIZE], int bins[], double prices[], int *size)
{
    FILE *fin;
    int result;
    *size = 0;

    fin = fopen("books.txt", "r");
    if (fin != NULL)
    {
        result = fscanf(fin, "%s %d %lf", names[*size], &bins[*size], &prices[*size]);
        while (result == 3)
        {
            (*size)++;
            result = fscanf(fin, "%s %d %lf", names[*size], &bins[*size], &prices[*size]);
        }
        fclose(fin);
    }
}

void addBook(char names[][NAMESIZE], int bins[], double prices[], int *size)
{
    if (*size >= MAXSIZE)
    {
        printf("Oops, the list is full. Cannot add more books.\n");
        return;
    }

    int newbin, pos = 0;
    double newprice;
    char newname[NAMESIZE];

    printf("Please enter bin of the new book: ");
    scanf("%d", &newbin);

    for (int i = 0; i < *size; i++)
    {
        if (newbin == bins[i])
        {
            printf("Error: A book with bin number %d already exists.\n", newbin);
            return;
        }
        if (bins[i] < newbin)
        {
            pos++;
        }
    }

    printf("Enter the name of the new book: ");
    scanf("%s", newname);

    printf("Enter the price of the new book: ");
    scanf("%lf", &newprice);

    for (int i = *size; i > pos; i--)
    {
        bins[i] = bins[i - 1];
        prices[i] = prices[i - 1];
        strcpy(names[i], names[i - 1]);
    }

    bins[pos] = newbin;
    prices[pos] = newprice;
    strcpy(names[pos], newname);
    (*size)++;

    printf("Book added successfully!\n");
}

void removeBook(char names[][NAMESIZE], int bins[], double prices[], int *size)
{
    int binToRemove, index = -1;

    if (*size == 0)
    {
        printf("Oops, book list is empty. Nothing to remove.\n");
        return;
    }

    printf("Enter bin number to remove: ");
    scanf("%d", &binToRemove);

    for (int i = 0; i < *size; i++)
    {
        if (bins[i] == binToRemove)
        {
            index = i;
            break;
        }
    }

    if (index == -1)
    {
        printf("Error: Book not found.\n");
        return;
    }

    for (int i = index; i < *size - 1; i++)
    {
        bins[i] = bins[i + 1];
        prices[i] = prices[i + 1];
        strcpy(names[i], names[i + 1]);
    }

    (*size)--;
    printf("Book removed successfully!\n");
}

void searchForBook(char names[][NAMESIZE], int bins[], double prices[], int size)
{
    int binToFind, found = 0;

    if (size == 0)
    {
        printf("Book list is empty.\n");
        return;
    }

    printf("Enter bin number to search: ");
    scanf("%d", &binToFind);

    for (int i = 0; i < size; i++)
    {
        if (bins[i] == binToFind)
        {
            printf("Book found!\n");
            printf("Name: %s, Bin: %d, Price: %.2lf\n", names[i], bins[i], prices[i]);
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("Book not found.\n");
    }
}

void printBooks(char names[][NAMESIZE], int bins[], double prices[], int size)
{
    if (size == 0)
    {
        printf("Error: There are no books in the system.\n");
        return;
    }

    printf("Our book list:\n");
    for (int i = 0; i < size; i++)
    {
        printf("Name: %s   Bin: %d   Price: %.2lf\n", names[i], bins[i], prices[i]);
    }
}

void updateDataFile(char names[][NAMESIZE], int bins[], double prices[], int size)
{
    FILE *fout;
    fout = fopen("books.txt", "w");
    for (int i = 0; i < size; i++)
    {
        fprintf(fout, "%s %d %.2lf\n", names[i], bins[i], prices[i]);
    }
    fclose(fout);
}
