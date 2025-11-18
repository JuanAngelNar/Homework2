// Library.h
#ifndef LIBRARY_H
#define LIBRARY_H

#include <vector>
#include "Book.h"
#include "Member.h"
#include "Loan.h"
#include "CD.h" // Agrgue la inclusión de CD.h

using namespace std;

class Library {
private:
    vector<Book> books;
    vector<Member> members;
    vector<Loan> loans;
    vector<CD> cds; // Lista de CDs

    Book* findBook(const string& isbn);
    Member* findMember(const string& memberId);
    // Helper para encontrar CD igual que book
    CD* findCD(const string& id); 

    int countActiveLoansForMember(const string& memberId) const;
    bool isBookAvailable(const string& isbn) const;
    Loan* findActiveLoan(const string& memberId, const string& isbn);

public:
    void addBook(const Book& book);
    void addMember(const Member& member);
    
    // Lo nuevo para CDs
    void addCD(const CD& cd);
    void listCDs() const;

    // Lo nuevo de borrar y buscar
    void removeBook(string isbn);
    void removeMember(string id);
    void searchBook(string dato);

    void listBooks() const;
    void listMembers() const;
    void listLoans(bool onlyActive = false) const;
    
    bool borrowBook(const string& memberId, const string& isbn, const string& borrowDate);
    bool returnBook(const string& memberId, const string& isbn, const string& returnDate);

    // Rentar CD usando la misma lógica que rentar libro
    bool borrowCD(string memberId, string cdId, string date);
};

#endif