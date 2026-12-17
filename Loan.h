#ifndef LOAN_H
#define LOAN_H

class Loan {
public:
    int id, bookId, memberId;
    bool returned;

    Loan(int i = 0, int b = 0, int m = 0)
        : id(i), bookId(b), memberId(m), returned(false) {}
};

#endif