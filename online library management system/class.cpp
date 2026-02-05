#include <iostream>
#include <vector>
using namespace std;
class Book {

private:
    int bookID;
    string title;
    string author;
    bool isAvailable;

public:
    Book(int id, string t, string a) {
        bookID = id;
        title = t;
        author = a;
        isAvailable = true;
    }

    int getID() {return bookID;}
    string getTitle() {return title;}
    string getAuthor() {return author;}
    bool available() {return isAvailable;}

    void borrowBook() {
        if (isAvailable)
            isAvailable = false;
        else
            cout << "Book already borrowed.\n";
    }

    void returnBook() {
        isAvailable = true;
    }
};


class User {

private:
    int userID;
    string name;
    vector<int> borrowedBooks;

public:
    User(int id, string n) {
        userID = id;
        name = n;
    }

    int getID() {return userID;}
     void borrowBook(int bookID) {
     borrowedBooks.push_back(bookID);
    }

    void returnBook(int bookID) {
        for (auto it = borrowedBooks.begin(); it != borrowedBooks.end(); it++) {
            if (*it == bookID) {
                borrowedBooks.erase(it);
                break;
            }
        }
    }
};


class Library {
    
private:
    vector<Book> books;
    vector<User> users;

public:
    void addBook(Book b) {
        books.push_back(b);
    }

    void addUser(User u) {
        users.push_back(u);
    }

    Book* findBook(int id) {
        for (auto &b : books)
            if (b.getID() == id)
                return &b;
        return nullptr;
    }

    User* findUser(int id) {
        for (auto &u : users)
            if (u.getID() == id)
                return &u;
        return nullptr;
    }

    void borrowBook(int userID, int bookID) {
        Book* book = findBook(bookID);
        User* user = findUser(userID);

        if (book && user && book->available()) {
            book->borrowBook();
            user->borrowBook(bookID);
            cout << "Book borrowed successfully.\n";
        } else {
            cout << "Borrowing failed.\n";
        }
    }

    void returnBook(int userID, int bookID) {
        Book* book = findBook(bookID);
        User* user = findUser(userID);

        if (book && user) {
            book->returnBook();
            user->returnBook(bookID);
            cout << "Book returned successfully.\n";
        }
    }
};

int main() {
    Library lib;

    lib.addBook(Book(1, "fathers of nation", "suu bin suu"));
    lib.addUser(User(101, "hassan"));
//test borowing and returning books
    lib.borrowBook(101, 1);   
    lib.borrowBook(101, 1);   
    lib.returnBook(101, 1);   
    lib.borrowBook(999, 1);   

    return 0;
}