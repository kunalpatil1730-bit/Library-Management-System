/*
    LIBRARY MANAGEMENT SYSTEM
    --------------------------
    A single-file C++ console application demonstrating
    Object-Oriented Programming concepts for managing
    books, members, and borrowing records.

    Features:
      1. Add / View Books
      2. Add / View Members
      3. Issue Book
      4. Return Book
      5. Search Book by Title
      6. Search Book by Author
      7. View Borrowing Records

    Compile:  g++ -std=c++17 LibraryManagementSystem.cpp -o library
    Run:      ./library
*/

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <limits>
#include <ctime>

using namespace std;

// ---------------------------------------------------------
//  Utility: get today's date as a formatted string
// ---------------------------------------------------------
string getCurrentDate() {
    time_t now = time(nullptr);
    tm *ltm = localtime(&now);
    char buffer[16];
    sprintf(buffer, "%02d-%02d-%04d", ltm->tm_mday, 1 + ltm->tm_mon, 1900 + ltm->tm_year);
    return string(buffer);
}

// Case-insensitive substring check
bool containsIgnoreCase(const string &text, const string &query) {
    string t = text, q = query;
    transform(t.begin(), t.end(), t.begin(), ::tolower);
    transform(q.begin(), q.end(), q.begin(), ::tolower);
    return t.find(q) != string::npos;
}

// ---------------------------------------------------------
//  Class: Book
// ---------------------------------------------------------
class Book {
public:
    int id;
    string title;
    string author;
    string isbn;
    int totalCopies;
    int availableCopies;

    Book(int id, string title, string author, string isbn, int copies)
        : id(id), title(title), author(author), isbn(isbn),
          totalCopies(copies), availableCopies(copies) {}

    void display() const {
        cout << left
             << setw(5)  << id
             << setw(28) << title
             << setw(20) << author
             << setw(15) << isbn
             << setw(8)  << totalCopies
             << setw(10) << availableCopies
             << endl;
    }

    static void printHeader() {
        cout << left
             << setw(5)  << "ID"
             << setw(28) << "Title"
             << setw(20) << "Author"
             << setw(15) << "ISBN"
             << setw(8)  << "Total"
             << setw(10) << "Available"
             << endl;
        cout << string(86, '-') << endl;
    }
};

// ---------------------------------------------------------
//  Class: Member
// ---------------------------------------------------------
class Member {
public:
    int id;
    string name;
    string contact;
    vector<int> borrowedBookIds;

    Member(int id, string name, string contact)
        : id(id), name(name), contact(contact) {}

    void display() const {
        cout << left
             << setw(5)  << id
             << setw(22) << name
             << setw(18) << contact
             << setw(10) << borrowedBookIds.size()
             << endl;
    }

    static void printHeader() {
        cout << left
             << setw(5)  << "ID"
             << setw(22) << "Name"
             << setw(18) << "Contact"
             << setw(10) << "Borrowed"
             << endl;
        cout << string(55, '-') << endl;
    }
};

// ---------------------------------------------------------
//  Struct: BorrowRecord
// ---------------------------------------------------------
struct BorrowRecord {
    int recordId;
    int bookId;
    int memberId;
    string issueDate;
    string returnDate;   // empty if not yet returned
    bool returned;
};

// ---------------------------------------------------------
//  Class: Library  (core management engine)
// ---------------------------------------------------------
class Library {
private:
    vector<Book> books;
    vector<Member> members;
    vector<BorrowRecord> records;

    int nextBookId   = 1;
    int nextMemberId = 1;
    int nextRecordId = 1;

    Book* findBookById(int id) {
        for (auto &b : books) if (b.id == id) return &b;
        return nullptr;
    }

