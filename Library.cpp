#include "Library.h"
#include <iostream>


Book* Library::findBook(const string& isbn) {
    for (auto& book : books) {
        if (book.getIsbn() == isbn) return &book;
    }
    return nullptr;
}

Member* Library::findMember(const string& memberId) {
    for (auto& member : members) {
        if (member.getId() == memberId) return &member;
    }
    return nullptr;
}


CD* Library::findCD(const string& id) {
    for (auto& cd : cds) {
        if (cd.getId() == id) return &cd;
    }
    return nullptr;
}

int Library::countActiveLoansForMember(const string& memberId) const {
    int count = 0;
    for (const auto& loan : loans) {
        if (loan.getMemberId() == memberId && loan.isActive()) count++;
    }
    return count;
}

bool Library::isBookAvailable(const string& isbn) const {
    for (const auto& loan : loans) {
        if (loan.getIsbn() == isbn && loan.isActive()) return false;
    }
    return true;
}

Loan* Library::findActiveLoan(const string& memberId, const string& isbn) {
    for (auto& loan : loans) {
        if (loan.getMemberId() == memberId && loan.getIsbn() == isbn && loan.isActive()) {
            return &loan;
        }
    }
    return nullptr;
}

// Añadir cosas libro, miembro o CD
void Library::addBook(const Book& book) {
    books.push_back(book);
}

void Library::addMember(const Member& member) {
    members.push_back(member);
}

void Library::addCD(const CD& cd) {
    cds.push_back(cd);
}

// Borrar libro
void Library::removeBook(string isbn) {
    int indice = -1;
    for(int i = 0; i < books.size(); i++) {
        if(books[i].getIsbn() == isbn) {
            indice = i;
            break; 
        }
    }

    if(indice != -1) {
        books.erase(books.begin() + indice);
        cout << "Libro borrado." << endl;
    } else {
        cout << "No encontre ese libro para borrar." << endl;
    }
}

// Borrar miembro igual que libro
void Library::removeMember(string id) {
    int indice = -1;
    for(int i = 0; i < members.size(); i++) {
        if(members[i].getId() == id) {
            indice = i;
            break;
        }
    }

    if(indice != -1) {
        members.erase(members.begin() + indice);
        cout << "Miembro borrado." << endl;
    } else {
        cout << "No encontre al miembro." << endl;
    }
}

// --- NUEVO: BUSCAR ---
void Library::searchBook(string dato) {
    bool encontre = false;
    cout << "--- Resultados de busqueda ---" << endl;
    for(int i = 0; i < books.size(); i++) {
        // Checamos si es el nombre O si es el isbn
        if(books[i].getTitle() == dato) {
            books[i].printInfo();
            encontre = true;
        }
        else if(books[i].getIsbn() == dato) {
            books[i].printInfo();
            encontre = true;
        }
    }
    if(encontre == false) {
        cout << "No encontre nada con ese dato." << endl;
    }
    cout << "------------------------------" << endl;
}


void Library::listBooks() const {
    cout << "=== Books ===" << endl;
    for (const auto& book : books) book.printInfo();
    cout << endl;
}

void Library::listMembers() const {
    cout << "=== Members ===" << endl;
    for (const auto& member : members) member.printInfo();
    cout << endl;
}

void Library::listCDs() const {
    cout << "=== CDs ===" << endl;
    for (const auto& cd : cds) cd.printInfo();
    cout << endl;
}

void Library::listLoans(bool onlyActive) const {
    cout << "=== Loans ===" << endl;
    for (const auto& loan : loans) {
        if (onlyActive && !loan.isActive()) continue;
        loan.printInfo();
    }
    cout << endl;
}


bool Library::borrowBook(const string& memberId, const string& isbn, const string& borrowDate) {
    Member* member = findMember(memberId);
    Book* book = findBook(isbn);

    if (!member || !book) {
        cout << "Error: Miembro o Libro no existe." << endl;
        return false;
    }
    if (!isBookAvailable(isbn)) {
        cout << "El libro ya esta prestado." << endl;
        return false;
    }

    loans.push_back(Loan(isbn, memberId, borrowDate));
    cout << "Prestamo exitoso." << endl;
    return true;
}

bool Library::returnBook(const string& memberId, const string& isbn, const string& returnDate) {
    Loan* loan = findActiveLoan(memberId, isbn);
    if (!loan) {
        cout << "No hay prestamo activo." << endl;
        return false;
    }
    loan->setReturnDate(returnDate);
    cout << "Libro devuelto." << endl;
    return true;
}


// Copie y pegue la funcion de borrowBook pero cambie book por CD
bool Library::borrowCD(string memberId, string cdId, string date) {
    Member* m = findMember(memberId);
    CD* c = findCD(cdId);

    if (m == nullptr) {
        cout << "Miembro no existe" << endl;
        return false;
    }
    if (c == nullptr) {
        cout << "CD no existe" << endl;
        return false;
    }

    // Utilizo la misma lógica de loan, guardando el ID del CD donde va el ISBN
    loans.push_back(Loan(cdId, memberId, date)); 
    cout << "CD prestado." << endl;
    return true;
}