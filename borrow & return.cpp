#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <iomanip>
#include <algorithm>
#include <sstream>

using namespace std;

struct BorrowRecord{
    string recordID;
    string memberID;
    string bookID;
    string borrowDate;
    string dueDate;
    string returnDate;
    string status;
    int renewCount = 0;
};
vector<BorrowRecord> borrowRecords;

struct Member{
    string memberID;
    string memberName;
    string phoneNum;
    string email;
    string membershipType;
    string membershipStatus;
};
vector<Member> members;

struct Book {
    string bookID;
    string bookTitle;
    string author;
    string isbn;
    string category;
    int quantity;
    int availableCopies;
};
vector<Book> books;

const string BORROW_FILE = "borrow.txt";
const string BOOKS_FILE = "books.txt";
const int LOAN_PERIOD_DAYS = 14;
const int MAX_RENEW_COUNT = 2;

// Admin Functions
// Functions available only to administrators
void adminBorrowMenu();
void adminBorrowBook();
void adminReturnBook();
void adminRenewBook();
void viewAllBorrowRecords();
void viewOverdueBooks();

// Member Functions
// Functions available only to registered members
void memberBorrowMenu(const string& memberID);
void memberBorrowBook(const string& memberID);
void memberReturnBook(const string& memberID);
void memberRenewBook(const string& memberID);
void viewMyBorrowHistory(const string& memberID);
void viewMyBorrowedBooks(const string& memberID);

// Common Functions
// Functions used by both admin and members
void checkAvailability();
void displayBorrowRecordTable(const vector<BorrowRecord>& records);

// File Operations
void loadBorrowRecords(vector<BorrowRecord>& records);
void saveBorrowRecords(const vector<BorrowRecord>& records);

//Helper Functions
string generateRecordID(const vector<BorrowRecord>& records);
string getCurrentDate();
string calculateDueDate(int daysToAdd);
string getMemberName(const string& memberID);
string getBookTitle(const string& bookID);
string toUpperCase(string text);
bool isMemberActive(const string& memberID);
bool isBookAvailable(const string& bookID, int quantityNeeded = 1);
void updateOverdueStatus();
void initBorrowReturn();
void clearScreen();
void pauseScreen();
int daysBetweenDates(const string& date1, const string& date2);
int getValidatedChoice(int minVal, int maxVal);
int safeStoi(const string& str);

//book management
void loadBooksFromFile(vector<Book>& books);
void saveBooksToFile(const vector<Book>& books);
int safeStoiFromFile(const string& str, int defaultValue = 0);

//member management 
void adminMenu();
void loadMembers();
void memberMenu(const string& memberID);


//login madule
bool login(string& loggedInRole, string& loggedInMemberID);

int main()
{
    // Load existing data
    loadBorrowRecords(borrowRecords);
    loadMembers();
    loadBooksFromFile(books);

    // Update overdue status
    updateOverdueStatus();

    int choice;
    string memberID;
    string loggedInRole;
    string loggedInMemberID;

    while (!login(loggedInRole, loggedInMemberID)) {
        // Loop until successful login
    }

    clearScreen();

    if (loggedInRole == "Admin") {
        adminMenu();
    }
    else if (loggedInRole == "Member") {
        memberMenu(loggedInMemberID);
    }
    else {
        cout << "\nInvalid user role.\n";
    }

    cout << "\nThank you for using the Smart Library Management System.\n";

    return 0;
}

void adminBorrowMenu() {
    int choice;

    do {
        clearScreen();
        cout << "\n=============================================\n";
        cout << "         ADMIN - BORROW MANAGEMENT\n";
        cout << "=============================================\n";
        cout << "1. Borrow Book for Member\n";
        cout << "2. Process Book Return\n";
        cout << "3. Process Book Renewal\n";
        cout << "4. View All Borrow Records\n";
        cout << "5. View Overdue Books\n";
        cout << "6. Check Book Availability\n";
        cout << "0. Back\n";
        cout << "=============================================\n";

        choice = getValidatedChoice(0, 6);
        cin.ignore();

        switch (choice) {
        case 1:
            adminBorrowBook();
            pauseScreen();
            break;
        case 2:
            adminReturnBook();
            pauseScreen();
            break;
        case 3:
            adminRenewBook();
            pauseScreen();
            break;
        case 4:
            viewAllBorrowRecords();
            pauseScreen();
            break;
        case 5:
            viewOverdueBooks();
            pauseScreen();
            break;
        case 6:
            checkAvailability();
            pauseScreen();
            break;
        case 0:
            return;
        default:
            cout << "\nInvalid choice!\n";
            pauseScreen();
        }
    } while (choice != 0);
}

