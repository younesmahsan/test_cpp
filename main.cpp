#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>

// Forward declaration of Patron class
class Patron;

// #############################################################################
// ## Book Class
// #############################################################################
// Represents a single book in the library's collection.
class Book {
private:
    std::string title;
    std::string author;
    std::string isbn;
    bool isCheckedOut;
    Patron* checkedOutBy; // Pointer to the patron who has the book

public:
    // Constructor
    Book(const std::string& title, const std::string& author, const std::string& isbn)
        : title(title), author(author), isbn(isbn), isCheckedOut(false), checkedOutBy(nullptr) {}

    // Destructor
    ~Book() {
        // In a real-world scenario, you might have cleanup code here.
        // For this example, it's simple.
    }

    // --- Getters ---
    std::string getTitle() const { return title; }
    std::string getAuthor() const { return author; }
    std::string getISBN() const { return isbn; }
    bool getStatus() const { return isCheckedOut; }
    Patron* getPatron() const { return checkedOutBy; }

    // --- Member Functions ---
    // Marks the book as checked out by a specific patron
    void checkOut(Patron* patron) {
        isCheckedOut = true;
        checkedOutBy = patron;
    }

    // Marks the book as returned
    void returnBook() {
        isCheckedOut = false;
        checkedOutBy = nullptr;
    }

    // Displays book details
    void display() const {
        std::cout << "  - Title: " << title << "\n";
        std::cout << "    Author: " << author << "\n";
        std::cout << "    ISBN: " << isbn << "\n";
        std::cout << "    Status: " << (isCheckedOut ? "Checked Out" : "Available") << "\n";
    }
};

// #############################################################################
// ## Patron Class
// #############################################################################
// Represents a library member.
class Patron {
private:
    std::string name;
    int libraryID;
    std::vector<Book*> borrowedBooks; // A list of pointers to borrowed books

public:
    // Constructor
    Patron(const std::string& name, int libraryID)
        : name(name), libraryID(libraryID) {}

    // --- Getters ---
    std::string getName() const { return name; }
    int getLibraryID() const { return libraryID; }
    const std::vector<Book*>& getBorrowedBooks() const { return borrowedBooks; }


    // --- Member Functions ---
    // Adds a book to the patron's list of borrowed books
    void borrowBook(Book* book) {
        borrowedBooks.push_back(book);
    }

    // Removes a book from the patron's list
    void returnBook(Book* book) {
        // Find the book in the vector and remove it
        borrowedBooks.erase(
            std::remove(borrowedBooks.begin(), borrowedBooks.end(), book),
            borrowedBooks.end()
        );
    }

    // Displays patron details
    void display() const {
        std::cout << "  - Name: " << name << "\n";
        std::cout << "    Library ID: " << libraryID << "\n";
        std::cout << "    Books Borrowed: " << borrowedBooks.size() << "\n";
        if (!borrowedBooks.empty()) {
            std::cout << "      Titles:\n";
            for (const auto& book : borrowedBooks) {
                std::cout << "        * " << book->getTitle() << "\n";
            }
        }
    }
};

// #############################################################################
// ## Library Class
// #############################################################################
// Manages the collections of books and patrons and the interactions between them.
class Library {
private:
    std::vector<Book> allBooks;
    std::vector<Patron> allPatrons;
    int nextPatronID;

public:
    // Constructor
    Library() : nextPatronID(1001) {}

    // --- Management Functions ---
    void addBook(const std::string& title, const std::string& author, const std::string& isbn) {
        allBooks.emplace_back(title, author, isbn);
        std::cout << "\n[SUCCESS] Book '" << title << "' added to the library.\n";
    }

    void addPatron(const std::string& name) {
        allPatrons.emplace_back(name, nextPatronID++);
        std::cout << "\n[SUCCESS] Patron '" << name << "' registered with ID " << nextPatronID - 1 << ".\n";
    }

    // --- Search Functions ---
    Book* findBookByISBN(const std::string& isbn) {
        for (auto& book : allBooks) {
            if (book.getISBN() == isbn) {
                return &book;
            }
        }
        return nullptr; // Not found
    }

    Patron* findPatronByID(int id) {
        for (auto& patron : allPatrons) {
            if (patron.getLibraryID() == id) {
                return &patron;
            }
        }
        return nullptr; // Not found
    }

