#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Book {
public:
    int bookId;
    string title;
    string author;
    bool issued;

    void addBook() {
        cout << "\nEnter Book ID: ";
        cin >> bookId;
        cin.ignore();

        cout << "Enter Book Title: ";
        getline(cin, title);

        cout << "Enter Author Name: ";
        getline(cin, author);

        issued = false;
    }

    void displayBook() {
        cout << "\nBook ID     : " << bookId;
        cout << "\nTitle       : " << title;
        cout << "\nAuthor      : " << author;
        cout << "\nStatus      : "
             << (issued ? "Issued" : "Available") << endl;
    }
};

class Member {
public:
    int memberId;
    string name;

    void addMember() {
        cout << "\nEnter Member ID: ";
        cin >> memberId;
        cin.ignore();

        cout << "Enter Member Name: ";
        getline(cin, name);
    }

    void displayMember() {
        cout << "\nMember ID   : " << memberId;
        cout << "\nMember Name : " << name << endl;
    }
};

// Add Book
void addBook() {
    Book b;
    b.addBook();

    ofstream file("books.txt", ios::app);

    file << b.bookId << endl;
    file << b.title << endl;
    file << b.author << endl;
    file << b.issued << endl;

    file.close();

    cout << "\nBook added successfully!\n";
}

// Display Books
void displayBooks() {
    ifstream file("books.txt");

    if (!file) {
        cout << "\nNo books found!\n";
        return;
    }

    Book b;

    cout << "\n========== ALL BOOKS ==========\n";

    while (file >> b.bookId) {
        file.ignore();
        getline(file, b.title);
        getline(file, b.author);
        file >> b.issued;

        b.displayBook();
        cout << "------------------------------\n";
    }

    file.close();
}

// Add Member
void addMember() {
    Member m;
    m.addMember();

    ofstream file("members.txt", ios::app);

    file << m.memberId << endl;
    file << m.name << endl;

    file.close();

    cout << "\nMember added successfully!\n";
}

// Display Members
void displayMembers() {
    ifstream file("members.txt");

    if (!file) {
        cout << "\nNo members found!\n";
        return;
    }

    Member m;

    cout << "\n========== ALL MEMBERS ==========\n";

    while (file >> m.memberId) {
        file.ignore();
        getline(file, m.name);

        m.displayMember();
        cout << "-------------------------------\n";
    }

    file.close();
}

// Search Book
void searchBook() {
    ifstream file("books.txt");

    if (!file) {
        cout << "\nNo books found!\n";
        return;
    }

    string search;
    Book b;
    bool found = false;

    cin.ignore();
    cout << "\nEnter title or author to search: ";
    getline(cin, search);

    while (file >> b.bookId) {
        file.ignore();
        getline(file, b.title);
        getline(file, b.author);
        file >> b.issued;

        if (b.title.find(search) != string::npos ||
            b.author.find(search) != string::npos) {

            b.displayBook();
            cout << "------------------------------\n";
            found = true;
        }
    }

    file.close();

    if (!found) {
        cout << "\nBook not found!\n";
    }
}

// Issue Book
void issueBook() {
    int id;
    cout << "\nEnter Book ID to issue: ";
    cin >> id;

    ifstream file("books.txt");
    ofstream temp("temp.txt");

    Book b;
    bool found = false;

    while (file >> b.bookId) {
        file.ignore();
        getline(file, b.title);
        getline(file, b.author);
        file >> b.issued;

        if (b.bookId == id) {
            found = true;

            if (b.issued) {
                cout << "\nBook is already issued!\n";
            } else {
                b.issued = true;
                cout << "\nBook issued successfully!\n";
            }
        }

        temp << b.bookId << endl;
        temp << b.title << endl;
        temp << b.author << endl;
        temp << b.issued << endl;
    }

    file.close();
    temp.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if (!found)
        cout << "\nBook ID not found!\n";
}

// Return Book
void returnBook() {
    int id;
    cout << "\nEnter Book ID to return: ";
    cin >> id;

    ifstream file("books.txt");
    ofstream temp("temp.txt");

    Book b;
    bool found = false;

    while (file >> b.bookId) {
        file.ignore();
        getline(file, b.title);
        getline(file, b.author);
        file >> b.issued;

        if (b.bookId == id) {
            found = true;

            if (!b.issued) {
                cout << "\nBook is already available!\n";
            } else {
                b.issued = false;
                cout << "\nBook returned successfully!\n";
            }
        }

        temp << b.bookId << endl;
        temp << b.title << endl;
        temp << b.author << endl;
        temp << b.issued << endl;
    }

    file.close();
    temp.close();

    remove("books.txt");
    rename("temp.txt", "books.txt");

    if (!found)
        cout << "\nBook ID not found!\n";
}

int main() {
    int choice;

    do {
        cout << "\n\n====================================";
        cout << "\n       LIBRARY MANAGEMENT SYSTEM";
        cout << "\n====================================";
        cout << "\n1. Add Book";
        cout << "\n2. Display Books";
        cout << "\n3. Add Member";
        cout << "\n4. Display Members";
        cout << "\n5. Search Book";
        cout << "\n6. Issue Book";
        cout << "\n7. Return Book";
        cout << "\n8. Exit";
        cout << "\n====================================";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            addBook();
            break;

        case 2:
            displayBooks();
            break;

        case 3:
            addMember();
            break;

        case 4:
            displayMembers();
            break;

        case 5:
            searchBook();
            break;

        case 6:
            issueBook();
            break;

        case 7:
            returnBook();
            break;

        case 8:
            cout << "\nThank you!\n";
            break;

        default:
            cout << "\nInvalid choice! Try again.\n";
        }

    } while (choice != 8);

    return 0;
}