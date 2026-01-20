#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
using namespace std;

class Book {
public:
    int bookID;
    char title[50];
    char author[50];
    int quantity;

    void input() {
        cout << "Enter Book ID: ";
        cin >> bookID;
        cin.ignore();

        cout << "Enter Book Title: ";
        cin.getline(title, 50);

        cout << "Enter Author Name: ";
        cin.getline(author, 50);

        cout << "Enter Quantity: ";
        cin >> quantity;
    }

    void display() {
        cout << left << setw(10) << bookID
             << setw(25) << title
             << setw(20) << author
             << setw(10) << quantity << endl;
    }
};

void addBook() {
    Book b;
    ofstream fout("library.dat", ios::binary | ios::app);
    b.input();
    fout.write((char*)&b, sizeof(b));
    fout.close();
    cout << "Book added successfully.\n";
}

void displayBooks() {
    Book b;
    ifstream fin("library.dat", ios::binary);

    cout << left << setw(10) << "ID"
         << setw(25) << "Title"
         << setw(20) << "Author"
         << setw(10) << "Qty" << endl;

    cout << "-----------------------------------------------------------\n";

    while (fin.read((char*)&b, sizeof(b))) {
        b.display();
    }
    fin.close();
}

void searchBook() {
    int id, found = 0;
    Book b;
    ifstream fin("library.dat", ios::binary);

    cout << "Enter Book ID to search: ";
    cin >> id;

    while (fin.read((char*)&b, sizeof(b))) {
        if (b.bookID == id) {
            b.display();
            found = 1;
            break;
        }
    }

    if (!found)
        cout << "Book not found.\n";

    fin.close();
}

void issueBook() {
    int id, found = 0;
    Book b;
    fstream file("library.dat", ios::binary | ios::in | ios::out);

    cout << "Enter Book ID to issue: ";
    cin >> id;

    while (file.read((char*)&b, sizeof(b))) {
        if (b.bookID == id && b.quantity > 0) {
            b.quantity--;
            file.seekp(-sizeof(b), ios::cur);
            file.write((char*)&b, sizeof(b));
            cout << "Book issued successfully.\n";
            found = 1;
            break;
        }
    }

    if (!found)
        cout << "Book unavailable or not found.\n";

    file.close();
}

void returnBook() {
    int id, days;
    const int finePerDay = 5;
    Book b;
    fstream file("library.dat", ios::binary | ios::in | ios::out);

    cout << "Enter Book ID to return: ";
    cin >> id;

    cout << "Enter number of late days: ";
    cin >> days;

    while (file.read((char*)&b, sizeof(b))) {
        if (b.bookID == id) {
            b.quantity++;
            file.seekp(-sizeof(b), ios::cur);
            file.write((char*)&b, sizeof(b));

            if (days > 0)
                cout << "Fine Amount: Rs " << days * finePerDay << endl;
            else
                cout << "No fine.\n";

            cout << "Book returned successfully.\n";
            break;
        }
    }

    file.close();
}

int main() {
    int choice;

    do {
        cout << "\n===== Library Management System =====\n";
        cout << "1. Add New Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book\n";
        cout << "4. Issue Book\n";
        cout << "5. Return Book\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1: addBook(); break;
        case 2: displayBooks(); break;
        case 3: searchBook(); break;
        case 4: issueBook(); break;
        case 5: returnBook(); break;
        case 6: cout << "Exiting...\n"; break;
        default: cout << "Invalid choice.\n";
        }
    } while (choice != 6);

    return 0;
}
