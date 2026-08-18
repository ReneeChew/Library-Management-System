#include <iostream>
#include <vector>
#include <iomanip>
#include <string>
#include <fstream>
#include <ctime>
#include <algorithm>
#include <numeric>

using namespace std;

struct Book {
	string bookID;
	string title;
	string author;
	string isbn;
	string category;
	int quantity;
	int availableCopies;
};

struct Member {
	string memberId;
	string memberName;
	string gender;
	string phoneNum;
	string email;
	string membershipType;
	string membershipStatus;
};

struct BorrowRecord {
	string memberID;
	string bookID;
	string borrowDate;
	string dueDate;
	string returnDate;
	string status;
	double fineAmount;
	string paymentStatus;
};

void clearScreen() {
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif
}

vector<Book> books;
vector<Member> members;
vector<BorrowRecord> borrowRecords;

void pauseScreen() {
	cout << "\nPress Enter to continue...";
	cin.ignore();
	cin.get();
}


void calculateOverdueFine();
void payFine();

void displayBorrowingReport();
void displayPopularBooksReport();
void displayLibraryStatistics();

double calculateFineAmount(const string& dueDate, const string& returnDate);
int daysBetweenDates(const string& date1, const string& date2);
bool isValidDate(const string& date);
void loadBorrowRecords();
void saveBorrowRecords();
string getCurrentDate();

void reportingAndFineMenu();

string getCurrentDate() {
	time_t now = time(0);
    char dateStr[11];
    
#ifdef _WIN32
    // Windows - use localtime_s
    struct tm localTime;
    localtime_s(&localTime, &now);
    strftime(dateStr, sizeof(dateStr), "%Y-%m-%d", &localTime);
#else
    // Linux/Mac - use localtime_r
    struct tm localTime;
    localtime_r(&now, &localTime);
    strftime(dateStr, sizeof(dateStr), "%Y-%m-%d", &localTime);
#endif
    
    return string(dateStr);
}

int daysBetweenDates(const string& date1, const string& date2) {
	int year1 = stoi(date1.substr(0, 4));
	int month1 = stoi(date1.substr(5, 2));
	int day1 = stoi(date1.substr(8, 2));

	int year2 = stoi(date2.substr(0, 4));
	int month2 = stoi(date2.substr(5, 2));
	int day2 = stoi(date2.substr(8, 2));

	tm tm1 = {};
	tm tm2 = {};

	tm1.tm_year = year1 - 1900;
	tm1.tm_mon = month1 - 1;
	tm1.tm_mday = day1;
	tm1.tm_isdst = -1;

	tm2.tm_year = year2 - 1900;
	tm2.tm_mon = month2 - 1;
	tm2.tm_mday = day2;
	tm2.tm_isdst = -1;

	time_t time1 = mktime(&tm1);
	time_t time2 = mktime(&tm2);

	double diffSeconds = difftime(time2, time1);
	int diffDays = static_cast<int>(diffSeconds / (60 * 60 * 24));

	return diffDays;
}


double calculateFineAmount(const string& dueDate, const string& returnDate) {
	const double FINE_RATE_PER_DAY = 1.00;
	int overdueDays = daysBetweenDates(dueDate, returnDate);

	if (overdueDays <= 0) {
		return 0.0;
	}
	return overdueDays * FINE_RATE_PER_DAY;
}

bool isValidDate(const string& date) {
	if (date.length() != 10) return false;
	if (date[4] != '-' || date[7] != '-') return false;

	for (int i = 0; i < 10; i++) {
		if (i != 4 && i != 7 && !isdigit(date[i])) {
			return false;
		}
	}
	int year = stoi(date.substr(0, 4));
	int month = stoi(date.substr(5, 2));
	int day = stoi(date.substr(8, 2));

	if (year < 2000 || year > 2100) return false;
	if (month < 1 || month > 12) return false;
	if (day < 1 || day > 31) return false;

	return true;
}

void loadBorrowRecords() {
	ifstream file("borrow_records.txt");  //borrow records.txt
	if (!file.is_open()) {
		cout << "[INFO] No existing borrow records found. Starting fresh." << endl;
		return;
	}

	BorrowRecord record;
	while (file >> record.memberID) {
		file >> record.bookID;
		file >> record.borrowDate;
		file >> record.dueDate;
		file >> record.returnDate;
		file >> record.status;
		file >> record.fineAmount;
		file >> record.paymentStatus;
		borrowRecords.push_back(record);
	}
	file.close();
}