void adminBorrowBook() {
    clearScreen();
    cout << "\n=============================================\n";
    cout << "          ADMIN - BORROW BOOK FOR MEMBER\n";
    cout << "=============================================\n";

    // Check if system has members and books
    if (members.empty()) {
        cout << "\nNo members in the system. Please add members first.\n";
        return;
    }

    if (books.empty()) {
        cout << "\nNo books in the system. Please add books first.\n";
        return;
    }

    vector<BorrowRecord> records;
    loadBorrowRecords(records);

    string memberID;
    bool memberFound = false;

    // Display all members for reference
    cout << "\n--- MEMBER LIST ---\n";
    cout << left << setw(10) << "Member ID"
        << setw(25) << "Name"
        << setw(15) << "Status" << endl;
    cout << string(50, '-') << endl;

    for (const Member& member : members) {
        cout << left << setw(10) << member.memberID
            << setw(25) << member.memberName
            << setw(15) << member.membershipStatus << endl;
    }
    cout << string(50, '-') << endl;

    // Get and validate member ID
    do {
        cout << "\nEnter Member ID (0 to cancel): ";
        getline(cin, memberID);
        memberID = toUpperCase(memberID);

        if (memberID == "0") {
            cout << "\nBorrow operation cancelled.\n";
            return;
        }

        for (const Member& member : members) {
            if (member.memberID == memberID) {
                memberFound = true;
                break;
            }
        }

        if (!memberFound) {
            cout << "Member not found. Please enter a valid Member ID.\n";
        }
    } while (!memberFound);

    // Check if member is active
    if (!isMemberActive(memberID)) {
        cout << "\nMember account is not active. Cannot borrow books.\n";
        return;
    }

    // Check if member has overdue books
    bool hasOverdue = false;
    for (const BorrowRecord& record : records) {
        if (record.memberID == memberID && record.status == "Overdue") {
            hasOverdue = true;
            break;
        }
    }

    if (hasOverdue) {
        cout << "\nMember has overdue books. Please return them before borrowing new books.\n";
        return;
    }

    // Display available books
    cout << "\n--- AVAILABLE BOOKS ---\n";
    cout << left << setw(10) << "Book ID"
        << setw(35) << "Title"
        << setw(20) << "Author"
        << setw(10) << "Available" << endl;
    cout << string(75, '-') << endl;

    bool hasAvailableBooks = false;
    for (const Book& book : books) {
        if (book.availableCopies > 0) {
            hasAvailableBooks = true;
            cout << left << setw(10) << book.bookID
                << setw(35) << book.bookTitle
                << setw(20) << book.author
                << setw(10) << book.availableCopies << endl;
        }
    }

    if (!hasAvailableBooks) {
        cout << "\nNo books are currently available for borrowing.\n";
        return;
    }
    cout << string(75, '-') << endl;

    // Get and validate book ID
    string bookID;
    bool bookFound = false;

    do {
        cout << "\nEnter Book ID to borrow (0 to cancel): ";
        getline(cin, bookID);
        bookID = toUpperCase(bookID);

        if (bookID == "0") {
            cout << "\nBorrow operation cancelled.\n";
            return;
        }

        for (const Book& book : books) {
            if (book.bookID == bookID) {
                bookFound = true;
                break;
            }
        }

        if (!bookFound) {
            cout << "Book not found. Please enter a valid Book ID.\n";
        }
    } while (!bookFound);

    // Check book availability
    if (!isBookAvailable(bookID, 1)) {
        cout << "\nThis book is currently not available for borrowing.\n";
        return;
    }

    // Check if member already borrowed this book
    for (const BorrowRecord& record : records) {
        if (record.memberID == memberID &&
            record.bookID == bookID &&
            record.status != "Returned") {
            cout << "\nMember has already borrowed this book. Cannot borrow again.\n";
            return;
        }
    }

    // Create new borrow record
    BorrowRecord newRecord;
    newRecord.recordID = generateRecordID(records);
    newRecord.memberID = memberID;
    newRecord.bookID = bookID;
    newRecord.borrowDate = getCurrentDate();
    newRecord.dueDate = calculateDueDate(LOAN_PERIOD_DAYS);
    newRecord.returnDate = "";
    newRecord.status = "Borrowed";
    newRecord.renewCount = 0;

    // Display confirmation
    cout << "\n=============================================\n";
    cout << "           BORROW CONFIRMATION\n";
    cout << "=============================================\n";
    cout << "Member ID   : " << newRecord.memberID << endl;
    cout << "Member Name : " << getMemberName(memberID) << endl;
    cout << "Book ID     : " << newRecord.bookID << endl;
    cout << "Book Title  : " << getBookTitle(bookID) << endl;
    cout << "Borrow Date : " << newRecord.borrowDate << endl;
    cout << "Due Date    : " << newRecord.dueDate << endl;
    cout << "=============================================\n";

    string confirm;
    cout << "\nConfirm borrow? (y/n): ";
    getline(cin, confirm);

    if (confirm == "y" || confirm == "Y") {
        // Save the record
        records.push_back(newRecord);
        saveBorrowRecords(records);

        // Update book availability
        for (Book& book : books) {
            if (book.bookID == bookID) {
                book.availableCopies--;
                break;
            }
        }
        saveBooksToFile(books);

        cout << "\n=============================================\n";
        cout << "         BOOK BORROWED SUCCESSFULLY!\n";
        cout << "=============================================\n";
        cout << "Record ID   : " << newRecord.recordID << endl;
        cout << "Due Date    : " << newRecord.dueDate << endl;
        cout << "Please remind member to return on time.\n";
        cout << "=============================================\n";
    }
    else {
        cout << "\nBorrow operation cancelled.\n";
    }
}

