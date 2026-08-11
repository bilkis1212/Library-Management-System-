//1. Header Files

#include <stdio.h>      // Used for printf() and scanf()
#include <string.h>     // Used for strcspn()

//2. Define Constant

#define MAX 100         // Maximum number of books the library can store

//3. Structure to store information about one book
struct Book
{
    int id;             // Book ID
    char title[50];     // Book title
    char author[50];    // Author name
    int shelfNo;        // Shelf number
};

//4. Global array of structures to store all books
struct Book library[MAX];

// Keeps track of how many books are currently stored
int totalBooks = 0;


//5. Function declarations
void addBook();
void displayBooks();
void searchBook();
void deleteBook();
void countBooks();
void searchShelf();


int main()
{
    int choice;

    // do-while loop keeps the menu running until user chooses Exit
    do
    {
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Book\n");
        printf("2. Display All Books\n");
        printf("3. Search Book\n");
        printf("4. Delete Book\n");
        printf("5. Count Total Books\n");
        printf("6. Search by Shelf Number\n");
        printf("7. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        // switch is used to perform the selected operation
        switch(choice)
        {
            case 1:
                addBook();          // Call function to add a book
                break;

            case 2:
                displayBooks();     // Call function to display all books
                break;

            case 3:
                searchBook();       // Call function to search a book by ID
                break;

            case 4:
                deleteBook();      // Call function to delete a book
                break;

            case 5:
                countBooks();      // Call function to count books
                break;

            case 6:
                searchShelf();     // Call function to search books by shelf
                break;

            case 7:
                printf("Thank You!\n");
                break;

            default:
                printf("Invalid Choice!\n");
        }

    } while(choice != 7);   // Continue until choice is 7

    return 0;
}


// Function to add a new book
void addBook()
{
    // Check whether the library is already full
    if(totalBooks >= MAX)
    {
        printf("Library is Full!\n");
        return;
    }

    // Take Book ID from user
    printf("Enter Book ID: ");
    scanf("%d", &library[totalBooks].id);

    // Remove the newline left by scanf()
    getchar();

    // Take book title from user
    printf("Enter Book Title: ");
    fgets(library[totalBooks].title, 50, stdin);

    // Remove newline character from the title
    library[totalBooks].title[
        strcspn(library[totalBooks].title, "\n")
    ] = '\0';


    // Take author name from user
    printf("Enter Author Name: ");
    fgets(library[totalBooks].author, 50, stdin);

    // Remove newline character from author name
    library[totalBooks].author[
        strcspn(library[totalBooks].author, "\n")
    ] = '\0';


    // Take shelf number from user
    printf("Enter Shelf Number: ");
    scanf("%d", &library[totalBooks].shelfNo);

    // Increase total number of books
    totalBooks++;

    printf("Book Added Successfully!\n");
}


// Function to display all books
void displayBooks()
{
    int i;

    // Check if there are no books
    if(totalBooks == 0)
    {
        printf("No Books Available!\n");
        return;
    }

    // Loop through all books
    for(i = 0; i < totalBooks; i++)
    {
        printf("\nBook %d\n", i + 1);

        printf("ID: %d\n", library[i].id);
        printf("Title: %s\n", library[i].title);
        printf("Author: %s\n", library[i].author);
        printf("Shelf: %d\n", library[i].shelfNo);
    }
}


// Function to search a book using Book ID
void searchBook()
{
    int id, i, found = 0;

    // Ask user for the ID to search
    printf("Enter Book ID: ");
    scanf("%d", &id);

    // Search through all books
    for(i = 0; i < totalBooks; i++)
    {
        // Check if current book's ID matches
        if(library[i].id == id)
        {
            printf("\nBook Found!\n");

            printf("ID: %d\n", library[i].id);
            printf("Title: %s\n", library[i].title);
            printf("Author: %s\n", library[i].author);
            printf("Shelf: %d\n", library[i].shelfNo);

            found = 1;  // Book has been found
            break;      // Stop searching
        }
    }

    // If found is still 0, book does not exist
    if(found == 0)
        printf("Book Not Found!\n");
}


// Function to delete a book using Book ID
void deleteBook()
{
    int id, i, j, found = 0;

    // Ask user for the ID of the book to delete
    printf("Enter Book ID to Delete: ");
    scanf("%d", &id);

    // Search for the book
    for(i = 0; i < totalBooks; i++)
    {
        if(library[i].id == id)
        {
            // Move all books after the deleted book
            // one position to the left
            for(j = i; j < totalBooks - 1; j++)
            {
                library[j] = library[j + 1];
            }

            // Decrease total number of books
            totalBooks--;

            found = 1;

            printf("Book Deleted Successfully!\n");

            // Stop searching
            break;
        }
    }

    // If book was not found
    if(found == 0)
        printf("Book Not Found!\n");
}


// Function to count total number of books
void countBooks()
{
    // Print the current value of totalBooks
    printf("Total Books: %d\n", totalBooks);
}


// Function to search books by shelf number
void searchShelf()
{
    int shelf, i, found = 0;

    // Ask user for shelf number
    printf("Enter Shelf Number: ");
    scanf("%d", &shelf);

    // Search through all books
    for(i = 0; i < totalBooks; i++)
    {
        // Check if the shelf number matches
        if(library[i].shelfNo == shelf)
        {
            printf("\nID: %d\n", library[i].id);
            printf("Title: %s\n", library[i].title);
            printf("Author: %s\n", library[i].author);
            printf("Shelf: %d\n", library[i].shelfNo);

            // At least one book was found
            found = 1;
        }
    }

    // If no book was found on that shelf
    if(found == 0)
        printf("No Books Found on This Shelf!\n");
}