void saveBorrowRecords() {
	ofstream file("borrow_records.txt");
	if (!file.is_open()) {
		cout << "[ERROR] Unable to save borrow records." << endl;
		return;
	}

	for (const auto& record : borrowRecords) {
		file << record.memberID << endl;
		file << record.bookID << endl;
		file << record.borrowDate << endl;
		file << record.dueDate << endl;
		file << record.returnDate << endl;
		file << record.status << endl;
		file << record.fineAmount << endl;
		file << record.paymentStatus << endl;
	}
	file.close();
}

void calculateOverdueFine() {
	clearScreen();
	cout << "\n===========================================" << endl;
	cout << "         CALCULATE OVERDUE FINE" << endl;
	cout << "===========================================" << endl;

	string memberID, bookID;

	cout << "Enter Member ID (or '0' to exit): ";
	cin >> memberID;
	if (memberID == "0") {
		cout << "\n[INFO] Operation cancelled." << endl;
		pauseScreen();
		return;
	}

	cout << "Enter Book ID (or '0' to exit): ";
	cin >> bookID;
	if (bookID == "0") {
		cout << "\n[INFO] Operation cancelled." << endl;
		pauseScreen();
		return;
	}

	bool found = false;
	string today = getCurrentDate();

	for (size_t i = 0; i < borrowRecords.size(); i++) {
		if (borrowRecords[i].memberID == memberID &&
			borrowRecords[i].bookID == bookID &&
			(borrowRecords[i].status == "Borrowed" || borrowRecords[i].status == "Overdue")) {

			found = true;

			if (borrowRecords[i].status == "Overdue") {
				cout << "\n-------------------------------------------" << endl;
				cout << "        OVERDUE FINE DETAILS" << endl;
				cout << "-------------------------------------------" << endl;
				cout << "Member ID      : " << memberID << endl;
				cout << "Book ID        : " << bookID << endl;
				cout << "Due Date       : " << borrowRecords[i].dueDate << endl;
				cout << "Today's Date   : " << today << endl;
				cout << "Days Overdue   : " << daysBetweenDates(borrowRecords[i].dueDate, today) << " days" << endl;
				cout << "Fine Amount    : RM " << fixed << setprecision(2) << borrowRecords[i].fineAmount << endl;
				cout << "Status         : OVERDUE (" << borrowRecords[i].paymentStatus << ")" << endl;
				cout << "-------------------------------------------" << endl;
				break;
			}

			// 如果是 Borrowed 状态，计算罚款
			double fine = calculateFineAmount(borrowRecords[i].dueDate, today);

			if (fine > 0) {
				borrowRecords[i].fineAmount = fine;
				borrowRecords[i].status = "Overdue";
				borrowRecords[i].paymentStatus = "Unpaid";

				cout << "\n-------------------------------------------" << endl;
				cout << "        OVERDUE FINE CALCULATED" << endl;
				cout << "-------------------------------------------" << endl;
				cout << "Member ID      : " << memberID << endl;
				cout << "Book ID        : " << bookID << endl;
				cout << "Due Date       : " << borrowRecords[i].dueDate << endl;
				cout << "Today's Date   : " << today << endl;
				cout << "Days Overdue   : " << daysBetweenDates(borrowRecords[i].dueDate, today) << " days" << endl;
				cout << "Fine Amount    : RM " << fixed << setprecision(2) << fine << endl;
				cout << "Status         : OVERDUE (Unpaid)" << endl;
				cout << "-------------------------------------------" << endl;
			}
			else {
				cout << "\n[INFO] This book is not overdue yet." << endl;
				cout << "Due Date: " << borrowRecords[i].dueDate << endl;
				cout << "Fine Amount: RM0.00" << endl;
			}
			saveBorrowRecords();
			break;
		}
	}
	if (!found) {
		cout << "\n[ERROR] No active borrowing record found for Member ID: " << memberID << " and Book ID: " << bookID << endl;
	}
	pauseScreen();
}