    Member* findMemberById(int id) {
        for (auto &m : members) if (m.id == id) return &m;
        return nullptr;
    }

public:
    // ---------------- Book Management ----------------
    void addBook() {
        string title, author, isbn;
        int copies;

        cout << "\n--- Add New Book ---\n";
        cout << "Title : "; cin.ignore(); getline(cin, title);
        cout << "Author: "; getline(cin, author);
        cout << "ISBN  : "; getline(cin, isbn);
        cout << "Number of Copies: "; cin >> copies;

        if (copies <= 0) {
            cout << "Invalid copy count. Book not added.\n";
            return;
        }

        books.emplace_back(nextBookId++, title, author, isbn, copies);
        cout << "Book added successfully with ID " << books.back().id << ".\n";
    }

    void viewBooks() const {
        cout << "\n--- All Books ---\n";
        if (books.empty()) {
            cout << "No books in the library.\n";
            return;
        }
        Book::printHeader();
        for (const auto &b : books) b.display();
    }

    // ---------------- Member Management ----------------
    void addMember() {
        string name, contact;
        cout << "\n--- Add New Member ---\n";
        cout << "Name   : "; cin.ignore(); getline(cin, name);
        cout << "Contact: "; getline(cin, contact);

        members.emplace_back(nextMemberId++, name, contact);
        cout << "Member added successfully with ID " << members.back().id << ".\n";
    }

    void viewMembers() const {
        cout << "\n--- All Members ---\n";
        if (members.empty()) {
            cout << "No members registered.\n";
            return;
        }
        Member::printHeader();
        for (const auto &m : members) m.display();
    }

    // ---------------- Issue / Return ----------------
    void issueBook() {
        if (books.empty() || members.empty()) {
            cout << "Need at least one book and one member to issue.\n";
            return;
        }

        int bookId, memberId;
        cout << "\n--- Issue Book ---\n";
        cout << "Enter Book ID  : "; cin >> bookId;
        cout << "Enter Member ID: "; cin >> memberId;

        Book *book = findBookById(bookId);
        Member *member = findMemberById(memberId);

        if (!book) { cout << "Book not found.\n"; return; }
        if (!member) { cout << "Member not found.\n"; return; }
        if (book->availableCopies <= 0) {
            cout << "No available copies of \"" << book->title << "\" right now.\n";
            return;
        }

        book->availableCopies--;
        member->borrowedBookIds.push_back(book->id);

        BorrowRecord rec;
        rec.recordId   = nextRecordId++;
        rec.bookId     = book->id;
        rec.memberId   = member->id;
        rec.issueDate  = getCurrentDate();
        rec.returnDate = "";
        rec.returned   = false;
        records.push_back(rec);

        cout << "Book \"" << book->title << "\" issued to " << member->name
             << " on " << rec.issueDate << ".\n";
    }

    void returnBook() {
        int bookId, memberId;
        cout << "\n--- Return Book ---\n";
        cout << "Enter Book ID  : "; cin >> bookId;
        cout << "Enter Member ID: "; cin >> memberId;

        Book *book = findBookById(bookId);
        Member *member = findMemberById(memberId);

        if (!book) { cout << "Book not found.\n"; return; }
        if (!member) { cout << "Member not found.\n"; return; }

        auto it = find(member->borrowedBookIds.begin(), member->borrowedBookIds.end(), bookId);
        if (it == member->borrowedBookIds.end()) {
            cout << member->name << " has not borrowed this book.\n";
            return;
        }

        member->borrowedBookIds.erase(it);
        book->availableCopies++;

        // Update the most recent open record for this book + member
        for (auto rit = records.rbegin(); rit != records.rend(); ++rit) {
            if (rit->bookId == bookId && rit->memberId == memberId && !rit->returned) {
                rit->returned   = true;
                rit->returnDate = getCurrentDate();
                break;
            }
        }

        cout << "Book \"" << book->title << "\" returned by " << member->name
             << " on " << getCurrentDate() << ".\n";
    }

