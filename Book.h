#ifndef BOOK_H
#define BOOK_H

#include <iostream>
using namespace std;

class Book {
public:
    int id;
    string title, author;
    bool available;

    Book(int i = 0, string t = "", string a = "")
        : id(i), title(t), author(a), available(true) {}
};

#endif