void payFine() {
	clearScreen();
	cout << "\n===========================================" << endl;
	cout << "            PAY OVERDUE FINE" << endl;
	cout << "===========================================" << endl;

	string memberID;
	cout << "Enter Member ID(or '0' to exit): ";
	cin >> memberID;
	if (memberID == "0") {
		cout << "\n[INFO] Operation cancelled." << endl;
		pauseScreen();
		return;
	}

	double totalFine = 0.0;
	bool hasUnpaid = false;

	cout << "\n-------------------------------------------" << endl;
	cout << "    OUTSTANDING FINES FOR MEMBER: " << memberID << endl;
	cout << "-------------------------------------------" << endl;
	cout << left << setw(12) << "Book ID"
		<< setw(15) << "Due Date"
		<< setw(12) << "Fine (RM)" << endl;
	cout << "-------------------------------------------" << endl;

	for (size_t i = 0; i < borrowRecords.size(); i++) {
		if (borrowRecords[i].memberID == memberID &&
			borrowRecords[i].paymentStatus == "Unpaid" &&
			borrowRecords[i].fineAmount > 0) {

			hasUnpaid = true;
			totalFine += borrowRecords[i].fineAmount;

			cout << left << setw(12) << borrowRecords[i].bookID
				<< setw(15) << borrowRecords[i].dueDate
				<< setw(12) << fixed << setprecision(2) << borrowRecords[i].fineAmount << endl;
		}
	}

	cout << "-------------------------------------------" << endl;
	cout << "TOTAL OUTSTANDING FINE: RM " << fixed << setprecision(2) << totalFine << endl;
	cout << "-------------------------------------------" << endl;

	if (!hasUnpaid) {
		cout << "\n[INFO} No outstanding fines for this member." << endl;
		return;
	}

	double paymentAmount;
	cout << "\nEnter payment amount (RM): ";
	cin >> paymentAmount;

	if (paymentAmount <= 0) {
		cout << "[ERROR] Invalid payment amount. Amount must be greater than 0." << endl;
		return;
	}

	if (paymentAmount > totalFine) {
		cout << "[ERROR] Payment amount exceeds total fine. Please enter RM "
			<< fixed << setprecision(2) << totalFine << " or less." << endl;
		return;
	}

	double remaining = paymentAmount;
	for (size_t i = 0; i < borrowRecords.size() && remaining > 0; i++) {
		if (borrowRecords[i].memberID == memberID &&
			borrowRecords[i].paymentStatus == "Unpaid" &&
			borrowRecords[i].fineAmount > 0) {
			if (remaining >= borrowRecords[i].fineAmount) {
				remaining -= borrowRecords[i].fineAmount;
				borrowRecords[i].paymentStatus = "Paid";
			}
			else {
				borrowRecords[i].fineAmount -= remaining;
				remaining = 0;
			}
		}
	}

	double remainingFine = 0.0;
	for (const auto& record : borrowRecords) {
		if (record.memberID == memberID &&
			record.paymentStatus == "Unpaid" &&
			record.fineAmount > 0) {
			remainingFine += record.fineAmount;
		}
	}


	cout << "\n-------------------------------------------" << endl;
	cout << "        PAYMENT SUCCESSFUL!" << endl;
	cout << "-------------------------------------------" << endl;
	cout << "Member ID      : " << memberID << endl;
	cout << "Payment Amount : RM " << fixed << setprecision(2) << paymentAmount << endl;
	if (remainingFine > 0) {
		cout << "Remaining Fine : RM " << fixed << setprecision(2) << remainingFine << endl;
		cout << "Status         : Partial payment - " << remainingFine << " remaining" << endl;
	}
	else {
		cout << "Status         : All fines cleared!" << endl;
	}
	cout << "-------------------------------------------" << endl;

	saveBorrowRecords();
	pauseScreen();
}

