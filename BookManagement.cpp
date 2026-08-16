#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <iomanip>
#include <algorithm>
#include <sstream>

using namespace std;

// Structures
struct Book {
    string bookID;
    string bookTitle;
    string author;
    string isbn;
    string category;
    int quantity;
    int availableCopies;
};

const string BOOKS_FILE = "books.txt";

// Function Prototypes
void displayMenu();
int getValidatedChoice(int minVal, int maxVal);

// CRUD Operations
void addBook(vector<Book>& books);
void updateBook(vector<Book>& books);
void deleteBook(vector<Book>& books);
void searchBook(const vector<Book>& books);
void displayAllBook(const vector<Book>& books);

// File Operations
void loadBooksFromFile(vector<Book>& books);
void saveBooksToFile(const vector<Book>& books);

// Helper Functions
string generateBookID(const vector<Book>& books);
bool isBookIDExists(const vector<Book>& books, const string& bookID);
bool isValidPositiveNumber(const string& str);
int findBookIndex(const vector<Book>& books, const string& bookID);
void sortBooksByID(vector<Book>& books);
void clearScreen();

int main() {
    vector<Book> books;
    int choice;

    // Load books from file on startup
    loadBooksFromFile(books);

    do {
        displayMenu();
        choice = getValidatedChoice(0, 5);

        // Clear input buffer after reading choice
        cin.ignore();

        switch (choice) {
        case 1:
            addBook(books);
            break;
        case 2:
            updateBook(books);
            break;
        case 3:
            deleteBook(books);
            break;
        case 4:
            searchBook(books);
            break;
        case 5:
            displayAllBook(books);
            break;
        case 0:
            cout << "Returning back to Main Menu..." << endl;
            break;
        default:
            cout << "Invalid choice. Please try again.\n" << endl;
        }

    } while (choice != 0);

    return 0;
}

void displayMenu() {
    clearScreen();
    cout << "=================================" << endl;
    cout << "          Book Menu" << endl;
    cout << "=================================" << endl;
    cout << "1. Add New Book" << endl;
    cout << "2. Update Book Information" << endl;
    cout << "3. Delete Book" << endl;
    cout << "4. Search Book" << endl;
    cout << "5. Display All Books" << endl;
    cout << "0. Back to Main Menu" << endl;
    cout << "=================================" << endl;
}

