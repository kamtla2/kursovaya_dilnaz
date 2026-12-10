#include <iostream>
#include <string>
using namespace std;
struct Book {
    string title;
    string author;
    int pages;
    bool isBorrowed;
};
void borrowBook(Book* ptr) {
    if (ptr->isBorrowed) {
        cout << "Кешіріңіз, \"" << ptr->title << "\" кітабы қазір бос емес.\n";
    } else {
        ptr->isBorrowed = true;
        cout << "\"" << ptr->title << "\" кітабы сәтті рәсімделді.\n";
    }
}
void printBookInfo(const Book* ptr) {
    cout << "--- Кітап туралы ақпарат ---\n";
    cout << "Атауы: " << ptr->title << "\n";
    cout << "Авторы: " << ptr->author << "\n";
    cout << "Бет саны: " << ptr->pages << "\n";
    cout << "Күйі: " << (ptr->isBorrowed ? "Оқырманда" : "Кітапханада бар") << "\n\n";
}
int main() {
    Book book1 = {"К югу от границы, на запад от солнца", "Харуки Мураками", 190, false};
    Book* bookPtr = &book1;
    printBookInfo(bookPtr);
    borrowBook(bookPtr);
    printBookInfo(bookPtr);
    Book* dynamicBook = new Book{"Врата Расемон", "Рюноске Акутагава", 450, false};
    printBookInfo(dynamicBook);
    borrowBook(dynamicBook);
    printBookInfo(dynamicBook);
    delete dynamicBook;
    dynamicBook = nullptr;
    return 0;
}
