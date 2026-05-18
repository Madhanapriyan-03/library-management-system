#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include <limits>

using namespace std;

void clearInput() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ═══════════════════════════════════════════
//  CLASS: Book
// ═══════════════════════════════════════════
class Book {
private:
    int  bookId;
    char title[100];
    char author[50];
    char genre[30];
    int  totalCopies;
    int  availableCopies;

public:
    Book() {}
    Book(int id, const char* t, const char* a, const char* g, int copies) {
        bookId = id;
        strncpy(title,  t, 99);  title[99]  = '\0';
        strncpy(author, a, 49);  author[49] = '\0';
        strncpy(genre,  g, 29);  genre[29]  = '\0';
        totalCopies     = copies;
        availableCopies = copies;
    }

    int         getBookId()         const { return bookId; }
    const char* getTitle()          const { return title; }
    const char* getAuthor()         const { return author; }
    int         getAvailableCopies()const { return availableCopies; }

    bool issueBook() {
        if (availableCopies <= 0) return false;
        availableCopies--;
        return true;
    }

    bool returnBook() {
        if (availableCopies >= totalCopies) return false;
        availableCopies++;
        return true;
    }

    void display() const {
        cout << "  +------------------------------------------+\n";
        cout << "  | Book ID   : " << left << setw(30) << bookId          << "|\n";
        cout << "  | Title     : " << left << setw(30) << title           << "|\n";
        cout << "  | Author    : " << left << setw(30) << author          << "|\n";
        cout << "  | Genre     : " << left << setw(30) << genre           << "|\n";
        cout << "  | Total     : " << left << setw(30) << totalCopies     << "|\n";
        cout << "  | Available : " << left << setw(30) << availableCopies << "|\n";
        cout << "  +------------------------------------------+\n";
    }
};

// ═══════════════════════════════════════════
//  CLASS: Member
// ═══════════════════════════════════════════
class Member {
private:
    int  memberId;
    char name[50];
    char phone[15];

public:
    Member() {}
    Member(int id, const char* n, const char* p) {
        memberId = id;
        strncpy(name,  n, 49); name[49]  = '\0';
        strncpy(phone, p, 14); phone[14] = '\0';
    }

    int         getMemberId() const { return memberId; }
    const char* getName()     const { return name; }

    void display() const {
        cout << "  +------------------------------------------+\n";
        cout << "  | Member ID : " << left << setw(30) << memberId << "|\n";
        cout << "  | Name      : " << left << setw(30) << name     << "|\n";
        cout << "  | Phone     : " << left << setw(30) << phone    << "|\n";
        cout << "  +------------------------------------------+\n";
    }
};

// ═══════════════════════════════════════════
//  STRUCT: BorrowRecord
// ═══════════════════════════════════════════
struct BorrowRecord {
    int  memberId;
    int  bookId;
    char memberName[50];
    char bookTitle[100];
    char issueDate[20];
    bool returned;
};

// ═══════════════════════════════════════════
//  CLASS: Library
// ═══════════════════════════════════════════
class Library {
private:
    const char* BOOK_FILE   = "books.dat";
    const char* MEMBER_FILE = "members.dat";
    const char* BORROW_FILE = "borrows.dat";

    bool bookExists(int id) {
        ifstream f(BOOK_FILE, ios::binary);
        if (!f) return false;
        Book b;
        while (f.read((char*)&b, sizeof(Book)))
            if (b.getBookId() == id) { f.close(); return true; }
        f.close(); return false;
    }

    bool memberExists(int id) {
        ifstream f(MEMBER_FILE, ios::binary);
        if (!f) return false;
        Member m;
        while (f.read((char*)&m, sizeof(Member)))
            if (m.getMemberId() == id) { f.close(); return true; }
        f.close(); return false;
    }

public:

    // ── 1. ADD BOOK ──
    void addBook() {
        int id, copies;
        char title[100], author[50], genre[30];

        cout << "\n  -- Add New Book --\n";
        cout << "  Book ID     : "; cin >> id;
        if (bookExists(id)) { cout << "  [!] Book ID already exists!\n"; return; }
        clearInput();
        cout << "  Title       : "; cin.getline(title, 100);
        cout << "  Author      : "; cin.getline(author, 50);
        cout << "  Genre       : "; cin.getline(genre, 30);
        cout << "  No. Copies  : "; cin >> copies;

        Book b(id, title, author, genre, copies);
        ofstream f(BOOK_FILE, ios::binary | ios::app);
        f.write((char*)&b, sizeof(Book));
        f.close();
        cout << "  [OK] Book added successfully!\n";
    }

    // ── 2. ADD MEMBER ──
    void addMember() {
        int id;
        char name[50], phone[15];

        cout << "\n  -- Add New Member --\n";
        cout << "  Member ID   : "; cin >> id;
        if (memberExists(id)) { cout << "  [!] Member ID already exists!\n"; return; }
        clearInput();
        cout << "  Name        : "; cin.getline(name, 50);
        cout << "  Phone       : "; cin.getline(phone, 15);

        Member m(id, name, phone);
        ofstream f(MEMBER_FILE, ios::binary | ios::app);
        f.write((char*)&m, sizeof(Member));
        f.close();
        cout << "  [OK] Member added successfully!\n";
    }