void adminReturnBook() {
    clearScreen();
    cout << "\n=============================================\n";
    cout << "          ADMIN - PROCESS BOOK RETURN\n";
    cout << "=============================================\n";

    vector<BorrowRecord> records;
    loadBorrowRecords(records);

    // Find all active borrow records (not returned)
    vector<BorrowRecord> activeRecords;
    for (const BorrowRecord& record : records) {
        if (record.status == "Borrowed" || record.status == "Overdue" || record.status == "Renewed") {
            activeRecords.push_back(record);
        }
    }

    if (activeRecords.empty()) {
        cout << "\nNo books are currently borrowed.\n";
        return;
    }

    // Display active borrow records
    cout << "\n--- CURRENTLY BORROWED BOOKS ---\n";
    displayBorrowRecordTable(activeRecords);

    string recordID;
    bool found = false;

    do {
        cout << "\nEnter Record ID to return (0 to cancel): ";
        getline(cin, recordID);
        recordID = toUpperCase(recordID);

        if (recordID == "0") {
            cout << "\nReturn operation cancelled.\n";
            return;
        }

        for (const BorrowRecord& record : records) {
            if (record.recordID == recordID &&
                (record.status == "Borrowed" || record.status == "Overdue" || record.status == "Renewed")) {
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Record not found or already returned. Please enter a valid Record ID.\n";
        }
    } while (!found);

    // Process the return
    for (BorrowRecord& record : records) {
        if (record.recordID == recordID) {
            string returnDate = getCurrentDate();

            // Display return details
            cout << "\n=============================================\n";
            cout << "           RETURN DETAILS\n";
            cout << "=============================================\n";
            cout << "Book Title  : " << getBookTitle(record.bookID) << endl;
            cout << "Member Name : " << getMemberName(record.memberID) << endl;
            cout << "Borrow Date : " << record.borrowDate << endl;
            cout << "Due Date    : " << record.dueDate << endl;
            cout << "Return Date : " << returnDate << endl;

            // Check if overdue (just display warning, fine handled by Module 4)
            if (daysBetweenDates(record.dueDate, returnDate) > 0) {
                cout << "\n*** BOOK IS OVERDUE ***\n";
                cout << "Please refer to Module 4 for fine calculation.\n";
            }
            else {
                cout << "\nBook returned on time.\n";
            }
            cout << "=============================================\n";

            string confirm;
            cout << "\nConfirm return? (y/n): ";
            getline(cin, confirm);

            if (confirm == "y" || confirm == "Y") {
                // Update record
                record.returnDate = returnDate;
                record.status = "Returned";

                saveBorrowRecords(records);

                // Update book availability (increase available copies)
                for (Book& book : books) {
                    if (book.bookID == record.bookID) {
                        book.availableCopies++;
                        break;
                    }
                }
                saveBooksToFile(books);

                cout << "\n=============================================\n";
                cout << "         BOOK RETURNED SUCCESSFULLY!\n";
                cout << "=============================================\n";
                cout << "Record ID   : " << record.recordID << endl;
                cout << "Return Date : " << returnDate << endl;
                cout << "=============================================\n";
            }
            else {
                cout << "\nReturn operation cancelled.\n";
            }
            return;
        }
    }
}

void adminRenewBook() {
    clearScreen();
    cout << "\n=============================================\n";
    cout << "          ADMIN - PROCESS BOOK RENEWAL\n";
    cout << "=============================================\n";

    vector<BorrowRecord> records;
    loadBorrowRecords(records);

    // Find renewable records (borrowed status, not maxed out on renewals)
    vector<BorrowRecord> renewableRecords;
    for (const BorrowRecord& record : records) {
        if ((record.status == "Borrowed" || record.status == "Renewed") &&
            record.renewCount < MAX_RENEW_COUNT) {
            renewableRecords.push_back(record);
        }
    }

    if (renewableRecords.empty()) {
        cout << "\nNo books are eligible for renewal.\n";
        cout << "Books must be currently borrowed and not exceed maximum renewals.\n";
        return;
    }

    cout << "\n--- BOOKS ELIGIBLE FOR RENEWAL ---\n";
    displayBorrowRecordTable(renewableRecords);

    string recordID;
    bool found = false;

    do {
        cout << "\nEnter Record ID to renew (0 to cancel): ";
        getline(cin, recordID);
        recordID = toUpperCase(recordID);

        if (recordID == "0") {
            cout << "\nRenewal operation cancelled.\n";
            return;
        }

        for (const BorrowRecord& record : records) {
            if (record.recordID == recordID &&
                (record.status == "Borrowed" || record.status == "Renewed")) {
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Record not found or not eligible for renewal.\n";
        }
    } while (!found);

    // Process the renewal
    for (BorrowRecord& record : records) {
        if (record.recordID == recordID) {
            // Check renewal limit
            if (record.renewCount >= MAX_RENEW_COUNT) {
                cout << "\nMaximum renewals (" << MAX_RENEW_COUNT << ") reached.\n";
                return;
            }

            string newDueDate = calculateDueDate(LOAN_PERIOD_DAYS);

            cout << "\n=============================================\n";
            cout << "           RENEW CONFIRMATION\n";
            cout << "=============================================\n";
            cout << "Book Title  : " << getBookTitle(record.bookID) << endl;
            cout << "Member Name : " << getMemberName(record.memberID) << endl;
            cout << "Current Due : " << record.dueDate << endl;
            cout << "New Due Date: " << newDueDate << endl;
            cout << "Renewal #   : " << (record.renewCount + 1) << " of " << MAX_RENEW_COUNT << endl;
            cout << "=============================================\n";

            string confirm;
            cout << "\nConfirm renewal? (y/n): ";
            getline(cin, confirm);

            if (confirm == "y" || confirm == "Y") {
                // Update record
                record.dueDate = newDueDate;
                record.renewCount++;
                record.status = "Renewed";

                saveBorrowRecords(records);

                cout << "\n=============================================\n";
                cout << "         BOOK RENEWED SUCCESSFULLY!\n";
                cout << "=============================================\n";
                cout << "New Due Date: " << newDueDate << endl;
                cout << "Renewals Used : " << record.renewCount << " of " << MAX_RENEW_COUNT << endl;
                cout << "Renewals Remaining: " << (MAX_RENEW_COUNT - record.renewCount) << endl;
                cout << "=============================================\n";
            }
            else {
                cout << "\nRenewal operation cancelled.\n";
            }
            return;
        }
    }
}

void viewAllBorrowRecords() {
    clearScreen();
    cout << "\n=============================================\n";
    cout << "           ALL BORROW RECORDS\n";
    cout << "=============================================\n";

    vector<BorrowRecord> records;
    loadBorrowRecords(records);

    if (records.empty()) {
        cout << "\nNo borrow records found.\n";
        return;
    }

    // Calculate statistics
    int totalBorrowed = 0;
    int totalReturned = 0;
    int totalOverdue = 0;

    for (const BorrowRecord& record : records) {
        if (record.status == "Borrowed" || record.status == "Renewed" || record.status == "Overdue") {
            totalBorrowed++;
        }
        if (record.status == "Returned") {
            totalReturned++;
        }
        if (record.status == "Overdue") {
            totalOverdue++;
        }
    }

    // Display statistics
    cout << "\n--- STATISTICS ---\n";
    cout << "Total Records     : " << records.size() << endl;
    cout << "Currently Borrowed: " << totalBorrowed << endl;
    cout << "Returned          : " << totalReturned << endl;
    cout << "Overdue           : " << totalOverdue << endl;
    cout << "====================\n\n";

    // Display all records in a table
    cout << left
        << setw(10) << "Record ID"
        << setw(10) << "Member ID"
        << setw(10) << "Book ID"
        << setw(30) << "Book Title"
        << setw(12) << "Borrow Date"
        << setw(12) << "Due Date"
        << setw(12) << "Return Date"
        << setw(12) << "Status"
        << setw(10) << "Renewals" << endl;
    cout << string(120, '-') << endl;

    for (const BorrowRecord& record : records) {
        cout << left
            << setw(10) << record.recordID
            << setw(10) << record.memberID
            << setw(10) << record.bookID
            << setw(30) << getBookTitle(record.bookID)
            << setw(12) << record.borrowDate
            << setw(12) << record.dueDate
            << setw(12) << (record.returnDate.empty() ? "-" : record.returnDate)
            << setw(12) << record.status
            << setw(10) << record.renewCount << endl;
    }
    cout << string(120, '-') << endl;
}

void viewOverdueBooks() {
    clearScreen();
    cout << "\n=============================================\n";
    cout << "           OVERDUE BOOKS LIST\n";
    cout << "=============================================\n";

    vector<BorrowRecord> records;
    loadBorrowRecords(records);

    vector<BorrowRecord> overdueRecords;
    string currentDate = getCurrentDate();

    // Find all overdue records
    for (const BorrowRecord& record : records) {
        if ((record.status == "Borrowed" || record.status == "Renewed") &&
            daysBetweenDates(record.dueDate, currentDate) > 0) {
            overdueRecords.push_back(record);
        }
    }

    if (overdueRecords.empty()) {
        cout << "\nNo overdue books found.\n";
        return;
    }

    cout << "\nTotal overdue books: " << overdueRecords.size() << "\n\n";

    cout << left
        << setw(10) << "Record ID"
        << setw(10) << "Member ID"
        << setw(25) << "Member Name"
        << setw(10) << "Book ID"
        << setw(35) << "Book Title"
        << setw(12) << "Due Date"
        << setw(10) << "Days Late" << endl;
    cout << string(115, '-') << endl;

    for (const BorrowRecord& record : overdueRecords) {
        int daysLate = daysBetweenDates(record.dueDate, currentDate);

        cout << left
            << setw(10) << record.recordID
            << setw(10) << record.memberID
            << setw(25) << getMemberName(record.memberID)
            << setw(10) << record.bookID
            << setw(35) << getBookTitle(record.bookID)
            << setw(12) << record.dueDate
            << setw(10) << daysLate << endl;
    }
    cout << string(115, '-') << endl;

    cout << "\nNote: Fine calculation will be handled by Module 4 (Reporting & Fine Management).\n";
}

void memberBorrowMenu(const string& memberID) {
    int choice;

    do {
        clearScreen();
        cout << "\n=============================================\n";
        cout << "         MEMBER - MY BORROW MANAGEMENT\n";
        cout << "=============================================\n";
        cout << "1. Borrow Book\n";
        cout << "2. Return Book\n";
        cout << "3. Renew Book\n";
        cout << "4. View My Borrow History\n";
        cout << "5. View My Borrowed Books\n";
        cout << "6. Check Book Availability\n";
        cout << "0. Back\n";
        cout << "=============================================\n";

        cout << "Enter choice: ";
        choice = getValidatedChoice(0, 6);
        cin.ignore();

        switch (choice) {
        case 1:
            memberBorrowBook(memberID);
            pauseScreen();
            break;
        case 2:
            memberReturnBook(memberID);
            pauseScreen();
            break;
        case 3:
            memberRenewBook(memberID);
            pauseScreen();
            break;
        case 4:
            viewMyBorrowHistory(memberID);
            pauseScreen();
            break;
        case 5:
            viewMyBorrowedBooks(memberID);
            pauseScreen();
            break;
        case 6:
            checkAvailability();
            pauseScreen();
            break;
        case 0:
            return;
        default:
            cout << "\nInvalid choice!\n";
            pauseScreen();
        }
    } while (choice != 0);
}

void memberBorrowBook(const string& memberID) {
    clearScreen();
    cout << "\n=============================================\n";
    cout << "          MEMBER - BORROW BOOK\n";
    cout << "=============================================\n";

    // Check if member is active
    if (!isMemberActive(memberID)) {
        cout << "\nYour account is not active. Cannot borrow books.\n";
        cout << "Please contact the administrator.\n";
        return;
    }

    if (books.empty()) {
        cout << "\nNo books available in the system.\n";
        return;
    }

    vector<BorrowRecord> records;
    loadBorrowRecords(records);

    // Check for overdue books
    bool hasOverdue = false;
    for (const BorrowRecord& record : records) {
        if (record.memberID == memberID && record.status == "Overdue") {
            hasOverdue = true;
            break;
        }
    }

    if (hasOverdue) {
        cout << "\nYou have overdue books. Please return them before borrowing new books.\n";
        return;
    }

    // Display available books
    cout << "\n--- AVAILABLE BOOKS ---\n";
    cout << left << setw(10) << "Book ID"
        << setw(35) << "Title"
        << setw(20) << "Author"
        << setw(10) << "Available" << endl;
    cout << string(75, '-') << endl;

    bool hasAvailableBooks = false;
    for (const Book& book : books) {
        if (book.availableCopies > 0) {
            hasAvailableBooks = true;
            cout << left << setw(10) << book.bookID
                << setw(35) << book.bookTitle
                << setw(20) << book.author
                << setw(10) << book.availableCopies << endl;
        }
    }

    if (!hasAvailableBooks) {
        cout << "\nNo books are currently available.\n";
        return;
    }
    cout << string(75, '-') << endl;

    // Get book ID
    string bookID;
    bool bookFound = false;

    do {
        cout << "\nEnter Book ID to borrow (0 to cancel): ";
        getline(cin, bookID);
        bookID = toUpperCase(bookID);

        if (bookID == "0") {
            cout << "\nBorrow operation cancelled.\n";
            return;
        }

        for (const Book& book : books) {
            if (book.bookID == bookID) {
                bookFound = true;
                break;
            }
        }

        if (!bookFound) {
            cout << "Book not found. Please enter a valid Book ID.\n";
        }
    } while (!bookFound);

    // Check availability
    if (!isBookAvailable(bookID, 1)) {
        cout << "\nThis book is not available.\n";
        return;
    }

    // Check if already borrowed
    for (const BorrowRecord& record : records) {
        if (record.memberID == memberID &&
            record.bookID == bookID &&
            record.status != "Returned") {
            cout << "\nYou have already borrowed this book.\n";
            return;
        }
    }

    // Create borrow record
    BorrowRecord newRecord;
    newRecord.recordID = generateRecordID(records);
    newRecord.memberID = memberID;
    newRecord.bookID = bookID;
    newRecord.borrowDate = getCurrentDate();
    newRecord.dueDate = calculateDueDate(LOAN_PERIOD_DAYS);
    newRecord.returnDate = "";
    newRecord.status = "Borrowed";
    newRecord.renewCount = 0;

    // Display confirmation
    cout << "\n=============================================\n";
    cout << "           BORROW CONFIRMATION\n";
    cout << "=============================================\n";
    cout << "Book Title  : " << getBookTitle(bookID) << endl;
    cout << "Borrow Date : " << newRecord.borrowDate << endl;
    cout << "Due Date    : " << newRecord.dueDate << endl;
    cout << "=============================================\n";

    string confirm;
    cout << "\nConfirm borrow? (y/n): ";
    getline(cin, confirm);

    if (confirm == "y" || confirm == "Y") {
        // Save the record
        records.push_back(newRecord);
        saveBorrowRecords(records);

        // Update book availability
        for (Book& book : books) {
            if (book.bookID == bookID) {
                book.availableCopies--;
                break;
            }
        }
        saveBooksToFile(books);

        cout << "\n=============================================\n";
        cout << "         BOOK BORROWED SUCCESSFULLY!\n";
        cout << "=============================================\n";
        cout << "Due Date    : " << newRecord.dueDate << endl;
        cout << "Please return on time to avoid overdue status.\n";
        cout << "=============================================\n";
    }
    else {
        cout << "\nBorrow operation cancelled.\n";
    }
}

void memberReturnBook(const string& memberID) {
    clearScreen();
    cout << "\n=============================================\n";
    cout << "          MEMBER - RETURN BOOK\n";
    cout << "=============================================\n";

    vector<BorrowRecord> records;
    loadBorrowRecords(records);

    // Find the member's active borrow records
    vector<BorrowRecord> myBooks;
    for (const BorrowRecord& record : records) {
        if (record.memberID == memberID &&
            (record.status == "Borrowed" || record.status == "Overdue" || record.status == "Renewed")) {
            myBooks.push_back(record);
        }
    }

    if (myBooks.empty()) {
        cout << "\nYou have no books to return.\n";
        return;
    }

    cout << "\n--- YOUR BORROWED BOOKS ---\n";
    displayBorrowRecordTable(myBooks);

    string recordID;
    bool found = false;

    do {
        cout << "\nEnter Record ID to return (0 to cancel): ";
        getline(cin, recordID);
        recordID = toUpperCase(recordID);

        if (recordID == "0") {
            cout << "\nReturn operation cancelled.\n";
            return;
        }

        for (const BorrowRecord& record : records) {
            if (record.recordID == recordID && record.memberID == memberID &&
                (record.status == "Borrowed" || record.status == "Overdue" || record.status == "Renewed")) {
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Record not found or does not belong to you.\n";
        }
    } while (!found);

    // Process return
    for (BorrowRecord& record : records) {
        if (record.recordID == recordID) {
            string returnDate = getCurrentDate();

            cout << "\n=============================================\n";
            cout << "           RETURN DETAILS\n";
            cout << "=============================================\n";
            cout << "Book Title  : " << getBookTitle(record.bookID) << endl;
            cout << "Borrow Date : " << record.borrowDate << endl;
            cout << "Due Date    : " << record.dueDate << endl;
            cout << "Return Date : " << returnDate << endl;

            if (daysBetweenDates(record.dueDate, returnDate) > 0) {
                cout << "\n*** BOOK IS OVERDUE ***\n";
                cout << "Please contact admin for fine payment (Module 4).\n";
            }
            else {
                cout << "\nBook returned on time. Thank you!\n";
            }
            cout << "=============================================\n";

            string confirm;
            cout << "\nConfirm return? (y/n): ";
            getline(cin, confirm);

            if (confirm == "y" || confirm == "Y") {
                // Update record
                record.returnDate = returnDate;
                record.status = "Returned";

                saveBorrowRecords(records);

                // Update book availability
                for (Book& book : books) {
                    if (book.bookID == record.bookID) {
                        book.availableCopies++;
                        break;
                    }
                }
                saveBooksToFile(books);

                cout << "\n=============================================\n";
                cout << "         BOOK RETURNED SUCCESSFULLY!\n";
                cout << "=============================================\n";
                cout << "Thank you for returning the book.\n";
                cout << "=============================================\n";
            }
            else {
                cout << "\nReturn operation cancelled.\n";
            }
            return;
        }
    }
}

void memberRenewBook(const string& memberID) {
    clearScreen();
    cout << "\n=============================================\n";
    cout << "          MEMBER - RENEW BOOK\n";
    cout << "=============================================\n";

    vector<BorrowRecord> records;
    loadBorrowRecords(records);

    // Find member's renewable books
    vector<BorrowRecord> myRenewable;
    for (const BorrowRecord& record : records) {
        if (record.memberID == memberID &&
            (record.status == "Borrowed" || record.status == "Renewed") &&
            record.renewCount < MAX_RENEW_COUNT) {
            myRenewable.push_back(record);
        }
    }

    if (myRenewable.empty()) {
        cout << "\nNo books available for renewal.\n";
        cout << "Books must be currently borrowed and not exceed maximum renewals.\n";
        return;
    }

    cout << "\n--- BOOKS ELIGIBLE FOR RENEWAL ---\n";
    displayBorrowRecordTable(myRenewable);

    string recordID;
    bool found = false;

    do {
        cout << "\nEnter Record ID to renew (0 to cancel): ";
        getline(cin, recordID);
        recordID = toUpperCase(recordID);

        if (recordID == "0") {
            cout << "\nRenewal operation cancelled.\n";
            return;
        }

        for (const BorrowRecord& record : records) {
            if (record.recordID == recordID && record.memberID == memberID &&
                (record.status == "Borrowed" || record.status == "Renewed")) {
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Record not found or not eligible for renewal.\n";
        }
    } while (!found);

    // Process renewal
    for (BorrowRecord& record : records) {
        if (record.recordID == recordID) {
            string newDueDate = calculateDueDate(LOAN_PERIOD_DAYS);

            cout << "\n=============================================\n";
            cout << "           RENEW CONFIRMATION\n";
            cout << "=============================================\n";
            cout << "Book Title  : " << getBookTitle(record.bookID) << endl;
            cout << "Current Due : " << record.dueDate << endl;
            cout << "New Due Date: " << newDueDate << endl;
            cout << "Renewal #   : " << (record.renewCount + 1) << " of " << MAX_RENEW_COUNT << endl;
            cout << "=============================================\n";

            string confirm;
            cout << "\nConfirm renewal? (y/n): ";
            getline(cin, confirm);

            if (confirm == "y" || confirm == "Y") {
                record.dueDate = newDueDate;
                record.renewCount++;
                record.status = "Renewed";

                saveBorrowRecords(records);

                cout << "\n=============================================\n";
                cout << "         BOOK RENEWED SUCCESSFULLY!\n";
                cout << "=============================================\n";
                cout << "New Due Date: " << newDueDate << endl;
                cout << "Renewals Used : " << record.renewCount << " of " << MAX_RENEW_COUNT << endl;
                cout << "Renewals Remaining: " << (MAX_RENEW_COUNT - record.renewCount) << endl;
                cout << "=============================================\n";
            }
            else {
                cout << "\nRenewal operation cancelled.\n";
            }
            return;
        }
    }
}

void viewMyBorrowHistory(const string& memberID) {
    clearScreen();
    cout << "\n=============================================\n";
    cout << "           MY BORROW HISTORY\n";
    cout << "=============================================\n";

    vector<BorrowRecord> records;
    loadBorrowRecords(records);

    vector<BorrowRecord> myRecords;
    for (const BorrowRecord& record : records) {
        if (record.memberID == memberID) {
            myRecords.push_back(record);
        }
    }

    if (myRecords.empty()) {
        cout << "\nYou have no borrow history.\n";
        return;
    }

    cout << "\nTotal borrows: " << myRecords.size() << "\n\n";

    cout << left
        << setw(10) << "Record ID"
        << setw(10) << "Book ID"
        << setw(35) << "Book Title"
        << setw(12) << "Borrow Date"
        << setw(12) << "Due Date"
        << setw(12) << "Return Date"
        << setw(12) << "Status"
        << setw(10) << "Renewals" << endl;
    cout << string(115, '-') << endl;

    for (const BorrowRecord& record : myRecords) {
        cout << left
            << setw(10) << record.recordID
            << setw(10) << record.bookID
            << setw(35) << getBookTitle(record.bookID)
            << setw(12) << record.borrowDate
            << setw(12) << record.dueDate
            << setw(12) << (record.returnDate.empty() ? "-" : record.returnDate)
            << setw(12) << record.status
            << setw(10) << record.renewCount << endl;
    }
    cout << string(105, '-') << endl;
}

void viewMyBorrowedBooks(const string& memberID) {
    clearScreen();
    cout << "\n=============================================\n";
    cout << "           MY BORROWED BOOKS\n";
    cout << "=============================================\n";

    vector<BorrowRecord> records;
    loadBorrowRecords(records);

    vector<BorrowRecord> myBooks;
    for (const BorrowRecord& record : records) {
        if (record.memberID == memberID &&
            (record.status == "Borrowed" || record.status == "Overdue" || record.status == "Renewed")) {
            myBooks.push_back(record);
        }
    }

    if (myBooks.empty()) {
        cout << "\nYou currently have no borrowed books.\n";
        return;
    }

    cout << "\nTotal borrowed: " << myBooks.size() << "\n\n";

    cout << left
        << setw(10) << "Record ID"
        << setw(10) << "Book ID"
        << setw(35) << "Book Title"
        << setw(12) << "Borrow Date"
        << setw(12) << "Due Date"
        << setw(12) << "Status"
        << setw(10) << "Renewals" << endl;
    cout << string(105, '-') << endl;

    for (const BorrowRecord& record : myBooks) {
        cout << left
            << setw(10) << record.recordID
            << setw(10) << record.bookID
            << setw(35) << getBookTitle(record.bookID)
            << setw(12) << record.borrowDate
            << setw(12) << record.dueDate
            << setw(12) << record.status
            << setw(10) << record.renewCount << endl;
    }
    cout << string(105, '-') << endl;
}

void checkAvailability() {
    clearScreen();
    cout << "\n=============================================\n";
    cout << "           CHECK AVAILABILITY\n";
    cout << "=============================================\n";

    if (books.empty()) {
        cout << "\nNo books in the system.\n";
        return;
    }

    cout << "\n--- BOOK AVAILABILITY ---\n";
    cout << left
        << setw(10) << "Book ID"
        << setw(35) << "Title"
        << setw(20) << "Author"
        << setw(10) << "Total"
        << setw(12) << "Available"
        << setw(10) << "Status" << endl;
    cout << string(100, '-') << endl;

    for (const Book& book : books) {
        string status;
        if (book.availableCopies > 0) {
            status = "Available";
        }
        else if (book.quantity > 0) {
            status = "All Borrowed";
        }
        else {
            status = "Out of Stock";
        }

        cout << left
            << setw(10) << book.bookID
            << setw(35) << book.bookTitle
            << setw(20) << book.author
            << setw(10) << book.quantity
            << setw(12) << book.availableCopies
            << setw(10) << status << endl;
    }
    cout << string(100, '-') << endl;

    // Search for specific book
    cout << "\nDo you want to search for a specific book? (y/n): ";
    string search;
    getline(cin, search);

    if (search == "y" || search == "Y") {
        string searchTerm;
        cout << "Enter book title or ID: ";
        getline(cin, searchTerm);

        string searchLower = searchTerm;
        transform(searchLower.begin(), searchLower.end(), searchLower.begin(), ::tolower);

        bool found = false;
        cout << "\n--- SEARCH RESULTS ---\n";
        cout << left
            << setw(10) << "Book ID"
            << setw(35) << "Title"
            << setw(20) << "Author"
            << setw(10) << "Available" << endl;
        cout << string(75, '-') << endl;

        for (const Book& book : books) {
            string titleLower = book.bookTitle;
            transform(titleLower.begin(), titleLower.end(), titleLower.begin(), ::tolower);

            string idLower = book.bookID;
            transform(idLower.begin(), idLower.end(), idLower.begin(), ::tolower);

            if (titleLower.find(searchLower) != string::npos ||
                idLower.find(searchLower) != string::npos) {
                found = true;
                cout << left
                    << setw(10) << book.bookID
                    << setw(35) << book.bookTitle
                    << setw(20) << book.author
                    << setw(10) << book.availableCopies << endl;
            }
        }

        if (!found) {
            cout << "\nNo books found matching '" << searchTerm << "'\n";
        }
        cout << string(75, '-') << endl;
    }
}

void displayBorrowRecordTable(const vector<BorrowRecord>& records) {
    if (records.empty()) {
        cout << "No records to display.\n";
        return;
    }

    cout << left
        << setw(10) << "Record ID"
        << setw(10) << "Member ID"
        << setw(10) << "Book ID"
        << setw(30) << "Book Title"
        << setw(12) << "Due Date"
        << setw(10) << "Status"
        << setw(10) << "Renewals" << endl;
    cout << string(95, '-') << endl;

    for (const BorrowRecord& record : records) {
        cout << left
            << setw(10) << record.recordID
            << setw(10) << record.memberID
            << setw(10) << record.bookID
            << setw(30) << getBookTitle(record.bookID)
            << setw(12) << record.dueDate
            << setw(10) << record.status
            << setw(10) << record.renewCount << endl;
    }
    cout << string(95, '-') << endl;
}

void loadBorrowRecords(vector<BorrowRecord>& records) {
    records.clear();
    ifstream file(BORROW_FILE);

    if (!file.is_open()) {
        // Create empty file if not exists
        ofstream newFile(BORROW_FILE);
        newFile << "RecordID|MemberID|BookID|BorrowDate|DueDate|ReturnDate|Status|RenewCount" << endl;
        newFile.close();
        return;
    }

    string line;
    getline(file, line); // Skip header

    while (getline(file, line)) {
        if (line.empty()) continue;

        BorrowRecord record;
        stringstream ss(line);

        getline(ss, record.recordID, '|');
        getline(ss, record.memberID, '|');
        getline(ss, record.bookID, '|');
        getline(ss, record.borrowDate, '|');
        getline(ss, record.dueDate, '|');
        getline(ss, record.returnDate, '|');
        getline(ss, record.status, '|');

        string renewStr;
        getline(ss, renewStr);
        record.renewCount = safeStoi(renewStr);

        records.push_back(record);
    }

    file.close();
}

void saveBorrowRecords(const vector<BorrowRecord>& records) {
    ofstream file(BORROW_FILE);

    if (!file.is_open()) {
        cout << "Error: Unable to save borrow records.\n";
        return;
    }

    file << "RecordID|MemberID|BookID|BorrowDate|DueDate|ReturnDate|Status|RenewCount" << endl;

    for (const BorrowRecord& record : records) {
        file << record.recordID << "|"
            << record.memberID << "|"
            << record.bookID << "|"
            << record.borrowDate << "|"
            << record.dueDate << "|"
            << record.returnDate << "|"
            << record.status << "|"
            << record.renewCount << endl;
    }

    file.close();
}

//Helper Functions
string generateRecordID(const vector<BorrowRecord>& records) {
    int highestID = 0;

    for (const BorrowRecord& record : records) {
        if (record.recordID.length() > 1 && record.recordID[0] == 'R') {
            try {
                int currentID = stoi(record.recordID.substr(1));
                if (currentID > highestID) {
                    highestID = currentID;
                }
            }
            catch (...) {
                // Ignore invalid IDs
            }
        }
    }

    highestID++;

    string recordID = "R";
    if (highestID < 10) {
        recordID += "00" + to_string(highestID);
    }
    else if (highestID < 100) {
        recordID += "0" + to_string(highestID);
    }
    else {
        recordID += to_string(highestID);
    }
    return recordID;
}

string getCurrentDate() {
    time_t now = time(nullptr);
    tm localTime;

    localtime_s(&localTime, &now);

    char buffer[11];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", &localTime);
    return string(buffer);
}

string calculateDueDate(int daysToAdd) {
    time_t now = time(nullptr);
    tm localTime;

    localtime_s(&localTime, &now);

    localTime.tm_mday += daysToAdd;
    mktime(&localTime);

    char buffer[11];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", &localTime);
    return string(buffer);
}

int daysBetweenDates(const string& date1, const string& date2) {
    int year1 = stoi(date1.substr(0, 4));
    int month1 = stoi(date1.substr(5, 2));
    int day1 = stoi(date1.substr(8, 2));

    int year2 = stoi(date2.substr(0, 4));
    int month2 = stoi(date2.substr(5, 2));
    int day2 = stoi(date2.substr(8, 2));

    tm tm1 = {};
    tm1.tm_year = year1 - 1900;
    tm1.tm_mon = month1 - 1;
    tm1.tm_mday = day1;

    tm tm2 = {};
    tm2.tm_year = year2 - 1900;
    tm2.tm_mon = month2 - 1;
    tm2.tm_mday = day2;

    time_t time1 = mktime(&tm1);
    time_t time2 = mktime(&tm2);

    double diff = difftime(time2, time1) / (60 * 60 * 24);
    return static_cast<int>(diff);
}

bool isMemberActive(const string& memberID) {
    for (const Member& member : members) {
        if (member.memberID == memberID) {
            return (member.membershipStatus == "Active");
        }
    }
    return false;
}

bool isBookAvailable(const string& bookID, int quantityNeeded) {
    for (const Book& book : books) {
        if (book.bookID == bookID) {
            return (book.availableCopies >= quantityNeeded);
        }
    }
    return false;
}

string getMemberName(const string& memberID) {
    for (const Member& member : members) {
        if (member.memberID == memberID) {
            return member.memberName;
        }
    }
    return "Unknown Member";
}

string getBookTitle(const string& bookID) {
    for (const Book& book : books) {
        if (book.bookID == bookID) {
            return book.bookTitle;
        }
    }
    return "Unknown Book";
}

void updateOverdueStatus() {
    vector<BorrowRecord> records;
    loadBorrowRecords(records);

    string currentDate = getCurrentDate();
    bool updated = false;

    for (BorrowRecord& record : records) {
        if ((record.status == "Borrowed" || record.status == "Renewed") &&
            daysBetweenDates(record.dueDate, currentDate) > 0) {
            record.status = "Overdue";
            updated = true;
        }
    }

    if (updated) {
        saveBorrowRecords(records);
    }
}

void initBorrowReturn() {
    vector<BorrowRecord> temp;
    loadBorrowRecords(temp);
    updateOverdueStatus();
}

string toUpperCase(string text) {
    for (char& c : text)
    {
        c = toupper(c);
    }
    return text;
}

int safeStoi(const string& str) {
    try {
        size_t pos;
        int result = stoi(str, &pos);
        if (pos != str.length()) {
            return -1;
        }
        return result;
    }
    catch (...) {
        return -1;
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

        int tempChoice = safeStoi(input);
        if (tempChoice == -1) {
            cout << "Please enter a valid number!" << endl;
            continue;
        }

        choice = tempChoice;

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

void pauseScreen() {
    cout << "\nPlease press \"Enter\" key back to Continue.....";
    cin.ignore();
}

//book management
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
                // Use safe conversion
                book.quantity = safeStoiFromFile(qtyStr, 0);
                book.availableCopies = safeStoiFromFile(availStr, 0);

                if (book.quantity > 0) {
                    books.push_back(book);
                    bookCount++;
                }
                else {
                    cout << "Warning: Skipping book with invalid quantity: " << book.bookID << endl;
                }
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

int safeStoiFromFile(const string& str, int defaultValue) {
    if (str.empty()) {
        return defaultValue;
    }

    // Check if all characters are digits
    for (char c : str) {
        if (!isdigit(c)) {
            return defaultValue;
        }
    }

    try {
        size_t pos;
        int result = stoi(str, &pos);
        if (pos != str.length()) {
            return defaultValue;
        }
        return result;
    }
    catch (...) {
        return defaultValue;
    }
}

//member management
void adminMenu(){
    int choice;
    while (true)
    {
        clearScreen();

        cout << "\n=============================================\n";
        cout << "                 ADMIN MENU\n";
        cout << "=============================================\n";
        cout << "1. Member Management\n";
        cout << "2. Book Management\n";
        cout << "3. Borrowing & Returning Management\n";
        cout << "4. Reporting & Fine Management\n";
        cout << "0. Logout\n";
        cout << "=============================================\n";

        cout << "Enter choice: ";
        choice = getValidatedChoice(0,4);

        switch (choice) {
        case 1:
            //memberManagement();
            break;

        case 2:
            cout << "\nBook Management coming soon...\n";
            pauseScreen();
            break;

        case 3:
            adminBorrowMenu();
            pauseScreen();
            break;

        case 4:
            cout << "\nReporting & Fine Management coming soon...\n";
            pauseScreen();
            break;

        case 0:
            cout << "\nLogging out...\n";
            return;

        default:
            cout << "\nInvalid choice. Please enter 1-5.\n";
            pauseScreen();
        }
    }
}

void memberMenu(const string& memberID) {
    int choice;

    while (true)
    {
        clearScreen();

        cout << "\n=============================================\n";
        cout << "                MEMBER MENU\n";
        cout << "=============================================\n";
        cout << "1. My Profile\n";
        cout << "2. Book Management\n";
        cout << "3. Borrowing & Returning\n";
        cout << "4. Reporting & Fine Management\n";
        cout << "0. Logout\n";
        cout << "=============================================\n";

        cout << "Enter choice: ";
        choice = getValidatedChoice(0,4);

        //switch (choice) {
        //case 1:

        //    cout << "\n=============================================\n";
        //    cout << "                 MY PROFILE\n";
        //    cout << "=============================================\n";
        //    cout << "1. View Profile\n";
        //    cout << "2. Edit Profile\n";
        //    cout << "3. Back\n";
        //    cout << "=============================================\n";
        //    cout << "Enter choice: ";

        //    int profileChoice;
        //    profileChoice = getIntInput();

        //    if (profileChoice == 1) {
        //        viewProfile(memberID);
        //        pauseScreen();
        //    }
        //    else if (profileChoice == 2) {
        //        editProfile(memberID);
        //    }
        //    else if (profileChoice != 3) {
        //        cout << "\nInvalid choice.\n";
        //        pauseScreen();
        //    }
        //    break;

        //case 2:
        //    cout << "\nBook Management coming soon...\n";
        //    pauseScreen();
        //    break;

        //case 3:
        //    cout << "\nBorrowing & Returning coming soon...\n";
        //    pauseScreen();
        //    break;

        //case 4:
        //    cout << "\nReporting & Fine Management coming soon...\n";
        //    pauseScreen();
        //    break;

        //case 0:
        //    cout << "\nLogging out...\n";
        //    return;

        //default:
        //    cout << "\nInvalid choice. Please enter 1-5.\n";
        //    pauseScreen();
        //}
    }
}

void loadMembers(){
    ifstream file("members.txt");

    if (!file)
    {
        cout << "Cannot open members.txt!" << endl;
        system("pause");
        return;
    }

    members.clear();

    string line;

    while (getline(file, line))
    {
        if (line.empty())
            continue;

        Member member;
        stringstream ss(line);

        getline(ss, member.memberID, '|');
        getline(ss, member.memberName, '|');
        getline(ss, member.phoneNum, '|');
        getline(ss, member.email, '|');
        getline(ss, member.membershipType, '|');
        getline(ss, member.membershipStatus);

        members.push_back(member);
    }

    file.close();

    cout << "Loaded " << members.size() << " member(s)." << endl;
}

//login module
bool login(string& loggedInRole, string& loggedInMemberID)
{
    string username;
    string password;

    cout << "Welcome to the Smart Library Management System!\n";
    cout << "Please log in to continue.\n\n";

    cout << "Username: ";
    cin >> username;

    cout << "Password: ";
    cin >> password;

    ifstream file("users.txt");

    if (!file)
    {
        cout << "\nError: Unable to open users.txt\n";
        return false;
    }

    string line;

    while (getline(file, line)) {
        if (line.empty())
        {
            continue;
        }

        string storedUsername;
        string storedPassword;
        string storedRole;
        string storedMemberID;

        stringstream ss(line);

        getline(ss, storedUsername, '|');
        getline(ss, storedPassword, '|');
        getline(ss, storedRole, '|');
        getline(ss, storedMemberID);

        // Check login
        if (username == storedUsername && password == storedPassword)
        {
            loggedInRole = storedRole;
            loggedInMemberID = toUpperCase(storedMemberID);

            file.close();

            cout << "\nLogin successful!\n";
            cout << "Welcome " << username << "!\n";

            pauseScreen();

            return true;
        }
    }

    file.close();

    cout << "\nInvalid username or password.\n";
    cout << "Please check your credentials again.\n\n";
    return false;
}