void addBook(vector<Book>& books) {
    Book newBook;
    string input;
    bool validInput = false;
    char confirm;

	clearScreen();
    cout << "=================================" << endl;
    cout << "           Add Book" << endl;
    cout << "=================================" << endl;
    newBook.bookID = generateBookID(books);
    cout << "Generated Book ID: " << newBook.bookID << endl;

    do {
        cout << "Enter Book Title (0 to return): ";
        getline(cin, newBook.bookTitle);

        if (newBook.bookTitle == "0") {
            return;
        }

        if (newBook.bookTitle.empty()) {
            cout << "Title cannot be empty!" << endl;
        }
        else {
            bool duplicateFound = false;
            for (int i = 0; i < books.size(); i++) {
                if (books[i].bookTitle == newBook.bookTitle) {
                    duplicateFound = true;
                    break;
                }
            }
            if (duplicateFound) {
                cout << "Title already exists in another book!" << endl;
            }
            else {
                validInput = true;
            }
        }
    } while (!validInput);

    validInput = false;

    do {
        cout << "Enter Author Name (0 to return): ";
        getline(cin, newBook.author);

        if (newBook.author == "0") {
            return;
        }

        if (newBook.author.empty()) {
            cout << "Author cannot be empty!" << endl;
        }
        else {
            validInput = true;
        }
    } while (!validInput);

    validInput = false;

    do {
        cout << "Enter ISBN (8 digits or 0 to return): ";
        getline(cin, newBook.isbn);

        if (newBook.isbn == "0") {
            return;
        }

        if (newBook.isbn.empty()) {
            cout << "ISBN cannot be empty!" << endl;
        }
        else {
            string cleanISBN = "";
            for (char c : newBook.isbn) {
                if (c != '-' && c != ' ') {
                    cleanISBN += c;
                }
            }

            bool isAllDigits = true;
            for (char c : cleanISBN) {
                if (!isdigit(c)) {
                    isAllDigits = false;
                    break;
                }
            }

            if (!isAllDigits || cleanISBN.length() != 8) {
                cout << "ISBN must be 8 digits!" << endl;
            }
            else {
                bool duplicateFound = false;
                for (int i = 0; i < books.size(); i++) {
                    if (books[i].isbn == cleanISBN) {
                        duplicateFound = true;
                        break;
                    }
                }
                if (duplicateFound) {
                    cout << "ISBN already exists in another book!" << endl;
                }
                else {
                    validInput = true;
                    newBook.isbn = cleanISBN;
                }
            }
        }
    } while (!validInput);

    validInput = false;

    do {
        cout << "\nSelect Category (0 to return): " << endl;
        cout << "1. Fiction          2. Non-Fiction" << endl;
        cout << "3. Science Fiction  4. Fantasy" << endl;
        cout << "5. Romance          6. Mystery" << endl;
        cout << "7. Horror           8. Biography" << endl;
        cout << "9. History          10. Children's" << endl;
        cout << "11. Other (Enter manually)" << endl;
        cout << "Enter your choice (0-11): ";

        string categoryChoice;
        getline(cin, categoryChoice);

        if (categoryChoice == "0") {
            return;
        }

        if (!isValidPositiveNumber(categoryChoice)) {
            cout << "Please enter a valid number!" << endl;
        }
        else {
            int choice = stoi(categoryChoice);

            switch (choice) {
            case 1:
                newBook.category = "Fiction";
                validInput = true;
                break;
            case 2:
                newBook.category = "Non-Fiction";
                validInput = true;
                break;
            case 3:
                newBook.category = "Science Fiction";
                validInput = true;
                break;
            case 4:
                newBook.category = "Fantasy";
                validInput = true;
                break;
            case 5:
                newBook.category = "Romance";
                validInput = true;
                break;
            case 6:
                newBook.category = "Mystery";
                validInput = true;
                break;
            case 7:
                newBook.category = "Horror";
                validInput = true;
                break;
            case 8:
                newBook.category = "Biography";
                validInput = true;
                break;
            case 9:
                newBook.category = "History";
                validInput = true;
                break;
            case 10:
                newBook.category = "Children's";
                validInput = true;
                break;
            case 11:
                do {
                    cout << "Enter Category: ";
                    getline(cin, newBook.category);

                    if (newBook.category.empty()) {
                        cout << "Category cannot be empty" << endl;
                    }
                    else {
                        validInput = true;
                    }
                } while (!validInput);
                break;
            default:
                cout << "Invalid choice! Please enter 1-11" << endl;
            }
        }
    } while (!validInput);

    validInput = false;

    do {
        cout << "Enter Quantity (0 to return): ";
        getline(cin, input);

        if (input == "0") {
            return;
        }

        if (!isValidPositiveNumber(input)) {
            cout << "Please enter a valid positive number!" << endl;
        }
        else {
            int qty = stoi(input);
            if (qty <= 0) {
                cout << "Quantity must be greater than 0!" << endl;
            }
            else {
                newBook.quantity = qty;
                newBook.availableCopies = qty;
                validInput = true;
            }
        }
    } while (!validInput);

    clearScreen();
    cout << "=================================" << endl;
    cout << "          BOOK DETAILS" << endl;
    cout << "=================================" << endl;
    cout << "Book ID    : " << newBook.bookID << endl;
    cout << "Title      : " << newBook.bookTitle << endl;
    cout << "Author     : " << newBook.author << endl;
    cout << "ISBN       : " << newBook.isbn << endl;
    cout << "Category   : " << newBook.category << endl;
    cout << "Quantity   : " << newBook.quantity << endl;
    cout << "Available  : " << newBook.availableCopies << endl;
    cout << "=================================" << endl;

    do {
        cout << "\nDo you want to save this book? (y/n): ";
        cin >> confirm;
        cin.clear();
        cin.ignore(1000, '\n');

        if (confirm == 'y' || confirm == 'Y') {
            books.push_back(newBook);
            cout << "\n=================================" << endl;
            cout << "     BOOK ADDED SUCCESSFULLY!" << endl;
            cout << "=================================" << endl;
            cout << "Please press \"Enter\" key back to Book Menu";

            cin.get();
            clearScreen();
            break;
        }
        else if (confirm == 'n' || confirm == 'N') {
            cout << "\nBook addition cancelled." << endl;
            cout << "Please press \"Enter\" key back to Book Menu";

            cin.get();
            clearScreen();
            break;
        }
        else {
            cout << "Please enter 'y' for yes or 'n' for no!" << endl;
        }
    } while (true);

    saveBooksToFile(books);
}

string generateBookID(const vector<Book>& books) {
    if (books.empty()) {
        return "B001";
    }

    vector<int> existingNumbers;
    for (const Book& book : books) {
        string id = book.bookID;
        if (id.length() >= 2 && id[0] == 'B') {
            string numPart = id.substr(1);
            if (isValidPositiveNumber(numPart)) {
                int num = stoi(numPart);
                existingNumbers.push_back(num);
            }
        }
    }

    sort(existingNumbers.begin(), existingNumbers.end());

    int expectedNum = 1;
    for (int num : existingNumbers) {
        if (num == expectedNum) {
            expectedNum++;
        }
        else if (num > expectedNum) {
            break;
        }
    }

    stringstream ss;
    ss << "B" << setw(3) << setfill('0') << expectedNum;
    return ss.str();
}