    // ── 3. ISSUE BOOK ──
    void issueBook() {
        int memberId, bookId;
        char date[20];

        cout << "\n  -- Issue Book --\n";
        cout << "  Member ID   : "; cin >> memberId;
        if (!memberExists(memberId)) { cout << "  [!] Member not found!\n"; return; }
        cout << "  Book ID     : "; cin >> bookId;
        if (!bookExists(bookId)) { cout << "  [!] Book not found!\n"; return; }
        clearInput();
        cout << "  Issue Date (DD/MM/YYYY): "; cin.getline(date, 20);

        // Update book availability
        fstream bf(BOOK_FILE, ios::binary | ios::in | ios::out);
        Book b; bool issued = false;
        char memberName[50] = "", bookTitle[100] = "";

        // Get member name
        ifstream mf(MEMBER_FILE, ios::binary);
        Member m;
        while (mf.read((char*)&m, sizeof(Member)))
            if (m.getMemberId() == memberId) { strcpy(memberName, m.getName()); break; }
        mf.close();

        while (bf.read((char*)&b, sizeof(Book))) {
            if (b.getBookId() == bookId) {
                strcpy(bookTitle, b.getTitle());
                if (b.issueBook()) {
                    bf.seekp(-(long)sizeof(Book), ios::cur);
                    bf.write((char*)&b, sizeof(Book));
                    issued = true;
                } else cout << "  [!] No copies available!\n";
                break;
            }
        }
        bf.close();

        if (issued) {
            BorrowRecord rec;
            rec.memberId = memberId;
            rec.bookId   = bookId;
            strncpy(rec.memberName, memberName, 49);
            strncpy(rec.bookTitle,  bookTitle,  99);
            strncpy(rec.issueDate,  date,       19);
            rec.returned = false;

            ofstream rf(BORROW_FILE, ios::binary | ios::app);
            rf.write((char*)&rec, sizeof(BorrowRecord));
            rf.close();
            cout << "  [OK] Book issued to " << memberName << " successfully!\n";
        }
    }

    // ── 4. RETURN BOOK ──
    void returnBook() {
        int memberId, bookId;
        cout << "\n  -- Return Book --\n";
        cout << "  Member ID   : "; cin >> memberId;
        cout << "  Book ID     : "; cin >> bookId;

        // Update borrow record
        fstream rf(BORROW_FILE, ios::binary | ios::in | ios::out);
        if (!rf) { cout << "  [!] No borrow records found.\n"; return; }

        BorrowRecord rec; bool found = false;
        while (rf.read((char*)&rec, sizeof(BorrowRecord))) {
            if (rec.memberId == memberId && rec.bookId == bookId && !rec.returned) {
                rec.returned = true;
                rf.seekp(-(long)sizeof(BorrowRecord), ios::cur);
                rf.write((char*)&rec, sizeof(BorrowRecord));
                found = true;
                break;
            }
        }
        rf.close();

        if (!found) { cout << "  [!] No active borrow record found.\n"; return; }

        // Update book availability
        fstream bf(BOOK_FILE, ios::binary | ios::in | ios::out);
        Book b;
        while (bf.read((char*)&b, sizeof(Book))) {
            if (b.getBookId() == bookId) {
                b.returnBook();
                bf.seekp(-(long)sizeof(Book), ios::cur);
                bf.write((char*)&b, sizeof(Book));
                break;
            }
        }
        bf.close();
        cout << "  [OK] Book returned successfully!\n";
    }

    // ── 5. SEARCH BY TITLE ──
    void searchByTitle() {
        char keyword[100];
        cout << "\n  -- Search by Title --\n";
        cout << "  Enter Title keyword: "; clearInput();
        cin.getline(keyword, 100);

        ifstream f(BOOK_FILE, ios::binary);
        if (!f) { cout << "  [!] No books found.\n"; return; }

        Book b; bool found = false;
        while (f.read((char*)&b, sizeof(Book))) {
            // Case-insensitive partial match
            char t[100], k[100];
            strncpy(t, b.getTitle(), 99); t[99] = '\0';
            strncpy(k, keyword, 99);      k[99] = '\0';
            // Convert to lowercase
            for (int i = 0; t[i]; i++) t[i] = tolower(t[i]);
            for (int i = 0; k[i]; i++) k[i] = tolower(k[i]);

            if (strstr(t, k)) { b.display(); found = true; }
        }
        f.close();
        if (!found) cout << "  [!] No books found with that title.\n";
    }

