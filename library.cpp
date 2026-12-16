#include <iostream>
using namespace std;

// Base Class
class Student
{
protected:
    int id;
    string name;
    string address;

public:

    void setStudent(int id, string name, string address)
    {
        this->id = id;
        this->name = name;
        this->address = address;
    }

    void displayStudent()
    {
        cout << "\nStudent ID: " << id;
        cout << "\nStudent Name: " << name;
        cout << "\nAddress: " << address;
    }
};


// Book Class
class Book
{
public:
    int bookId;
    string bookName;
    bool available;

    void addBook(int id, string name)
    {
        this->bookId = id;
        this->bookName = name;
        this->available = true;
    }

    void displayBook()
    {
        cout << "\nBook ID: " << bookId;
        cout << "\nBook Name: " << bookName;

        if(available)
            cout << "\nStatus: Available";
        else
            cout << "\nStatus: Issued";
    }
};


// Derived Class
class Library : public Student
{
private:

    Book books[10];
    int totalBooks;

public:

    // Constructor
    Library()
    {
        totalBooks = 0;
    }

    // Add Book
    void addNewBook(int id, string name)
    {
        if(totalBooks < 10)
        {
            books[totalBooks].addBook(id, name);
            totalBooks++;

            cout << "\nBook added successfully!";
        }
        else
        {
            cout << "\nLibrary storage is full!";
        }
    }

    // Friend Function
    friend void showBook(Library &obj);

    // Display All Books
    void displayBooks()
    {
        if(totalBooks == 0)
        {
            cout << "\nNo books available!";
            return;
        }

        for(int i = 0; i < totalBooks; i++)
        {
            cout << "\n-------------------";
            books[i].displayBook();
        }
    }

    // Issue Book
    void issueBook()
    {
        int searchId;
        bool found = false;

        cout << "\nEnter Book ID to issue: ";
        cin >> searchId;

        for(int i = 0; i < totalBooks; i++)
        {
            if(books[i].bookId == searchId)
            {
                found = true;

                if(books[i].available)
                {
                    books[i].available = false;

                    cout << "\nBook issued successfully!";
                    cout << "\nIssued to: " << name;
                }
                else
                {
                    cout << "\nBook is already issued!";
                }

                break;
            }
        }

        if(!found)
            cout << "\nBook not found!";
    }

    // Return Book
    void returnBook()
    {
        int searchId;
        bool found = false;

        cout << "\nEnter Book ID to return: ";
        cin >> searchId;

        for(int i = 0; i < totalBooks; i++)
        {
            if(books[i].bookId == searchId)
            {
                found = true;

                if(!books[i].available)
                {
                    books[i].available = true;
                    cout << "\nBook returned successfully!";
                }
                else
                {
                    cout << "\nThis book was not issued!";
                }

                break;
            }
        }

        if(!found)
            cout << "\nBook not found!";
    }

    // Search Book
    void searchBook()
    {
        int searchId;
        bool found = false;

        cout << "\nEnter Book ID: ";
        cin >> searchId;

        for(int i = 0; i < totalBooks; i++)
        {
            if(books[i].bookId == searchId)
            {
                found = true;
                books[i].displayBook();
                break;
            }
        }

        if(!found)
            cout << "\nBook not found!";
    }
};


// Friend Function Definition
void showBook(Library &obj)
{
    cout << "\nTotal Books: " << obj.totalBooks;

    for(int i = 0; i < obj.totalBooks; i++)
    {
        cout << "\nBook ID: " << obj.books[i].bookId;
        cout << "\nBook Name: " << obj.books[i].bookName;
    }
}


// Main Function
int main()
{
    Library lib;

    int choice;
    int studentId;
    string studentName, address;
    int bookId;
    string bookName;

    cout << "===== LIBRARY MANAGEMENT SYSTEM =====";

    // Student Details
    cout << "\n\nEnter Student ID: ";
    cin >> studentId;

    cin.ignore();

    cout << "Enter Student Name: ";
    getline(cin, studentName);

    cout << "Enter Student Address: ";
    getline(cin, address);

    lib.setStudent(studentId, studentName, address);


    // Main Menu
    do
    {
        cout << "\n\n===== MAIN MENU =====";
        cout << "\n1. Display Student Details";
        cout << "\n2. Add New Book";
        cout << "\n3. Display All Books";
        cout << "\n4. Search Book";
        cout << "\n5. Issue Book";
        cout << "\n6. Return Book";
        cout << "\n7. Display All Book Information (Friend Function)";
        cout << "\n8. Exit";

        cout << "\n\nEnter your choice: ";
        cin >> choice;

        switch(choice)
        {
            case 1:
                lib.displayStudent();
                break;

            case 2:
                cout << "\nEnter Book ID: ";
                cin >> bookId;

                cin.ignore();

                cout << "Enter Book Name: ";
                getline(cin, bookName);

                lib.addNewBook(bookId, bookName);
                break;

            case 3:
                lib.displayBooks();
                break;

            case 4:
                lib.searchBook();
                break;

            case 5:
                lib.issueBook();
                break;

            case 6:
                lib.returnBook();
                break;

            case 7:
                showBook(lib);
                break;

            case 8:
                cout << "\nThank you for using Library System!";
                break;

            default:
                cout << "\nInvalid Choice!";
        }

    } while(choice != 8);

    return 0;
}