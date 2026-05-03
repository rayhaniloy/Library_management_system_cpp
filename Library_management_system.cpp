#include <bits/stdc++.h>
using namespace std;
class Student
{
public:
    string name, id;
    Student(string n = "", string i = "")
    {
        name = n;
        id = i;
    }
};
class Book
{
private:
    string book_id, title, author;
    bool available;
    string borrower_id;

public:
    Book(string id = "", string t = "", string a = "")
    {
        book_id = id;
        title = t;
        author = a;
        available = true;
        borrower_id = "";
    }

    string getId() { return book_id; }
    string getTitle() { return title; }

    void display()
    {
        cout << "ID: " << book_id << endl;
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;
        cout << "Status: " << (available ? "Available" : "Borrowed") << endl;

        if (!available)
        {
            cout << "Borrower ID: " << borrower_id << endl;
        }

        cout << "----------------------\n";
    }

    void borrow(Student s)
    {
        if (available)
        {
            available = false;
            borrower_id = s.id;
            cout << "Book borrowed successfully!\n";
        }
        else
        {
            cout << "Already borrowed!\n";
        }
    }

    void returnBook(int late)
    {
        if (!available)
        {
            available = true;
            int fine = late * 5;
            borrower_id = "";

            cout << "Returned successfully!\n";
            cout << "Fine: " << fine << " taka\n";
        }
        else
        {
            cout << "Not borrowed.\n";
        }
    }
};
class Library
{
private:
    vector<Book> books;

public:
    Library()
    {
        books.push_back(Book("B001", "C++ Basics", "Bjarne"));
        books.push_back(Book("B002", "Data Structures", "Mark"));
        books.push_back(Book("B003", "Algorithms", "CLRS"));
        books.push_back(Book("B004", "OOP Concept", "Stroustrup"));
        books.push_back(Book("B005", "Discrete Math", "Rosen"));
    }

    void showBooks()
    {
        for (auto &b : books)
            b.display();
    }

    bool findBook(string id, Book *&result)
    {
        for (auto &b : books)
        {
            if (b.getId() == id)
            {
                result = &b;
                return true;
            }
        }
        return false;
    }

    string toLower(string s)
    {
        for (char &c : s)
        {
            c = tolower(c);
        }
        return s;
    }

    void searchByTitle(string key)
    {
        bool found = false;

        string lowerKey = toLower(key);
        for (auto &b : books)
        {
            string title = toLower(b.getTitle());
            if (title.find(lowerKey) != string::npos)
            {
                b.display();
                found = true;
            }
        }
        if (!found)
            cout << "No matching book found.\n";
    }

    void addBook()
    {
        string id, title, author;
        cout << "ID: ";
        cin >> id;
        cin.ignore();
        cout << "Title: ";
        getline(cin, title);
        cout << "Author: ";
        getline(cin, author);

        books.push_back(Book(id, title, author));
        cout << "Book added!\n";
    }

    void deleteBook(string id)
    {
        for (int i = 0; i < books.size(); i++)
        {
            if (books[i].getId() == id)
            {
                books.erase(books.begin() + i);
                cout << "Book deleted!\n";
                return;
            }
        }
        cout << "Book not found.\n";
    }
};
int login()
{
    string user, pass;
    cout << "Username: (Type 'user' if you are a user) ";
    cin >> user;
    cout << "Password: (Password 1111 for user) ";
    cin >> pass;

    if (user == "admin" && pass == "1234")
    {
        cout << "Admin Login\n";
        return 1;
    }
    else if (user == "user" && pass == "1111")
    {
        cout << "User Login\n";
        return 2;
    }
    else
    {
        cout << "Invalid login\n";
        return 0;
    }
}
int main()
{
    Library lib;
    int role = login();
    if (role == 0)
        return 0;

    int choice;

    while (true)
    {
        cout << "\n===== MENU =====\n";
        cout << "1. View Books\n";
        cout << "2. Search by Title\n";
        cout << "3. Borrow Book\n";
        cout << "4. Return Book\n";

        if (role == 1)
        {
            cout << "5. Add Book (Admin)\n";
            cout << "6. Delete Book (Admin)\n";
        }

        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1)
            lib.showBooks();

        else if (choice == 2)
        {
            string key;
            cin.ignore();
            cout << "Enter title keyword: ";
            getline(cin, key);
            lib.searchByTitle(key);
        }
        else if (choice == 3)
        {
            string id, name, sid;
            cout << "Book ID: ";
            cin >> id;

            Book *b;
            if (lib.findBook(id, b))
            {
                cout << "Student Name: ";
                cin >> name;
                cout << "Student ID: ";
                cin >> sid;
                b->borrow(Student(name, sid));
            }
            else
            {
                cout << "Not found\n";
            }
        }
        else if (choice == 4)
        {
            string id;
            int late;
            cout << "Book ID: ";
            cin >> id;

            Book *b;
            if (lib.findBook(id, b))
            {
                cout << "Days Late: ";
                cin >> late;
                b->returnBook(late);
            }
            else
            {
                cout << "Not found\n";
            }
        }
        else if (role == 1 && choice == 5)
            lib.addBook();

        else if (role == 1 && choice == 6)
        {
            string id;
            cout << "Enter ID to delete: ";
            cin >> id;
            lib.deleteBook(id);
        }
        else if (choice == 0)
        {
            cout << "Exit...\n";
            break;
        }
        else
            cout << "Invalid choice\n";
    }
    return 0;
}