    // --- Core Operations ---
    void checkOutBook(const std::string& isbn, int patronID) {
        Book* book = findBookByISBN(isbn);
        Patron* patron = findPatronByID(patronID);

        if (!book) {
            std::cout << "\n[ERROR] Book with ISBN " << isbn << " not found.\n";
            return;
        }
        if (!patron) {
            std::cout << "\n[ERROR] Patron with ID " << patronID << " not found.\n";
            return;
        }
        if (book->getStatus()) {
            std::cout << "\n[ERROR] Book '" << book->getTitle() << "' is already checked out.\n";
            return;
        }

        book->checkOut(patron);
        patron->borrowBook(book);
        std::cout << "\n[SUCCESS] '" << book->getTitle() << "' checked out to " << patron->getName() << ".\n";
    }

    void returnBook(const std::string& isbn) {
        Book* book = findBookByISBN(isbn);

        if (!book) {
            std::cout << "\n[ERROR] Book with ISBN " << isbn << " not found.\n";
            return;
        }
        if (!book->getStatus()) {
            std::cout << "\n[ERROR] Book '" << book->getTitle() << "' is not currently checked out.\n";
            return;
        }

        Patron* patron = book->getPatron();
        patron->returnBook(book);
        book->returnBook();
        std::cout << "\n[SUCCESS] '" << book->getTitle() << "' has been returned.\n";
    }

    // --- Display Functions ---
    void displayAllBooks() const {
        std::cout << "\n--- Library Book Collection (" << allBooks.size() << " total) ---\n";
        if (allBooks.empty()) {
            std::cout << "  The library has no books.\n";
        } else {
            for (const auto& book : allBooks) {
                book.display();
                std::cout << "  -------------------------------------\n";
            }
        }
    }

    void displayAllPatrons() const {
        std::cout << "\n--- Library Patron List (" << allPatrons.size() << " total) ---\n";
        if (allPatrons.empty()) {
            std::cout << "  There are no registered patrons.\n";
        } else {
            for (const auto& patron : allPatrons) {
                patron.display();
                std::cout << "  -------------------------------------\n";
            }
        }
    }
};

// #############################################################################
// ## Utility Functions
// #############################################################################
void printMenu() {
    std::cout << "\n========= Library Management System =========\n";
    std::cout << "1. Add a new book\n";
    std::cout << "2. Register a new patron\n";
    std::cout << "3. Check out a book\n";
    std::cout << "4. Return a book\n";
    std::cout << "5. List all books\n";
    std::cout << "6. List all patrons\n";
    std::cout << "7. Exit\n";
    std::cout << "===========================================\n";
    std::cout << "Enter your choice: ";
}

void clearInputBuffer() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// #############################################################################
// ## Main Function
// #############################################################################
int main() {
    Library myLibrary;

    // Pre-populate with some data
    myLibrary.addBook("The Hobbit", "J.R.R. Tolkien", "978-0-345-33968-3");
    myLibrary.addBook("Dune", "Frank Herbert", "978-0-441-01359-3");
    myLibrary.addBook("1984", "George Orwell", "978-0-452-28423-4");
    myLibrary.addPatron("Alice");
    myLibrary.addPatron("Bob");

    int choice;
    do {
        printMenu();
        std::cin >> choice;

        // Handle non-integer input
        if (std::cin.fail()) {
            std::cout << "\n[ERROR] Invalid input. Please enter a number.\n";
            std::cin.clear();
            clearInputBuffer();
            choice = 0; // Reset choice to loop again
            continue;
        }
        
        clearInputBuffer(); // Consume the rest of the line

        switch (choice) {
            case 1: {
                std::string title, author, isbn;
                std::cout << "Enter book title: ";
                std::getline(std::cin, title);
                std::cout << "Enter book author: ";
                std::getline(std::cin, author);
                std::cout << "Enter book ISBN: ";
                std::getline(std::cin, isbn);
                myLibrary.addBook(title, author, isbn);
                break;
            }
            case 2: {
                std::string name;
                std::cout << "Enter patron name: ";
                std::getline(std::cin, name);
                myLibrary.addPatron(name);
                break;
            }
            case 3: {
                std::string isbn;
                int patronID;
                std::cout << "Enter book ISBN to check out: ";
                std::getline(std::cin, isbn);
                std::cout << "Enter your Library ID: ";
                std::cin >> patronID;
                clearInputBuffer();
                myLibrary.checkOutBook(isbn, patronID);
                break;
            }
            case 4: {
                std::string isbn;
                std::cout << "Enter book ISBN to return: ";
                std::getline(std::cin, isbn);
                myLibrary.returnBook(isbn);
                break;
            }
            case 5:
                myLibrary.displayAllBooks();
                break;
            case 6:
                myLibrary.displayAllPatrons();
                break;
            case 7:
                std::cout << "\nExiting the Library Management System. Goodbye!\n";
                break;
            default:
                std::cout << "\n[ERROR] Invalid choice. Please try again.\n";
                break;
        }
    } while (choice != 7);

    return 0;
}
