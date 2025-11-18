#include <iostream>
#include <string>
#include "Library.h"

using namespace std;

int main() {
    Library library;

    // Datos de prueba
    library.addBook(Book("C++ Basico", "Juan Perez", "123", 2020));
    library.addBook(Book("Mate 1", "Newton", "456", 1700));
    
    // Agrego unos CDs
    library.addCD(CD("Musica Pop", "Shakira", "CD1", 12));
    library.addCD(CD("Rock", "Queen", "CD2", 15));

    library.addMember(Member("Pepe", "M1", 2));
    library.addMember(Member("Ana", "M2", 2));

    int op = -1;
    while (op != 0) {
        cout << "\n1. Ver Libros\n2. Ver Miembros\n3. Ver Prestamos\n4. Prestar Libro\n5. Devolver Libro\n";
        cout << "6. Ver CDs\n7. Prestar CD\n";
        cout << "8. Borrar Libro\n9. Borrar Miembro\n10. Buscar Libro\n0. Salir\n";
        cout << "Opcion: ";
        cin >> op;

        string m, i, d;

        if (op == 1) library.listBooks();
        else if (op == 2) library.listMembers();
        else if (op == 3) library.listLoans(true);
        else if (op == 4) {
            cout << "Miembro ID: "; cin >> m;
            cout << "ISBN: "; cin >> i;
            cout << "Fecha: "; cin >> d;
            library.borrowBook(m, i, d);
        }
        else if (op == 5) {
            cout << "Miembro ID: "; cin >> m;
            cout << "ISBN: "; cin >> i;
            cout << "Fecha: "; cin >> d;
            library.returnBook(m, i, d);
        }
        else if (op == 6) {
            library.listCDs();
        }
        else if (op == 7) {
            cout << "Miembro ID: "; cin >> m;
            cout << "CD ID: "; cin >> i;
            cout << "Fecha: "; cin >> d;
            library.borrowCD(m, i, d);
        }
        else if (op == 8) {
            cout << "ISBN a borrar: "; cin >> i;
            library.removeBook(i);
        }
        else if (op == 9) {
            cout << "ID Miembro a borrar: "; cin >> m;
            library.removeMember(m);
        }
        else if (op == 10) {
            cout << "Escribe Titulo o ISBN: "; 
            cin.ignore(); 
            getline(cin, i); 
            library.searchBook(i);
        }
    }

    return 0;
}