    // ── 6. SEARCH BY AUTHOR ──
    void searchByAuthor() {
        char keyword[50];
        cout << "\n  -- Search by Author --\n";
        cout << "  Enter Author name: "; clearInput();
        cin.getline(keyword, 50);

        ifstream f(BOOK_FILE, ios::binary);
        if (!f) { cout << "  [!] No books found.\n"; return; }

        Book b; bool found = false;
        while (f.read((char*)&b, sizeof(Book))) {
            char a[50], k[50];
            strncpy(a, b.getAuthor(), 49); a[49] = '\0';
            strncpy(k, keyword, 49);       k[49] = '\0';
            for (int i = 0; a[i]; i++) a[i] = tolower(a[i]);
            for (int i = 0; k[i]; i++) k[i] = tolower(k[i]);

            if (strstr(a, k)) { b.display(); found = true; }
        }
        f.close();
        if (!found) cout << "  [!] No books found by that author.\n";
    }

    // ── 7. DISPLAY ALL BOOKS ──
    void displayAllBooks() {
        ifstream f(BOOK_FILE, ios::binary);
        if (!f) { cout << "  [!] No books found.\n"; return; }
        Book b; int count = 0;
        cout << "\n  -- All Books --\n";
        while (f.read((char*)&b, sizeof(Book))) { b.display(); count++; }
        f.close();
        if (count == 0) cout << "  [!] No books in library.\n";
        else cout << "  Total books: " << count << "\n";
    }

    // ── 8. DISPLAY ALL MEMBERS ──
    void displayAllMembers() {
        ifstream f(MEMBER_FILE, ios::binary);
        if (!f) { cout << "  [!] No members found.\n"; return; }
        Member m; int count = 0;
        cout << "\n  -- All Members --\n";
        while (f.read((char*)&m, sizeof(Member))) { m.display(); count++; }
        f.close();
        if (count == 0) cout << "  [!] No members registered.\n";
        else cout << "  Total members: " << count << "\n";
    }

    // ── 9. BORROW RECORDS ──
    void displayBorrowRecords() {
        ifstream f(BORROW_FILE, ios::binary);
        if (!f) { cout << "  [!] No borrow records found.\n"; return; }
        BorrowRecord rec; int count = 0;
        cout << "\n  -- Borrow Records --\n";
        while (f.read((char*)&rec, sizeof(BorrowRecord))) {
            cout << "  +------------------------------------------+\n";
            cout << "  | Member ID : " << left << setw(30) << rec.memberId    << "|\n";
            cout << "  | Name      : " << left << setw(30) << rec.memberName  << "|\n";
            cout << "  | Book ID   : " << left << setw(30) << rec.bookId      << "|\n";
            cout << "  | Title     : " << left << setw(30) << rec.bookTitle   << "|\n";
            cout << "  | Issued    : " << left << setw(30) << rec.issueDate   << "|\n";
            cout << "  | Status    : " << left << setw(30) << (rec.returned ? "Returned" : "Borrowed") << "|\n";
            cout << "  +------------------------------------------+\n";
            count++;
        }
        f.close();
        if (count == 0) cout << "  [!] No records found.\n";
    }
};

// ═══════════════════════════════════════════
//  BANNER & MENU
// ═══════════════════════════════════════════
void showBanner() {
    cout << "\n";
    cout << "  +============================================+\n";
    cout << "  |        LIBRARY MANAGEMENT SYSTEM          |\n";
    cout << "  |              Version  1.0                 |\n";
    cout << "  +============================================+\n";
}

void showMenu() {
    cout << "\n";
    cout << "  +--------------------------------+\n";
    cout << "  |          MAIN MENU             |\n";
    cout << "  |--------------------------------|\n";
    cout << "  |  1.  Add Book                  |\n";
    cout << "  |  2.  Add Member                |\n";
    cout << "  |  3.  Issue Book                |\n";
    cout << "  |  4.  Return Book               |\n";
    cout << "  |  5.  Search by Title           |\n";
    cout << "  |  6.  Search by Author          |\n";
    cout << "  |  7.  Display All Books         |\n";
    cout << "  |  8.  Display All Members       |\n";
    cout << "  |  9.  View Borrow Records       |\n";
    cout << "  |  10. Exit                      |\n";
    cout << "  +--------------------------------+\n";
    cout << "  Enter choice: ";
}

// ═══════════════════════════════════════════
//  MAIN
// ═══════════════════════════════════════════
int main() {
    Library lib;
    showBanner();

    int choice;
    do {
        showMenu();
        cin >> choice;
        switch (choice) {
            case 1:  lib.addBook();              break;
            case 2:  lib.addMember();            break;
            case 3:  lib.issueBook();            break;
            case 4:  lib.returnBook();           break;
            case 5:  lib.searchByTitle();        break;
            case 6:  lib.searchByAuthor();       break;
            case 7:  lib.displayAllBooks();      break;
            case 8:  lib.displayAllMembers();    break;
            case 9:  lib.displayBorrowRecords(); break;
            case 10: cout << "\n  Thank you! Goodbye!\n\n"; break;
            default: cout << "  [!] Invalid choice.\n";
        }
    } while (choice != 10);

    return 0;
}
