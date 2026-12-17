#ifndef LIBRARY_H
#define LIBRARY_H

#include "Book.h"
#include "Member.h"
#include "Loan.h"
#include <vector>
using namespace std;

class Library {
private:
    vector<Book> books;
    vector<Member> members;
    vector<Loan> loans;

public:
    Library();

    void addBook();
    void addMember();
    void searchBook();
    void showBooks();
    void issueBook();
    void returnBook();
    void save();
    void load();
};

#endif