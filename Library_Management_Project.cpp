#include <iostream>
#include <fstream>
#include <cstring> 
using namespace std;

const int MAX_BOOKS = 100;
const int MAX_LEN = 100;

void addBook(char (*titles)[MAX_LEN], char (*authors)[MAX_LEN], int bookIDs[], bool* available, int* numBooks);
void borrowBook(int* bookIDs, bool* available, int* numBooks);
void returnBook(int* bookIDs, bool* available, int* numBooks);
void searchBook(char (*titles)[MAX_LEN], char (*authors)[MAX_LEN], int bookIDs[], bool* available, int* numBooks);
void displayBooks(char (*titles)[MAX_LEN], char (*authors)[MAX_LEN], int bookIDs[], bool* available, int* numBooks);
void saveData(char (*titles)[MAX_LEN], char (*authors)[MAX_LEN], int bookIDs[], bool* available, int numBooks);
void loadData(char (*titles)[MAX_LEN], char (*authors)[MAX_LEN], int bookIDs[], bool* available, int* numBooks);

int main()
{
    char titles[MAX_BOOKS][MAX_LEN] = {};
    char authors[MAX_BOOKS][MAX_LEN] = {};
    int bookIDs[MAX_BOOKS] = {};
    bool available[MAX_BOOKS] = {};
    int numBooks = 0;

    loadData(titles, authors, bookIDs, available, &numBooks);

    cout << "Welcome to the Library Management System!" << endl;

    char choice;
    do
    {
        cout << "\nMenu:" << endl;
        cout << "1. Add Book" << endl;
        cout << "2. Borrow Book" << endl;
        cout << "3. Return Book" << endl;
        cout << "4. Search Book" << endl;
        cout << "5. Display All Books" << endl;
        cout << "0. Exit" << endl;

        cout << "\nEnter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice)
        {
        case '1':
            addBook(titles, authors, bookIDs, available, &numBooks);
            break;
        case '2':
            borrowBook(bookIDs, available, &numBooks);
            break;
        case '3':
            returnBook(bookIDs, available, &numBooks);
            break;
        case '4':
            searchBook(titles, authors, bookIDs, available, &numBooks);
            break;
        case '5':
            displayBooks(titles, authors, bookIDs, available, &numBooks);
            break;
        case '0':
            saveData(titles, authors, bookIDs, available, numBooks);
            cout << "Exiting..." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != '0');

    return 0;
}
void addBook(char (*titles)[MAX_LEN], char (*authors)[MAX_LEN], int bookIDs[], bool* available, int* numBooks)
{
    if (*numBooks == MAX_BOOKS)
    {
        cout << "Library is full. Cannot add more books." << endl;
        return;
    }

    cout << "Enter the book title: ";
    cin.ignore();
    cin.getline(titles[*numBooks], MAX_LEN);

    cout << "Enter the book author: ";
    cin.getline(authors[*numBooks], MAX_LEN);

    int id;
    bool isDuplicate;
    do {
        isDuplicate = false;
        cout << "Enter the book ID: ";
        while (!(cin >> id))
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a numeric book ID: ";
        }

       
        for (int i = 0; i <= *numBooks; i++)
        {
            if (bookIDs[i] == id)
            {
                cout << "This ID already exists (from file or added book). Please enter a unique ID." << endl;
                isDuplicate = false;
                break;
            }
        }
    } while (isDuplicate);

    bookIDs[*numBooks] = id;
    cin.ignore();

    available[*numBooks] = true;
    (*numBooks)++;

    cout << "Book added successfully!" << endl;
}
}


void borrowBook(int* bookIDs, bool* available, int* numBooks)
{
    if (*numBooks == 0)
    {
        cout << "No books in the library." << endl;
        return;
    }

    int bookID;
    cout << "Enter the book ID to borrow: ";

    while (!(cin >> bookID)) 
    {
        cin.clear(); 
        cin.ignore(1000, '\n'); 
        cout << "Invalid input. Please enter a valid numeric book ID: ";
    }
    cin.ignore();

    bool bookFound = false;
    for (int i = 0; i < *numBooks; i++)
    {
        if (bookIDs[i] == bookID)
        {
            bookFound = true;
            if (available[i])
            {
                available[i] = false;
                cout << "Book borrowed successfully!" << endl;
            }
            else
            {
                cout << "Book is already borrowed." << endl;
            }
            break;
        }
    }

    if (!bookFound)
    {
        cout << "Book not found." << endl;
    }
}