    // ---------------- Search ----------------
    void searchByTitle() const {
        string query;
        cout << "\nEnter title (or part of it) to search: ";
        cin.ignore(); getline(cin, query);

        bool found = false;
        Book::printHeader();
        for (const auto &b : books) {
            if (containsIgnoreCase(b.title, query)) {
                b.display();
                found = true;
            }
        }
        if (!found) cout << "No books found matching title \"" << query << "\".\n";
    }

    void searchByAuthor() const {
        string query;
        cout << "\nEnter author (or part of it) to search: ";
        cin.ignore(); getline(cin, query);

        bool found = false;
        Book::printHeader();
        for (const auto &b : books) {
            if (containsIgnoreCase(b.author, query)) {
                b.display();
                found = true;
            }
        }
        if (!found) cout << "No books found by author \"" << query << "\".\n";
    }

    // ---------------- Records ----------------
    void viewRecords() const {
        cout << "\n--- Borrowing Records ---\n";
        if (records.empty()) {
            cout << "No borrowing records yet.\n";
            return;
        }
        cout << left
             << setw(6)  << "RecID"
             << setw(8)  << "BookID"
             << setw(10) << "MemberID"
             << setw(14) << "IssueDate"
             << setw(14) << "ReturnDate"
             << setw(10) << "Status"
             << endl;
        cout << string(62, '-') << endl;

        for (const auto &r : records) {
            cout << left
                 << setw(6)  << r.recordId
                 << setw(8)  << r.bookId
                 << setw(10) << r.memberId
                 << setw(14) << r.issueDate
                 << setw(14) << (r.returned ? r.returnDate : "-")
                 << setw(10) << (r.returned ? "Returned" : "Issued")
                 << endl;
        }
    }

    // ---------------- Seed Sample Data (optional, for quick demo) ----------------
    void seedSampleData() {
        books.emplace_back(nextBookId++, "The Pragmatic Programmer", "Andrew Hunt", "978-0135957059", 3);
        books.emplace_back(nextBookId++, "Clean Code", "Robert C. Martin", "978-0132350884", 2);
        books.emplace_back(nextBookId++, "Design Patterns", "Erich Gamma", "978-0201633610", 1);

        members.emplace_back(nextMemberId++, "Kunal Sharma", "9999999999");
        members.emplace_back(nextMemberId++, "Aditi Rao", "8888888888");
    }
};

// ---------------------------------------------------------
//  Helper: validated integer input for menu choice
// ---------------------------------------------------------
int getMenuChoice() {
    int choice;
    while (!(cin >> choice)) {
        cout << "Invalid input. Please enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return choice;
}

// ---------------------------------------------------------
//  Main: Menu-driven interface
// ---------------------------------------------------------
int main() {
    Library library;
    library.seedSampleData();   // comment out if you don't want demo data

    int choice;

    cout << "=========================================\n";
    cout << "      LIBRARY MANAGEMENT SYSTEM\n";
    cout << "=========================================\n";

    do {
        cout << "\n----------------- MENU -----------------\n";
        cout << "1. Add Book\n";
        cout << "2. View All Books\n";
        cout << "3. Add Member\n";
        cout << "4. View All Members\n";
        cout << "5. Issue Book\n";
        cout << "6. Return Book\n";
        cout << "7. Search Book by Title\n";
        cout << "8. Search Book by Author\n";
        cout << "9. View Borrowing Records\n";
        cout << "0. Exit\n";
        cout << "-----------------------------------------\n";
        cout << "Enter your choice: ";

        choice = getMenuChoice();

        switch (choice) {
            case 1: library.addBook(); break;
            case 2: library.viewBooks(); break;
            case 3: library.addMember(); break;
            case 4: library.viewMembers(); break;
            case 5: library.issueBook(); break;
            case 6: library.returnBook(); break;
            case 7: library.searchByTitle(); break;
            case 8: library.searchByAuthor(); break;
            case 9: library.viewRecords(); break;
            case 0: cout << "\nThank you for using the Library Management System!\n"; break;
            default: cout << "Invalid choice. Please try again.\n";
        }

    } while (choice != 0);

    return 0;
}