void displayBorrowingReport() {
	clearScreen();
	cout << "\n===========================================" << endl;
	cout << "         BORROWING REPORT" << endl;
	cout << "===========================================" << endl;

	int activeCount = 0;
	int overdueCount = 0;
	int returnedCount = 0;

	cout << "\n[ACTIVE BORROWINGS]" << endl;
	cout << "-------------------------------------------" << endl;
	cout << left << setw(12) << "Member ID"
		<< setw(12) << "Book ID"
		<< setw(14) << "Borrow Date"
		<< setw(14) << "Due Date"
		<< setw(10) << "Status" << endl;
	cout << "-------------------------------------------" << endl;

	for (const auto& record : borrowRecords) {
		if (record.status == "Borrowed" || record.status == "Overdue") {
			activeCount++;
			if (record.status == "Overdue")overdueCount++;

			cout << left << setw(12) << record.memberID
				<< setw(12) << record.bookID
				<< setw(14) << record.borrowDate
				<< setw(14) << record.dueDate
				<< setw(10) << record.status << endl;
		}
	}
	if (activeCount == 0) {
		cout << "No active borrowings." << endl;
	}
	cout << "\n[RETURNED ITEMS]" << endl;
	cout << "-------------------------------------------" << endl;
	cout << left << setw(12) << "Member ID"
		<< setw(12) << "Book ID"
		<< setw(14) << "Borrow Date"
		<< setw(14) << "Return Date"
		<< setw(10) << "Fine (RM)" << endl;
	cout << "-------------------------------------------" << endl;

	for (const auto& record : borrowRecords) {
		if (record.status == "Returned") {
			returnedCount++;
			cout << left << setw(12) << record.memberID
				<< setw(12) << record.bookID
				<< setw(14) << record.borrowDate
				<< setw(14) << record.returnDate
				<< setw(10) << fixed << setprecision(2) << record.fineAmount << endl;
		}
	}

	if (returnedCount == 0) {
		cout << "No returned items." << endl;
	}

	cout << "\n-------------------------------------------" << endl;
	cout << "         REPORT SUMMARY" << endl;
	cout << "-------------------------------------------" << endl;
	cout << "Total Active Borrowings : " << activeCount << endl;
	cout << "  - Overdue Items       : " << overdueCount << endl;
	cout << "Total Returned Items    : " << returnedCount << endl;
	cout << "Total Transactions      : " << borrowRecords.size() << endl;
	cout << "-------------------------------------------" << endl;
	pauseScreen();

}
void displayPopularBooksReport() {
	clearScreen();
	cout << "\n===========================================" << endl;
	cout << "       POPULAR BOOKS REPORT" << endl;
	cout << "===========================================" << endl;

	vector<pair<string, int>> borrowCount;

	for (const auto& record : borrowRecords) {
		bool found = false;
		for (auto& pair : borrowCount) {
			if (pair.first == record.bookID) {
				pair.second++;
				found = true;
				break;
			}
		}
		if (!found) {
			borrowCount.push_back({ record.bookID, 1 });
		}
	}

	for (size_t i = 0; i < borrowCount.size(); i++) {
		for (size_t j = i + 1; j < borrowCount.size(); j++) {
			if (borrowCount[i].second < borrowCount[j].second) {
				swap(borrowCount[i], borrowCount[j]);
			}
		}
	}

	cout << "\n[TOP BOOKS BY BORROWING FREQUENCY]" << endl;
	cout << "-------------------------------------------" << endl;
	cout << left << setw(5) << "Rank"
		<< setw(12) << "Book ID"
		<< setw(30) << "Title"
		<< setw(12) << "Category"
		<< setw(10) << "Borrows" << endl;
	cout << "-------------------------------------------" << endl;

	int rank = 1;
	int displayCount = min(10, static_cast<int>(borrowCount.size()));

	for (int i = 0; i < displayCount; i++) {
		string title = "N/A";
		string category = "N/A";

		for (const auto& book : books) {
			if (book.bookID == borrowCount[i].first) {
				title = book.title;
				category = book.category;
				break;
			}
		}

		cout << left << setw(5) << rank
			<< setw(12) << borrowCount[i].first
			<< setw(30) << (title.length() > 28 ? title.substr(0, 28) + "..." : title)
			<< setw(12) << category
			<< setw(10) << borrowCount[i].second << endl;
		rank++;
	}

	if (borrowCount.empty()) {
		cout << "No borrowing records found." << endl;
	}

	cout << "-------------------------------------------" << endl;
	cout << "Total Books Borrowed: " << borrowCount.size() << endl;
	cout << "Total Borrows       : " << borrowRecords.size() << endl;
	pauseScreen();
}