bool isBookIDExists(const vector<Book>& books, const string& bookID) {
    for (const Book& book : books) {
        if (book.bookID == bookID) {
            return true;
        }
    }
    return false;
}

bool isValidPositiveNumber(const string& str) {
    if (str.empty()) return false;
    for (char c : str) {
        if (!isdigit(c)) return false;
    }
    return true;
}

int findBookIndex(const vector<Book>& books, const string& bookID) {
    for (size_t i = 0; i < books.size(); i++) {
        if (books[i].bookID == bookID) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

void updateBook(vector<Book>& books) {
    string bookID;
    int choice;
    bool bookFound = false;
    char confirm;

    clearScreen();
    cout << "=================================" << endl;
    cout << "          Update Book" << endl;
    cout << "=================================" << endl;
    if (books.empty()) {
        cout << "No books in the system to update!" << endl;
        cout << "\nPlease press \"Enter\" key back to Book Menu";
        cin.get();
        return;
    }

    sort(
        books.begin(), books.end(), [](const Book& a, const Book& b) {
        return a.bookID < b.bookID;
        }
    );

    cout << "All available books:" << endl;
    cout << left
        << setw(6) << "BookID" << " | "
        << setw(30) << "Title" << " | "
        << setw(25) << "Author" << " | "
        << setw(8) << "ISBN" << " | "
        << setw(11) << "Category" << " | "
        << setw(3) << "Qty" << " | "
        << setw(10) << "Available" << endl;
    cout << string(110, '-') << endl;

    for (int i = 0; i < books.size(); i++) {
        cout << left;
        cout << " " << setw(5) << books[i].bookID << " | ";
        cout << setw(30) << books[i].bookTitle << " | ";
        cout << setw(25) << books[i].author << " | ";
        cout << setw(8) << books[i].isbn << " | ";
        cout << setw(11) << books[i].category << " | ";
        cout << right;
        cout << setw(3) << books[i].quantity << " | ";
        cout << setw(5) << books[i].availableCopies << endl;
    }
    cout << string(110, '-') << endl;

    do {
        cout << "Enter Book ID to update (0 to return): ";
        getline(cin, bookID);

        if (bookID == "0") {
            clearScreen();
            return;
        }

        if (bookID.empty()) {
            cout << "Book ID cannot be empty!" << endl;
        }
        else {
            string upperBookID = bookID;
            for (int i = 0; i < upperBookID.length(); i++) {
                upperBookID[i] = toupper(upperBookID[i]);
            }

            if (upperBookID.length() < 2 || upperBookID[0] != 'B') {
                cout << "Please enter a valid Book ID (e.g. B001)" << endl;
            }
            else {
                int index = findBookIndex(books, upperBookID);
                if (index != -1) {
                    bookFound = true;
                    bookID = upperBookID;
                }
                else {
                    cout << "Book with ID '" << upperBookID << "' not found!" << endl;
                    cout << "Please enter a valid Book ID" << endl;
                }
            }
        }
    } while (!bookFound);

    int index = findBookIndex(books, bookID);

    if (index == -1) {
        cout << "Book with ID '" << bookID << "'" << endl;
        return;
    }

    Book& book = books[index];

    clearScreen();
    cout << "Current Book Information:" << endl;
    cout << string(30, '-') << endl;
    cout << "Book ID:     " << book.bookID << endl;
    cout << "Title:       " << book.bookTitle << endl;
    cout << "Author:      " << book.author << endl;
    cout << "ISBN:        " << book.isbn << endl;
    cout << "Category:    " << book.category << endl;
    cout << "Quantity:    " << book.quantity << endl;
    cout << "Available:   " << book.availableCopies << endl;
    cout << string(30, '-') << endl;

    Book updatedBook = book;
    bool hasChanges = false;

    do {
        cout << "\nWhat would you like to update?" << endl;
        cout << "1. Title      2. Author" << endl;
        cout << "3. ISBN       4. Category" << endl;
        cout << "5. Quantity   6. Save Changes" << endl;
        cout << "0. Cancel Update" << endl;

        choice = getValidatedChoice(0, 6);
        cin.ignore();

        string input;
        bool validInput = false;

        switch (choice) {
        case 1:
            do {
                cout << "Enter new Title (0 to return): ";
                getline(cin, updatedBook.bookTitle);

                if (updatedBook.bookTitle == "0") {
                    clearScreen();
                    cout << "Current Book Information:" << endl;
                    cout << string(30, '-') << endl;
                    cout << "Book ID:     " << book.bookID << endl;
                    cout << "Title:       " << book.bookTitle << endl;
                    cout << "Author:      " << book.author << endl;
                    cout << "ISBN:        " << book.isbn << endl;
                    cout << "Category:    " << book.category << endl;
                    cout << "Quantity:    " << book.quantity << endl;
                    cout << "Available:   " << book.availableCopies << endl;
                    cout << string(30, '-') << endl;
                    break;
                }
                if (updatedBook.bookTitle.empty()) {
                    cout << "Title cannot be empty!" << endl;
                }
                else {
                    if (updatedBook.bookTitle == book.bookTitle) {
                        cout << "No change detected! Title is the same as original" << endl;
                    }
                    else {
                        bool duplicateFound = false;
                        for (int i = 0; i < books.size(); i++) {
                            if (i != index && books[i].bookTitle == updatedBook.bookTitle) {
                                duplicateFound = true;
                                break;
                            }
                        }
                        if (duplicateFound) {
                            cout << "Title already exists in another book!" << endl;
                        }
                        else {
                            validInput = true;
                            hasChanges = true;
                            cout << "Title updated!" << endl;
                        }
                    }
                }
            } while (!validInput);
            break;

        case 2:
            do {
                cout << "Enter new Author (0 to return): ";
                getline(cin, updatedBook.author);

                if (updatedBook.author == "0") {
                    clearScreen();
                    cout << "Current Book Information:" << endl;
                    cout << string(30, '-') << endl;
                    cout << "Book ID:     " << book.bookID << endl;
                    cout << "Title:       " << book.bookTitle << endl;
                    cout << "Author:      " << book.author << endl;
                    cout << "ISBN:        " << book.isbn << endl;
                    cout << "Category:    " << book.category << endl;
                    cout << "Quantity:    " << book.quantity << endl;
                    cout << "Available:   " << book.availableCopies << endl;
                    cout << string(30, '-') << endl;
                    break;
                }
                if (updatedBook.author.empty()) {
                    cout << "Author cannot be empty!" << endl;
                }
                else {
                    if (updatedBook.author == book.author) {
                        cout << "No change detected! Author is the same as original" << endl;
                    }
                    else {
                        validInput = true;
                        hasChanges = true;
                        cout << "Author updated!" << endl;
                    }
                }
            } while (!validInput);
            break;

        case 3:
            do {
                cout << "Enter new ISBN (8 digits, 0 to return): ";
                getline(cin, updatedBook.isbn);

                if (updatedBook.isbn == "0") {
                    clearScreen();
                    cout << "Original Book Information:" << endl;
                    cout << string(30, '-') << endl;
                    cout << "Book ID:     " << book.bookID << endl;
                    cout << "Title:       " << book.bookTitle << endl;
                    cout << "Author:      " << book.author << endl;
                    cout << "ISBN:        " << book.isbn << endl;
                    cout << "Category:    " << book.category << endl;
                    cout << "Quantity:    " << book.quantity << endl;
                    cout << "Available:   " << book.availableCopies << endl;
                    cout << string(30, '-') << endl;
                    break;
                }

                if (updatedBook.isbn.empty()) {
                    cout << "ISBN cannot be empty!" << endl;
                }
                else {
                    string cleanISBN = "";
                    for (char c : updatedBook.isbn) {
                        if (c != '-' && c != ' ') {
                            cleanISBN += c;
                        }
                    }

                    bool isAllDigits = true;
                    for (char c : cleanISBN) {
                        if (!isdigit(c)) {
                            isAllDigits = false;
                            break;
                        }
                    }

                    if (!isAllDigits || cleanISBN.length() != 8) {
                        cout << "ISBN must be 8 digits!" << endl;
                    }
                    else {
                        if (cleanISBN == book.isbn) {
                            cout << "No change detected! ISBN is the same as original" << endl;
                        }
                        else {
                            bool duplicateFound = false;
                            for (int i = 0; i < books.size(); i++) {
                                if (i != index && books[i].isbn == cleanISBN) {
                                    duplicateFound = true;
                                    break;
                                }
                            }
                            if (duplicateFound) {
                                cout << "ISBN already exists in another book!" << endl;
                            }
                            else {
                                validInput = true;
                                hasChanges = true;
                                updatedBook.isbn = cleanISBN;
                                cout << "ISBN updated to: " << updatedBook.isbn << endl;
                            }
                        }
                    }
                }
            } while (!validInput);
            break;

        case 4:
            do {
                cout << "\nSelect Category (0 to return): " << endl;
                cout << "1. Fiction          2. Non-Fiction" << endl;
                cout << "3. Science Fiction  4. Fantasy" << endl;
                cout << "5. Romance          6. Mystery" << endl;
                cout << "7. Horror           8. Biography" << endl;
                cout << "9. History          10. Children's" << endl;
                cout << "11. Other (Enter manually)" << endl;
                cout << "Enter your choice (0-11): ";

                string categoryChoice;
                getline(cin, categoryChoice);

                if (categoryChoice == "0") {
                    clearScreen();
                    cout << "Current Book Information:" << endl;
                    cout << string(30, '-') << endl;
                    cout << "Book ID:     " << book.bookID << endl;
                    cout << "Title:       " << book.bookTitle << endl;
                    cout << "Author:      " << book.author << endl;
                    cout << "ISBN:        " << book.isbn << endl;
                    cout << "Category:    " << book.category << endl;
                    cout << "Quantity:    " << book.quantity << endl;
                    cout << "Available:   " << book.availableCopies << endl;
                    cout << string(30, '-') << endl;
                    break;
                }

                if (!isValidPositiveNumber(categoryChoice)) {
                    cout << "Please enter a valid number!" << endl;
                }
                else {
                    int catChoice = stoi(categoryChoice);
                    string newCategory;

                    switch (catChoice) {
                    case 1: 
                        newCategory = "Fiction"; 
                        break;
                    case 2: 
                        newCategory = "Non-Fiction"; 
                        break;
                    case 3: 
                        newCategory = "Science Fiction"; 
                        break;
                    case 4: 
                        newCategory = "Fantasy"; 
                        break;
                    case 5: 
                        newCategory = "Romance"; 
                        break;
                    case 6: 
                        newCategory = "Mystery"; 
                        break;
                    case 7: 
                        newCategory = "Horror"; 
                        break;
                    case 8: 
                        newCategory = "Biography"; 
                        break;
                    case 9: 
                        newCategory = "History";
                        break;
                    case 10: 
                        newCategory = "Children's"; 
                        break;
                    case 11:
                        do {
                            cout << "Enter Category: ";
                            getline(cin, newCategory);

                            if (newCategory.empty()) {
                                cout << "Category cannot be empty!" << endl;
                            }
                            else {
                                break;
                            }
                        } while (true);
                        break;
                    default:
                        cout << "Please enter a number between 0 and 11" << endl;
                        continue;
                    }

                    if (newCategory == book.category) {
                        cout << "No change detected! Category is the same as original" << endl;
                    }
                    else {
                        updatedBook.category = newCategory;
                        validInput = true;
                        hasChanges = true;
                        cout << "Category updated to: " << updatedBook.category << endl;
                    }
                }
            } while (!validInput);
            break;

        case 5:
            do {
                cout << "Enter new Quantity (0 to return): ";
                getline(cin, input);

                if (input == "0") {
                    clearScreen();
                    cout << "Current Book Information:" << endl;
                    cout << string(30, '-') << endl;
                    cout << "Book ID:     " << book.bookID << endl;
                    cout << "Title:       " << book.bookTitle << endl;
                    cout << "Author:      " << book.author << endl;
                    cout << "ISBN:        " << book.isbn << endl;
                    cout << "Category:    " << book.category << endl;
                    cout << "Quantity:    " << book.quantity << endl;
                    cout << "Available:   " << book.availableCopies << endl;
                    cout << string(30, '-') << endl;
                    break;
                }
                if (!isValidPositiveNumber(input)) {
                    cout << "Please enter a valid positive number!" << endl;
                }
                else {
                    int qty = stoi(input);
                    if (qty <= 0) {
                        cout << "Quantity must be greater than 0" << endl;
                    }
                    else {
                        int borrowed = book.quantity - book.availableCopies;
                        if (qty < borrowed) {
                            cout << "WARNING: " << borrowed << " copy(ies) are currently borrowed" << endl;
                            cout << "New quantity (" << qty << ") is less than borrowed copies." << endl;
                            cout << "Available copies will be set to 0." << endl;
                            updatedBook.quantity = qty;
                            updatedBook.availableCopies = 0;
                        }
                        else {
                            updatedBook.quantity = qty;
                            updatedBook.availableCopies = qty - borrowed;
                        }
                        validInput = true;
                        hasChanges = true;
                        cout << "Quantity updated!" << endl;
                    }
                }
            } while (!validInput);
            break;

        case 6:
            if (!hasChanges) {
                cout << "\nNo changes made to save." << endl;
            }
            else {
                clearScreen();
                cout << "Updated Book Information:" << endl;
                cout << string(30, '-') << endl;
                cout << "Book ID:     " << updatedBook.bookID << endl;
                cout << "Title:       " << updatedBook.bookTitle << endl;
                cout << "Author:      " << updatedBook.author << endl;
                cout << "ISBN:        " << updatedBook.isbn << endl;
                cout << "Category:    " << updatedBook.category << endl;
                cout << "Quantity:    " << updatedBook.quantity << endl;
                cout << "Available:   " << updatedBook.availableCopies << endl;
                cout << string(30, '-') << endl;

                do {
                    cout << "\nDo you want to save these changes? (y/n): ";
                    cin >> confirm;
                    cin.ignore();

                    if (confirm == 'y' || confirm == 'Y') {
                        book = updatedBook;
                        saveBooksToFile(books);
                        cout << "\n=================================" << endl;
                        cout << "    BOOK UPDATED SUCCESSFULLY!" << endl;
                        cout << "=================================" << endl;
                        cout << "\nPlease press \"Enter\" key back to Book Menu";

                        cin.get();
                        clearScreen();
                        return;
                    }
                    else if (confirm == 'n' || confirm == 'N') {
                        cout << "\n=================================" << endl;
                        cout << "         BOOK CANCELLED" << endl;
                        cout << "=================================" << endl;
                        cout << "\nPlease press \"Enter\" key back to Book Menu";

                        cin.get();
                        clearScreen();
                        return;
                    }
                    else {
                        cout << "Please enter 'y' for yes or 'n' for no!" << endl;
                    }
                } while (true);
            }
            break;

        case 0:
            cout << "\nUpdate cancelled." << endl;
            cout << "\nPlease press \"Enter\" key back to Book Menu";

            cin.get();
            return;

        default:
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 6 && choice != 0);
}

void deleteBook(vector<Book>& books) {
    clearScreen();
    if (books.empty()) {
        cout << "\nNo books in the system to delete!" << endl;
        return;
    }

    string bookID;
    bool bookFound = false;
    char confirm;

    sort(
        books.begin(), books.end(), [](const Book& a, const Book& b) {
            return a.bookID < b.bookID;
        }
    );

    cout << "=================================" << endl;
    cout << "          Delete Book" << endl;
    cout << "=================================" << endl;

    cout << left
        << setw(6) << "BookID" << " | "
        << setw(30) << "Title" << " | "
        << setw(25) << "Author" << " | "
        << setw(8) << "ISBN" << " | "
        << setw(11) << "Category" << " | "
        << setw(3) << "Qty" << " | "
        << setw(10) << "Available" << endl;
    cout << string(110, '-') << endl;

    for (int i = 0; i < books.size(); i++) {
        cout << left;
        cout << " " << setw(5) << books[i].bookID << " | ";
        cout << setw(30) << books[i].bookTitle << " | ";
        cout << setw(25) << books[i].author << " | ";
        cout << setw(8) << books[i].isbn << " | ";
        cout << setw(11) << books[i].category << " | ";
        cout << right;
        cout << setw(3) << books[i].quantity << " | ";
        cout << setw(5) << books[i].availableCopies << endl;

    }
    cout << string(110, '-') << endl;

    do {
        cout << "Enter Book ID to delete (0 to return): ";
        getline(cin, bookID);

        if (bookID == "0") {
            return;
        }

        if (bookID.empty()) {
            cout << "Book ID cannot be empty!" << endl;
        }
        else {
            string upperBookID = bookID;
            for (int i = 0; i < upperBookID.length(); i++) {
                upperBookID[i] = toupper(upperBookID[i]);
            }
            bookFound = true;

            if (upperBookID.length() < 2 || upperBookID[0] != 'B') {
                cout << "Please enter a valid Book ID (e.g. B001)" << endl;
            }
            else {
                
                int index = findBookIndex(books, upperBookID);
                if (index != -1) {
                    bookFound = true;
                    bookID = upperBookID;
                }
                else {
                    cout << "Book with ID '" << upperBookID << "' not found!" << endl;
                    cout << "Please enter a valid Book ID" << endl;
                }
            }
        }
    } while (!bookFound);     

    int index = findBookIndex(books, bookID);

    if (index == -1) {
        cout << "Book with ID '" << bookID << "' not found!" << endl;
        cout << "\nPlease press \"Enter\" key back to Book Menu";
        cin.get();
        clearScreen();
        return;
    }

    clearScreen();
    cout << "Current Book Information To Delete:" << endl;
    cout << string(30, '-') << endl;
    cout << "Book ID:     " << books[index].bookID << endl;
    cout << "Title:       " << books[index].bookTitle << endl;
    cout << "Author:      " << books[index].author << endl;
    cout << "ISBN:        " << books[index].isbn << endl;
    cout << "Category:    " << books[index].category << endl;
    cout << "Quantity:    " << books[index].quantity << endl;
    cout << "Available:   " << books[index].availableCopies << endl;

    int borrowed = books[index].quantity - books[index].availableCopies;
    if (borrowed > 0) {
        cout << "WARNING: " << borrowed << " copy(ies) are currently borrowed!" << endl;
        cout << "Deleting this book may cause data inconsistency." << endl;
    }
    cout << string(30, '-') << endl;

    do {
        cout << "\nAre you sure you want to delete this book? (y/n): ";
        cin >> confirm;
        cin.ignore();

        if (confirm == 'y' || confirm == 'Y') {
            string deletedID = books[index].bookID;
            string deletedTitle = books[index].bookTitle;
            string deletedAuthor = books[index].author;
            string deletedCategory = books[index].category;

            books.erase(books.begin() + index);
            saveBooksToFile(books);

            cout << "\n=================================" << endl;
            cout << "  BOOK DELETED SUCCESSFULLY!" << endl;
            cout << "=================================" << endl;
            cout << "Book ID  : " << deletedID << endl;
            cout << "Title    : " << deletedTitle << endl;
            cout << "Author   : " << deletedAuthor << endl;
            cout << "Category : " << deletedCategory << endl;
            cout << "This action cannot be undone." << endl;
            cout << "=================================" << endl;
            cout << "\nPlease press \"Enter\" key back to Book Menu";

            cin.get();
            clearScreen();
            break;
        }
        else if (confirm == 'n' || confirm == 'N') {
            cout << "\n=================================" << endl;
            cout << "        DELETION CANCELLED" << endl;
            cout << "=================================" << endl;
            cout << "\nPlease press \"Enter\" key back to Book Menu";

            cin.get();
            clearScreen();
            break;
        }
        else {
            cout << "Please enter 'y' for yes or 'n' for no!" << endl;
        }
    } while (true);
}

void searchBook(const vector<Book>& books) {
    clearScreen();
    if (books.empty()) {
        cout << "\n--- No books in the system to search. ---\n" << endl;
        return;
    }

    int searchChoice;
    string searchTerm;
    bool found = false;
    int matchCount = 0;

    do {
        clearScreen();
        cout << "=================================" << endl;
        cout << "          Search Book" << endl;
        cout << "=================================" << endl;

        cout << "All available books in system:" << endl;
        cout << string(95, '-') << endl;
        cout << left
            << setw(7) << "    BookID" << " | "
            << setw(30) << "Title" << " | "
            << setw(25) << "Author" << " | "
            << setw(11) << "Category" << endl;
        cout << string(95, '-') << endl;

        for (int i = 0; i < books.size(); i++) {
            cout << left;
            cout << "[" << (i + 1) << "]  ";
            cout << setw(5) << books[i].bookID << " | ";
            cout << setw(30) << books[i].bookTitle << " | ";
            cout << setw(25) << books[i].author << " | ";
            cout << setw(11) << books[i].category << endl;
        }
        cout << string(95, '-') << endl;

        cout << "\nSearch by:" << endl;
        cout << "1. Book ID    2. Title" << endl;
        cout << "3. Author     4. Category" << endl;
        cout << "0. Back to Menu" << endl;
        searchChoice = getValidatedChoice(0, 4);
        cin.ignore();

        if (searchChoice == 0) { 
            return;
        }

        cout << "Enter search term: ";
        getline(cin, searchTerm);

        if (searchTerm.empty()) {
            cout << "Search term cannot be empty!" << endl;
            continue;
        }

        clearScreen();
        cout << "=================================" << endl;
        cout << "         SEARCH RESULT" << endl;
        cout << "=================================" << endl;

        for (int i = 0; i < books.size(); i++) {
            bool match = false;

            string searchLower = searchTerm;
            for (int j = 0; j < searchLower.length(); j++) {
                searchLower[j] = tolower(searchLower[j]);
            }

            if (searchChoice == 1) {
                string idLower = books[i].bookID;
                for (int j = 0; j < idLower.length(); j++) {
                    idLower[j] = tolower(idLower[j]);
                }
                if (idLower.find(searchLower) != string::npos) {
                    match = true;
                }
            }
            else if (searchChoice == 2) {
                string titleLower = books[i].bookTitle;
                for (int j = 0; j < titleLower.length(); j++) {
                    titleLower[j] = tolower(titleLower[j]);
                }
                if (titleLower.find(searchLower) != string::npos) {
                    match = true;
                }
            }
            else if (searchChoice == 3) {
                string authorLower = books[i].author;
                for (int j = 0; j < authorLower.length(); j++) {
                    authorLower[j] = tolower(authorLower[j]);
                }
                if (authorLower.find(searchLower) != string::npos) {
                    match = true;
                }
            }
            else if (searchChoice == 4) {
                string categoryLower = books[i].category;
                for (int j = 0; j < categoryLower.length(); j++) {
                    categoryLower[j] = tolower(categoryLower[j]);
                }
                if (categoryLower.find(searchLower) != string::npos) {
                    match = true;
                }
            }

            if (match) {
                cout << "\nBook found:" << endl;
                cout << string(30, '-') << endl;
                cout << "Book ID:     " << books[i].bookID << endl;
                cout << "Title:       " << books[i].bookTitle << endl;
                cout << "Author:      " << books[i].author << endl;
                cout << "ISBN:        " << books[i].isbn << endl;
                cout << "Category:    " << books[i].category << endl;
                cout << "Quantity:    " << books[i].quantity << endl;
                cout << "Available:   " << books[i].availableCopies << endl;
                cout << string(30, '-') << endl;
                found = true;
                matchCount++;
            }
        }

        if (!found) {
            cout << "\nNo books found matching '" << searchTerm << "'" << endl;
        }
        else {
            cout << "\nTotal matches found: " << matchCount << endl;
        }

        char again;
        do {
            cout << "\nDo you want to search again? (y/n): ";
            cin >> again;
            cin.ignore();

            if (again == 'y' || again == 'Y') {
                break;
            }
            else if (again == 'n' || again == 'N') {
                return;
            }
            else {
                cout << "Please enter 'y' for yes or 'n' for no!" << endl;
            }
        } while (true);

        found = false;
        matchCount = 0;

    } while (true);
}

void displayAllBook(const vector<Book>& books) {
    clearScreen();
    if (books.empty()) {
        cout << "\n--- No books found in the system. ---" << endl;
    }
    else {
        vector<Book> sortedBooks = books;
        sort(
            sortedBooks.begin(), sortedBooks.end(), [](const Book& a, const Book& b) {
            return a.bookID < b.bookID;
            }
        );

        cout << string(110, '-') << endl;
        cout << "                    ALL BOOKS IN SYSTEM" << endl;
        cout << "                    Total: " << books.size() << " book(s)" << endl;
        cout << string(110, '-') << endl;

        cout << left
            << setw(6) << "BookID" << " | "
            << setw(30) << "Title" << " | "
            << setw(25) << "Author" << " | "
            << setw(8) << "ISBN" << " | "
            << setw(11) << "Category" << " | "
            << setw(3) << "Qty" << " | "
            << setw(10) << "Available" << endl;
        cout << string(110, '-') << endl;

        for (int i = 0; i < books.size(); i++) {
            cout << left;
            cout << " " << setw(5) << books[i].bookID << " | ";
            cout << setw(30) << books[i].bookTitle << " | ";
            cout << setw(25) << books[i].author << " | ";
            cout << setw(8) << books[i].isbn << " | ";
            cout << setw(11) << books[i].category << " | ";
            cout << right;
            cout << setw(3) << books[i].quantity << " | ";
            cout << setw(5) << books[i].availableCopies << endl;
            
        }
        cout << string(110, '-') << endl;
    }
    cout << "\nPlease press \"Enter\" key back to Book Menu";

    cin.get();
    clearScreen();
    return;
    
}

void loadBooksFromFile(vector<Book>& books) {
    books.clear();

    ifstream file(BOOKS_FILE);

    if (!file.is_open()) {
        cout << "books.txt not found. Creating new file..." << endl;
        ofstream newFile("books.txt");
        if (newFile.is_open()) {
            newFile << "BookID|Title|Author|ISBN|Category|Quantity|AvailableCopies" << endl;
            newFile.close();
            cout << "books.txt created successfully!" << endl;
        }
        return;
    }

    Book book;
    string line;

    if (!getline(file, line)) {
        cout << "File is empty." << endl;
        file.close();
        return;
    }

    int bookCount = 0;

    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        stringstream ss(line);

        if (getline(ss, book.bookID, '|') &&
            getline(ss, book.bookTitle, '|') &&
            getline(ss, book.author, '|') &&
            getline(ss, book.isbn, '|') &&
            getline(ss, book.category, '|')) {

            string qtyStr, availStr;
            if (getline(ss, qtyStr, '|') && getline(ss, availStr)) {
                book.quantity = stoi(qtyStr);
                book.availableCopies = stoi(availStr);

                books.push_back(book);
                bookCount++;
            }
        }
    }

    file.close();
    cout << "Loaded " << bookCount << " book(s) from file." << endl;
}

void saveBooksToFile(const vector<Book>& books) {
    ofstream file("books.txt");

    if (!file.is_open()) {
        cout << "Unable to save books to file!" << endl;
        return;
    }

    file << "BookID|Title|Author|ISBN|Category|Quantity|AvailableCopies" << endl;

    for (const Book& book : books) {
        file << book.bookID << "|"
            << book.bookTitle << "|"
            << book.author << "|"
            << book.isbn << "|"
            << book.category << "|"
            << book.quantity << "|"
            << book.availableCopies << endl;
    }

    file.close();
}

void sortBooksByID(vector<Book>& books) {
    for (int i = 0; i < books.size() - 1; i++) {
        for (int j = 0; j < books.size() - i - 1; j++) {
            if (books[j].bookID > books[j + 1].bookID) {
                Book temp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temp;
            }
        }
    }
}

int getValidatedChoice(int minVal, int maxVal) {
    int choice;
    bool valid = false;
    string input;

    while (!valid) {
        cout << "Enter your choice (" << minVal << "-" << maxVal << "): ";
        cin >> input;

        bool isNumber = true;
        for (char c : input) {
            if (!isdigit(c)) {
                isNumber = false;
                break;
            }
        }

        if (!isNumber) {
            cout << "Please enter a number between " << minVal << " and " << maxVal << "\n" << endl;
            continue;
        }

        choice = stoi(input);

        if (choice >= minVal && choice <= maxVal) {
            valid = true;
        }
        else {
            cout << "Please enter a number between " << minVal << " and " << maxVal << "\n" << endl;
        }
    }

    return choice;
}

void clearScreen() {
	system("cls"); 
}
