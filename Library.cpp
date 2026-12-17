#include "Library.h"
#include <fstream>
#include <sstream>
#include <iostream>
using namespace std;

Library::Library() {
    load();
}

void Library::addBook() {
    int id;
    string title, author;

    cout << "Enter Book ID: ";
    cin >> id;

    for (auto b : books) {
        if (b.id == id) {
            cout << "Book ID already exists!\n";
            return;
        }
    }

    cin.ignore();
    cout << "Enter Book Title: ";
    getline(cin, title);

    cout << "Enter Author: ";
    getline(cin, author);

    books.push_back(Book(id, title, author));
    save();

    cout << "Book added successfully!\n";
}

void Library::addMember() {
    int id;
    string name;

    cout << "Enter Member ID: ";
    cin >> id;

    for (auto m : members) {
        if (m.id == id) {
            cout << "Member ID already exists!\n";
            return;
        }
    }

    cin.ignore();
    cout << "Enter Member Name: ";
    getline(cin, name);

    members.push_back(Member(id, name));
    save();

    cout << "Member added successfully!\n";
}

void Library::showBooks() {
    for (auto b : books) {
        cout << "\nID: " << b.id
             << "\nTitle: " << b.title
             << "\nAuthor: " << b.author
             << "\nAvailability: "
             << (b.available ? "Available" : "Issued")
             << "\n";
    }
}

void Library::searchBook() {
    string name;
    cin.ignore();

    cout << "Enter book title: ";
    getline(cin, name);

    bool found = false;

    for (auto b : books) {
        if (b.title.find(name) != string::npos) {
            cout << "\nID: " << b.id
                 << "\nTitle: " << b.title
                 << "\nAuthor: " << b.author
                 << "\nAvailability: "
                 << (b.available ? "Available" : "Issued")
                 << "\n";
            found = true;
        }
    }

    if (!found)
        cout << "Book not found!\n";
}

void Library::issueBook() {
    int bid, mid;

    cout << "Enter Book ID: ";
    cin >> bid;

    cout << "Enter Member ID: ";
    cin >> mid;

    for (auto &b : books) {
        if (b.id == bid && b.available) {
            for (auto m : members) {
                if (m.id == mid) {
                    int lid = loans.empty() ? 1 : loans.back().id + 1;

                    b.available = false;
                    loans.push_back(Loan(lid, bid, mid));
                    save();

                    cout << "Book issued successfully!\n";
                    return;
                }
            }
            cout << "Member not found!\n";
            return;
        }
    }

    cout << "Book unavailable or not found!\n";
}

void Library::returnBook() {
    int id;

    cout << "Enter Loan ID: ";
    cin >> id;

    for (auto &l : loans) {
        if (l.id == id && !l.returned) {
            for (auto &b : books) {
                if (b.id == l.bookId) {
                    b.available = true;
                    break;
                }
            }

            l.returned = true;
            save();

            cout << "Book returned successfully!\n";
            return;
        }
    }

    cout << "Active loan not found!\n";
}

void Library::save() {
    ofstream bfile("books.txt");
    for (auto b : books)
        bfile << b.id << "|" << b.title << "|"
              << b.author << "|" << b.available << "\n";
    bfile.close();

    ofstream mfile("members.txt");
    for (auto m : members)
        mfile << m.id << "|" << m.name << "\n";
    mfile.close();

    ofstream lfile("loans.txt");
    for (auto l : loans)
        lfile << l.id << "|" << l.bookId << "|"
              << l.memberId << "|" << l.returned << "\n";
    lfile.close();
}

void Library::load() {
    string line, title, author, name;
    int id, bid, mid, available, returned;

    ifstream bfile("books.txt");
    while (getline(bfile, line)) {
        stringstream ss(line);
        string x, y, z, w;

        if (getline(ss, x, '|') &&
            getline(ss, y, '|') &&
            getline(ss, z, '|') &&
            getline(ss, w, '|')) {
            books.push_back(Book(stoi(x), y, z));
            books.back().available = (stoi(w) != 0);
        }
    }
    bfile.close();

    ifstream mfile("members.txt");
    while (getline(mfile, line)) {
        stringstream ss(line);
        string x, y;

        if (getline(ss, x, '|') && getline(ss, y, '|'))
            members.push_back(Member(stoi(x), y));
    }
    mfile.close();

    ifstream lfile("loans.txt");
    while (getline(lfile, line)) {
        stringstream ss(line);
        string x, y, z, w;

        if (getline(ss, x, '|') &&
            getline(ss, y, '|') &&
            getline(ss, z, '|') &&
            getline(ss, w, '|')) {
            loans.push_back(Loan(stoi(x), stoi(y), stoi(z)));
            loans.back().returned = (stoi(w) != 0);
        }
    }
    lfile.close();
}