void displayLibraryStatistics() {
	clearScreen();
	cout << "\n===========================================" << endl;
	cout << "       LIBRARY STATISTICS" << endl;
	cout << "===========================================" << endl;

	// Book Statistics
	int totalBooks = books.size();
	int totalAvailable = 0;
	int totalCopies = 0;

	for (const auto& book : books) {
		totalAvailable += book.availableCopies;
		totalCopies += book.quantity;
	}
	int totalBorrowedBooks = totalCopies - totalAvailable;

	cout << "\n[BOOK STATISTICS]" << endl;
	cout << "-------------------------------------------" << endl;
	cout << "Total Book Titles     : " << totalBooks << endl;
	cout << "Total Copies          : " << totalCopies << endl;
	cout << "Available Copies      : " << totalAvailable << endl;
	cout << "Borrowed Copies       : " << totalBorrowedBooks << endl;

	if (totalCopies > 0) {
		double availability = (static_cast<double>(totalAvailable) / totalCopies) * 100;
		cout << "Availability Rate    : " << fixed << setprecision(1) << availability << "%" << endl;
	}

	int totalMembers = members.size();
	int activeMembers = 0;

	for (const auto& member : members) {
		if (member.membershipStatus == "Active") {
			activeMembers++;
		}
	}

	cout << "\n[MEMBER STATISTICS]" << endl;
	cout << "-------------------------------------------" << endl;
	cout << "Total Members         : " << totalMembers << endl;
	cout << "Active Members        : " << activeMembers << endl;
	cout << "Inactive Members      : " << (totalMembers - activeMembers) << endl;

	int activeBorrowings = 0;
	int overdueItems = 0;
	int returnedItems = 0;
	double totalFineCollected = 0.0;
	double totalFineOutstanding = 0.0;

	for (const auto& record : borrowRecords) {
		if (record.status == "Borrowed" || record.status == "Overdue") {
			activeBorrowings++;
			if (record.status == "Overdue") overdueItems++;
			if (record.paymentStatus == "Unpaid") {
				totalFineOutstanding += record.fineAmount;
			}
		}
		else if (record.status == "Returned") {
			returnedItems++;
			if (record.paymentStatus == "Paid") {
				totalFineCollected += record.fineAmount;
			}
		}
	}

	cout << "\n[BORROWING STATISTICS]" << endl;
	cout << "-------------------------------------------" << endl;
	cout << "Active Borrowings     : " << activeBorrowings << endl;
	cout << "Overdue Items         : " << overdueItems << endl;
	cout << "Returned Items        : " << returnedItems << endl;
	cout << "Total Transactions    : " << borrowRecords.size() << endl;

	cout << "\n[FINE STATISTICS]" << endl;
	cout << "-------------------------------------------" << endl;
	cout << "Total Fine Collected  : RM " << fixed << setprecision(2) << totalFineCollected << endl;
	cout << "Outstanding Fine      : RM " << fixed << setprecision(2) << totalFineOutstanding << endl;
	cout << "Total Fine Amount     : RM " << fixed << setprecision(2)
		<< (totalFineCollected + totalFineOutstanding) << endl;

	cout << "\n===========================================" << endl;
	cout << "         END OF STATISTICS" << endl;
	cout << "===========================================" << endl;
	pauseScreen();
}

void reportingAndFineMenu() {
	int choice;

	do {
		clearScreen();
		cout << "\n===========================================" << endl;
		cout << "  REPORTING & FINE MANAGEMENT" << endl;
		cout << "===========================================" << endl;
		cout << "1. Calculate Overdue Fine" << endl;
		cout << "2. Pay Fine" << endl;
		cout << "3. Display Borrowing Report" << endl;
		cout << "4. Display Popular Books Report" << endl;
		cout << "5. Display Library Statistics" << endl;
		cout << "6. Return to Main Menu" << endl;
		cout << "===========================================" << endl;
		cout << "Enter your choice: ";
		cin >> choice;

		while (cin.fail() || choice < 1 || choice > 6) {
			cin.clear();
			cin.ignore(1000, '\n');
			cout << "Invalid choice. Please enter 1-6: ";
			cin >> choice;
		}

		switch (choice) {
		case 1:
			calculateOverdueFine();
			break;
		case 2:
			payFine();
			break;
		case 3:
			displayBorrowingReport();
			break;
		case 4:
			displayPopularBooksReport();
			break;
		case 5:
			displayLibraryStatistics();
			break;
		case 6:
			cout << "\nReturning to Main Menu..." << endl;
			break;
		default:
			cout << "Invalid choice. Please try again." << endl;
		}

	} while (choice != 6);
}