void returnBook(int* bookIDs, bool* available, int* numBooks)
{
    if (*numBooks == 0)
    {
        cout << "No books in the library." << endl;
        return;
    }

    int bookID;
    cout << "Enter the book ID to return: ";

    while (!(cin >> bookID)) 
    {
        cin.clear(); 
        cin.ignore(1000, '\n'); 
        cout << "Invalid input. Please enter a valid numeric book ID: ";
    }
    cin.ignore();

    bool bookFound = false;
    for (int i = 0; i < *numBooks; i++)
    {
        if (bookIDs[i] == bookID)
        {
            bookFound = true;
            if (!available[i])
            {
                available[i] = true;
                cout << "Book returned successfully!" << endl;
            }
            else
            {
                cout << "Book is already available." << endl;
            }
            break;
        }
    }

    if (!bookFound)
    {
        cout << "Book not found." << endl;
    }
}


void searchBook(char (*titles)[MAX_LEN], char (*authors)[MAX_LEN], int bookIDs[], bool* available, int* numBooks)
{
    char searchQuery[MAX_LEN];
    cout << "Enter the book title or author to search: ";
    cin.ignore();
    cin.getline(searchQuery, MAX_LEN);

    bool bookFound = false;
    for (int i = 0; i < *numBooks; i++)
    {
        if (strstr(titles[i], searchQuery) || strstr(authors[i], searchQuery))
        {
            cout << "\nBook Found:" << endl;
            cout << "Title: " << titles[i] << endl;
            cout << "Author: " << authors[i] << endl;
            cout << "ID: " << bookIDs[i] << endl;
            cout << "Status: " << (available[i] ? "Available" : "Borrowed") << endl;
            bookFound = true;
            break;
        }
    }

    if (!bookFound)
    {
        cout << "\nBook not found." << endl;
    }
}

void displayBooks(char (*titles)[MAX_LEN], char (*authors)[MAX_LEN], int bookIDs[], bool* available, int* numBooks)
{
    if (*numBooks == 0)
    {
        cout << "No books in the library." << endl;
        return;
    }

    cout << "\nLibrary Books:" << endl;
    for (int i = 0; i < *numBooks; i++)
    {
        cout << "------------------" << endl;
        cout << "Title: " << titles[i] << endl;
        cout << "Author: " << authors[i] << endl;
        cout << "ID: " << bookIDs[i] << endl;
        cout << "Status: " << (available[i] ? "Available" : "Borrowed") << endl;
    }
    cout << "------------------" << endl;
}

void saveData(char (*titles)[MAX_LEN], char (*authors)[MAX_LEN], int bookIDs[], bool* available, int numBooks)
{
    ofstream outFile("library_data.txt");
    for (int i = 0; i < numBooks; i++)
    {
        outFile << titles[i] << endl;
        outFile << authors[i] << endl;
        outFile << bookIDs[i] << endl;
        outFile << (available[i] ? 1 : 0) << endl;
    }
    outFile.close();
}

void loadData(char (*titles)[MAX_LEN], char (*authors)[MAX_LEN], int bookIDs[], bool* available, int* numBooks)
{
    ifstream inFile("library_data.txt");
    if (!inFile)
    {
        cout << "No previous data found." << endl;
        return;
    }

    char temp[MAX_LEN];

    while (*numBooks < MAX_BOOKS && inFile.getline(temp, MAX_LEN))
    {
        for (int i = 0; i < MAX_LEN; ++i)
            titles[*numBooks][i] = temp[i];

        inFile.getline(temp, MAX_LEN);
        for (int i = 0; i < MAX_LEN; ++i)
            authors[*numBooks][i] = temp[i];

        inFile.getline(temp, MAX_LEN);
        bookIDs[*numBooks] = atoi(temp);

        inFile.getline(temp, MAX_LEN);
        available[*numBooks] = (temp[0] == '1');

        (*numBooks)++;
    }

    inFile.close();
}