int main() {
	loadBorrowRecords();

	if (borrowRecords.empty()) {
		cout << "\n[INFO] Initializing test data..." << endl;

		// Test Books
		books.push_back({ "B001", "C++ Programming", "Bjarne Stroustrup", "978-0-321-56384-2", "Programming", 5, 3 });
		books.push_back({ "B002", "Data Structures", "Mark Allen Weiss", "978-0-201-61643-3", "Programming", 3, 1 });
		books.push_back({ "B003", "Introduction to Algorithms", "Cormen", "978-0-262-03384-8", "Programming", 2, 2 });
		books.push_back({ "B004", "Database Systems", "Silberschatz", "978-0-07-352332-3", "Database", 4, 4 });
		books.push_back({ "B005", "Computer Networks", "Tanenbaum", "978-0-13-212695-3", "Networking", 3, 2 });

		// Test Members
		members.push_back({ "M001", "Tan Chin Chin", "Female", "012-3456789", "chinchin@email.com", "Premium", "Active" });
		members.push_back({ "M002", "Liang Keze", "Male", "012-9876543", "keze@email.com", "Standard", "Active" });
		members.push_back({ "M003", "Chew Xian Nee", "Female", "013-4567890", "xiannee@email.com", "Standard", "Active" });
		members.push_back({ "M004", "Tan Huey Sryan", "Female", "014-5678901", "hueysryan@email.com", "Premium", "Active" });

		// Test Borrow Records
		BorrowRecord r1;
		r1.memberID = "M001";
		r1.bookID = "B001";
		r1.borrowDate = "2026-08-01";
		r1.dueDate = "2026-08-15";
		r1.returnDate = "N/A";
		r1.status = "Borrowed";
		r1.fineAmount = 0.0;
		r1.paymentStatus = "N/A";
		borrowRecords.push_back(r1);

		BorrowRecord r2;
		r2.memberID = "M001";
		r2.bookID = "B002";
		r2.borrowDate = "2026-07-01";
		r2.dueDate = "2026-07-15";
		r2.returnDate = "N/A";
		r2.status = "Overdue";
		r2.fineAmount = 30.00;
		r2.paymentStatus = "Unpaid";
		borrowRecords.push_back(r2);

		BorrowRecord r3;
		r3.memberID = "M002";
		r3.bookID = "B001";
		r3.borrowDate = "2026-06-01";
		r3.dueDate = "2026-06-15";
		r3.returnDate = "2026-06-20";
		r3.status = "Returned";
		r3.fineAmount = 5.00;
		r3.paymentStatus = "Unpaid";
		borrowRecords.push_back(r3);

		BorrowRecord r4;
		r4.memberID = "M002";
		r4.bookID = "B003";
		r4.borrowDate = "2026-05-01";
		r4.dueDate = "2026-05-15";
		r4.returnDate = "2026-05-18";
		r4.status = "Returned";
		r4.fineAmount = 3.00;
		r4.paymentStatus = "Paid";
		borrowRecords.push_back(r4);

		BorrowRecord r5;
		r5.memberID = "M003";
		r5.bookID = "B005";
		r5.borrowDate = "2026-06-15";
		r5.dueDate = "2026-06-30";
		r5.returnDate = "N/A";
		r5.status = "Overdue";
		r5.fineAmount = 45.00;
		r5.paymentStatus = "Unpaid";
		borrowRecords.push_back(r5);

		BorrowRecord r6;
		r6.memberID = "M004";
		r6.bookID = "B004";
		r6.borrowDate = "2026-08-05";
		r6.dueDate = "2026-08-20";
		r6.returnDate = "N/A";
		r6.status = "Borrowed";
		r6.fineAmount = 0.0;
		r6.paymentStatus = "N/A";
		borrowRecords.push_back(r6);

		saveBorrowRecords();

		cout << "Test data initialized!" << endl;
		cout << "Books: " << books.size() << ", Members: " << members.size()
			<< ", Borrow Records: " << borrowRecords.size() << endl;
	}

	clearScreen();
	cout << "\n-------------------------------------------" << endl;
	cout << "DATA SUMMARY:" << endl;
	cout << "-------------------------------------------" << endl;
	cout << "Total Borrow Records: " << borrowRecords.size() << endl;

	int overdue = 0, unpaid = 0;
	for (const auto& r : borrowRecords) {
		if (r.status == "Overdue") overdue++;
		if (r.paymentStatus == "Unpaid") unpaid++;
	}
	cout << "Overdue Items: " << overdue << endl;
	cout << "Unpaid Fines : " << unpaid << endl;
	cout << "-------------------------------------------" << endl;
	pauseScreen();

	reportingAndFineMenu();

	saveBorrowRecords();

	clearScreen();
	cout << "\n===========================================" << endl;
	cout << "  Data saved. Thank you for using the system!" << endl;
	cout << "===========================================" << endl;

	return 0;
}
