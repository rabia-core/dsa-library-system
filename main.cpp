#include <iostream>
#include <string>

using namespace std;


const string LIBRARIAN_PASSCODE = "Rabia`s authority";

struct QueueNode {
    string studentName;
    string studentCms;
    QueueNode* next;
};

struct WaitQueue {
    QueueNode* front;
    QueueNode* rear;

    WaitQueue() {
        front = nullptr;
        rear = nullptr;
    }

    bool isEmpty() {
        return front == nullptr;
    }

    bool containsStudentCms(string cms) {
        QueueNode* curr = front;
        while (curr != nullptr) {
            if (curr->studentCms == cms) {
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    void enqueue(string name, string cms) {
        QueueNode* newNode = new QueueNode;
        newNode->studentName = name;
        newNode->studentCms = cms;
        newNode->next = nullptr;

        if (rear == nullptr) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
        cout << "Added to waitlist: " << name << " (CMS: " << cms << ")\n";
    }

    bool dequeue(string& outName, string& outCms) {
        if (isEmpty()) {
            return false;
        }

        QueueNode* temp = front;
        outName = temp->studentName;
        outCms = temp->studentCms;
        front = front->next;

        if (front == nullptr) {
            rear = nullptr;
        }

        delete temp;
        return true;
    }

    void displayQueue() {
        if (isEmpty()) {
            cout << "Waitlist is empty.\n";
            return;
        }

        cout << "Waitlist (front -> rear): ";
        QueueNode* curr = front;
        while (curr != nullptr) {
            cout << curr->studentName << " [" << curr->studentCms << "]";
            if (curr->next != nullptr) cout << " -> ";
            curr = curr->next;
        }
        cout << "\n";
    }

    void clearQueue() {
        string dummyName, dummyCms;
        while (dequeue(dummyName, dummyCms)) {
        }
    }
};

struct ActionRecord {
    string actionType;     // "ISSUE" or "RETURN"
    int bookId;
    string studentName;
    string studentCms;
    string prevBorrowerName;
    string prevBorrowerCms;
    ActionRecord* next;
};

struct HistoryStack {
    ActionRecord* top;

    HistoryStack() {
        top = nullptr;
    }

    bool isEmpty() {
        return top == nullptr;
    }

    void push(string actionType, int bookId, string studentName, string studentCms,
              string prevBorrowerName, string prevBorrowerCms) {
        ActionRecord* node = new ActionRecord;
        node->actionType = actionType;
        node->bookId = bookId;
        node->studentName = studentName;
        node->studentCms = studentCms;
        node->prevBorrowerName = prevBorrowerName;
        node->prevBorrowerCms = prevBorrowerCms;
        node->next = top;
        top = node;
    }

    bool pop(ActionRecord& outRecord) {
        if (isEmpty()) {
            return false;
        }

        ActionRecord* temp = top;
        outRecord = *temp;
        outRecord.next = nullptr;
        top = top->next;
        delete temp;
        return true;
    }

    void clearStack() {
        ActionRecord dummy;
        while (pop(dummy)) {
        }
    }
};

struct Book {
    int id;
    string title;
    string author;
    bool isIssued;
    string borrowerName;
    string borrowerCms;
    WaitQueue waitlist;
    Book* next;
};

int countBooks(Book* head) {
    int count = 0;
    Book* curr = head;
    while (curr != nullptr) {
        count++;
        curr = curr->next;
    }
    return count;
}

Book* findBookById(Book* head, int id) {
    Book* current = head;
    while (current != nullptr) {
        if (current->id == id) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

void printSingleBook(Book* book, bool showBorrowerDetails) {
    if (book == nullptr) return;
    cout << "ID: " << book->id
         << " | Title: " << book->title
         << " | Author: " << book->author
         << " | Status: " << (book->isIssued ? "ISSUED" : "AVAILABLE");
    if (book->isIssued && showBorrowerDetails) {
        cout << " | Borrower: " << book->borrowerName
             << " (CMS: " << book->borrowerCms << ")";
    }
    cout << "\n";
}

void addBook(Book*& head, int id, string title, string author) {
    if (findBookById(head, id) != nullptr) {
        cout << "Error: Book ID " << id << " already exists.\n";
        return;
    }

    Book* newBook = new Book;
    newBook->id = id;
    newBook->title = title;
    newBook->author = author;
    newBook->isIssued = false;
    newBook->borrowerName = "";
    newBook->borrowerCms = "";
    newBook->next = nullptr;

    if (head == nullptr) {
        head = newBook;
    } else {
        Book* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newBook;
    }

    cout << "Book added: [" << id << "] " << title << "\n";
}

void removeBook(Book*& head, int id) {
    if (head == nullptr) {
        cout << "Catalog is empty.\n";
        return;
    }

    Book* prev = nullptr;
    Book* curr = head;
    while (curr != nullptr && curr->id != id) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == nullptr) {
        cout << "Error: Book ID " << id << " not found.\n";
        return;
    }

    if (prev == nullptr) {
        head = curr->next;
    } else {
        prev->next = curr->next;
    }

    curr->waitlist.clearQueue();
    string removedTitle = curr->title;
    delete curr;
    cout << "Book removed: [" << id << "] " << removedTitle << "\n";
}

// Returns true if book was newly issued, false otherwise
bool issueBook(Book* head, HistoryStack& history, int id,
               string studentName, string studentCms) {
    Book* book = findBookById(head, id);
    if (book == nullptr) {
        cout << "Error: Book ID " << id << " not found.\n";
        return false;
    }

    if (!book->isIssued) {
        book->isIssued = true;
        book->borrowerName = studentName;
        book->borrowerCms = studentCms;
        history.push("ISSUE", id, studentName, studentCms, "", "");
        cout << "Book [" << book->id << "] " << book->title
             << " issued to " << studentName << " (CMS: " << studentCms << ").\n";
        return true;
    }

    // Prevent the current borrower from joining their own waitlist
    if (book->borrowerCms == studentCms) {
        cout << "You already have Book [" << book->id << "] " << book->title
             << " issued under CMS " << studentCms << ". Cannot add to your own waitlist.\n";
        return false;
    }

    if (book->waitlist.containsStudentCms(studentCms)) {
        cout << "You are already in the waitlist for Book [" << book->id << "].\n";
        return false;
    }

    cout << "Book [" << book->id << "] is currently issued to another student.\n";
    book->waitlist.enqueue(studentName, studentCms);
    return false;
}

// Returns true if book was returned, false otherwise
bool returnBook(Book* head, HistoryStack& history, int id,
                bool restrictToStudent, string activeStudentCms) {
    Book* book = findBookById(head, id);
    if (book == nullptr) {
        cout << "Error: Book ID " << id << " not found.\n";
        return false;
    }

    if (!book->isIssued) {
        cout << "Book [" << book->id << "] is already available.\n";
        return false;
    }

    if (restrictToStudent && book->borrowerCms != activeStudentCms) {
        cout << "Error: Book [" << book->id << "] is not issued to your CMS ID ("
             << activeStudentCms << ").\n";
        return false;
    }

    string oldName = book->borrowerName;
    string oldCms = book->borrowerCms;
    history.push("RETURN", id, oldName, oldCms, oldName, oldCms);
    cout << "Book [" << book->id << "] returned by " << oldName
         << " (CMS: " << oldCms << ").\n";

    string nextName, nextCms;
    if (book->waitlist.dequeue(nextName, nextCms)) {
        book->isIssued = true;
        book->borrowerName = nextName;
        book->borrowerCms = nextCms;
        cout << "Automatically reassigned to next in waitlist: "
             << nextName << " (CMS: " << nextCms << ").\n";
    } else {
        book->isIssued = false;
        book->borrowerName = "";
        book->borrowerCms = "";
        cout << "Book is now available.\n";
    }
    return true;
}

void undoLastAction(Book* head, HistoryStack& history) {
    if (history.isEmpty()) {
        cout << "Nothing to undo.\n";
        return;
    }

    ActionRecord last;
    if (!history.pop(last)) {
        cout << "Nothing to undo.\n";
        return;
    }

    Book* book = findBookById(head, last.bookId);
    if (book == nullptr) {
        cout << "Error: Book ID " << last.bookId << " not found for undo.\n";
        return;
    }

    if (last.actionType == "ISSUE") {
        book->isIssued = false;
        book->borrowerName = "";
        book->borrowerCms = "";
        cout << "Undo ISSUE: Book [" << book->id << "] is now AVAILABLE again.\n";
    } else if (last.actionType == "RETURN") {
        book->isIssued = true;
        book->borrowerName = last.prevBorrowerName;
        book->borrowerCms = last.prevBorrowerCms;
        cout << "Undo RETURN: Book [" << book->id << "] is ISSUED to "
             << last.prevBorrowerName << " (" << last.prevBorrowerCms << ") again.\n";
    }
}

void displayStudentIssuedCatalog(Book* head) {
    cout << "\n--- STUDENT ISSUED BOOKS CATALOG ---\n";
    Book* curr = head;
    bool anyIssued = false;

    while (curr != nullptr) {
        if (curr->isIssued) {
            anyIssued = true;
            cout << "Book ID: " << curr->id
                 << " | Title: " << curr->title
                 << " | Student Name: " << curr->borrowerName
                 << " | CMS ID: " << curr->borrowerCms << "\n";
        }
        curr = curr->next;
    }

    if (!anyIssued) {
        cout << "No books are currently issued to any student.\n";
    }
}

void displaySortedById(Book* head, bool showBorrowerDetails) {
    int n = countBooks(head);
    if (n == 0) {
        cout << "Catalog is empty.\n";
        return;
    }

    Book** arr = new Book*[n];
    Book* curr = head;
    for (int i = 0; i < n; i++) {
        arr[i] = curr;
        curr = curr->next;
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j]->id > arr[j + 1]->id) {
                Book* temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    cout << "\n--- Books Sorted by ID ---\n";
    for (int i = 0; i < n; i++) {
        printSingleBook(arr[i], showBorrowerDetails);
    }

    delete[] arr;
}

void displaySortedByTitle(Book* head, bool showBorrowerDetails) {
    int n = countBooks(head);
    if (n == 0) {
        cout << "Catalog is empty.\n";
        return;
    }

    Book** arr = new Book*[n];
    Book* curr = head;
    for (int i = 0; i < n; i++) {
        arr[i] = curr;
        curr = curr->next;
    }

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j]->title > arr[j + 1]->title) {
                Book* temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }

    cout << "\n--- Books Sorted by Title ---\n";
    for (int i = 0; i < n; i++) {
        printSingleBook(arr[i], showBorrowerDetails);
    }

    delete[] arr;
}

void viewBookWaitlist(Book* head, int id) {
    Book* book = findBookById(head, id);
    if (book == nullptr) {
        cout << "Error: Book ID " << id << " not found.\n";
        return;
    }
    cout << "Book [" << book->id << "] " << book->title << " - ";
    book->waitlist.displayQueue();
}

void displayBooks(Book* head, bool showBorrowerDetails) {
    if (head == nullptr) {
        cout << "Catalog is empty.\n";
        return;
    }

    cout << "\n--- Books Catalog ---\n";
    Book* current = head;
    while (current != nullptr) {
        printSingleBook(current, showBorrowerDetails);
        current = current->next;
    }
}

void freeBooks(Book*& head) {
    while (head != nullptr) {
        Book* temp = head;
        temp->waitlist.clearQueue();
        head = head->next;
        delete temp;
    }
}

void clearInvalidInput() {
    cin.clear();
    string junk;
    getline(cin, junk);
}

int readIntInRange(string prompt, int minVal, int maxVal) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minVal && val <= maxVal) {
            string dummy;
            getline(cin, dummy);
            return val;
        }
        cout << "Invalid input. Enter a number between "
             << minVal << " and " << maxVal << ".\n";
        clearInvalidInput();
    }
}

int readInt(string prompt) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val) {
            string dummy;
            getline(cin, dummy);
            return val;
        }
        cout << "Invalid input. Enter a valid number.\n";
        clearInvalidInput();
    }
}

string readLine(string prompt) {
    string line;
    while (true) {
        cout << prompt;
        getline(cin, line);
        if (!line.empty()) {
            return line;
        }
        cout << "Input cannot be empty.\n";
    }
}

bool isValidSixDigitCms(string cms) {
    if (cms.length() != 6) return false;
    for (size_t i = 0; i < cms.length(); i++) {
        if (cms[i] < '0' || cms[i] > '9') {
            return false;
        }
    }
    return true;
}

string readValidSixDigitCms(string prompt) {
    while (true) {
        string cms = readLine(prompt);
        if (isValidSixDigitCms(cms)) {
            return cms;
        }
        cout << "Invalid CMS ID. It must be an exact 6-digit number (e.g., 559729).\n";
    }
}

bool authenticateRole(bool& isLibrarian, string& activeUserName, string& activeUserCms) {
    while (true) {
        cout << "\n========================================\n";
        cout << "          PORTAL ROLE LOGIN             \n";
        cout << "========================================\n";
        cout << "1. Librarian Login (Passcode Required)\n";
        cout << "2. Student Login (Name + 6-Digit CMS ID)\n";
        cout << "0. Exit\n";
        cout << "========================================\n";

        int roleChoice = readIntInRange("Select role: ", 0, 2);
        if (roleChoice == 0) {
            return false;
        }

        if (roleChoice == 1) {
            int attempts = 3;
            while (attempts > 0) {
                string code = readLine("Enter Librarian Passcode: ");
                if (code == LIBRARIAN_PASSCODE) {
                    isLibrarian = true;
                    activeUserName = "Chief Librarian";
                    activeUserCms = "LIB-ADMIN";
                    cout << "Librarian login successful.\n";
                    return true;
                }
                attempts--;
                cout << "Incorrect passcode. Attempts remaining: " << attempts << "\n";
            }
            cout << "Too many failed attempts. Returning to role selection.\n";
        } else if (roleChoice == 2) {
            string name = readLine("Enter Student Full Name: ");
            string cms = readValidSixDigitCms("Enter 6-Digit CMS ID: ");
            isLibrarian = false;
            activeUserName = name;
            activeUserCms = cms;
            cout << "Student login successful. Welcome, " << activeUserName
                 << " (CMS: " << activeUserCms << ").\n";
            return true;
        }
    }
}

void printStudentMenu(string studentName, string studentCms) {
    cout << "\n========================================\n";
    cout << "  STUDENT PORTAL (" << studentName << " | " << studentCms << ")\n";
    cout << "========================================\n";
    cout << "1. View Books & Availability\n";
    cout << "2. Issue Book\n";
    cout << "3. Return Book\n";
    cout << "0. Exit\n";
    cout << "========================================\n";
}

void printLibrarianMenu() {
    cout << "\n========================================\n";
    cout << "        LIBRARIAN ADMIN PORTAL          \n";
    cout << "========================================\n";
    cout << "1. Add Book\n";
    cout << "2. Remove Book\n";
    cout << "3. Display All Books\n";
    cout << "4. View Student Issue Catalog (Name & CMS)\n";
    cout << "5. Issue Book\n";
    cout << "6. Return Book\n";
    cout << "7. View Book Waitlist\n";
    cout << "8. Undo Last Action\n";
    cout << "9. Display Sorted by ID\n";
    cout << "10. Display Sorted by Title\n";
    cout << "0. Switch Role / Exit\n";
    cout << "========================================\n";
}


int main(int argc, char* argv[]) {
    // Allow local UI bridge to read the exact passcode defined in main.cpp
    if (argc == 2 && string(argv[1]) == "--get-passcode") {
        cout << LIBRARIAN_PASSCODE << "\n";
        return 0;
    }

    Book* head = nullptr;
    HistoryStack history;
   

    while (true) {
        bool isLibrarian = false;
        string activeUserName = "";
        string activeUserCms = "";

        if (!authenticateRole(isLibrarian, activeUserName, activeUserCms)) {
            cout << "Exiting program. Cleaning up memory...\n";
            break;
        }

        if (!isLibrarian) {
            bool stayInStudentPortal = true;
            while (stayInStudentPortal) {
                printStudentMenu(activeUserName, activeUserCms);
                int choice = readIntInRange("Enter your choice: ", 0, 3);

                if (choice == 0) {
                    cout << "Exiting student session...\n";
                    stayInStudentPortal = false;
                } else if (choice == 1) {
                    displayBooks(head, false);
                } else if (choice == 2) {
                    int id = readInt("Enter Book ID to issue: ");
                    issueBook(head, history, id, activeUserName, activeUserCms);
                    cout << "Session ended. Returning to main menu...\n";
                    stayInStudentPortal = false;
                } else if (choice == 3) {
                    int id = readInt("Enter Book ID to return: ");
                    returnBook(head, history, id, true, activeUserCms);
                    cout << "Session ended. Returning to main menu...\n";
                    stayInStudentPortal = false;
                }
            }
        } else {
            bool stayInLibrarianPortal = true;
            while (stayInLibrarianPortal) {
                printLibrarianMenu();
                int choice = readIntInRange("Enter your choice: ", 0, 10);

                if (choice == 0) {
                    stayInLibrarianPortal = false;
                } else if (choice == 1) {
                    int id = readInt("Enter Book ID: ");
                    string title = readLine("Enter Book Title: ");
                    string author = readLine("Enter Author Name: ");
                    addBook(head, id, title, author);
                } else if (choice == 2) {
                    int id = readInt("Enter Book ID to remove: ");
                    removeBook(head, id);
                } else if (choice == 3) {
                    displayBooks(head, true);
                } else if (choice == 4) {
                    displayStudentIssuedCatalog(head);
                } else if (choice == 5) {
                    int id = readInt("Enter Book ID to issue: ");
                    string student = readLine("Enter Student Full Name: ");
                    string cms = readValidSixDigitCms("Enter Student 6-Digit CMS ID: ");
                    issueBook(head, history, id, student, cms);
                } else if (choice == 6) {
                    int id = readInt("Enter Book ID to return: ");
                    returnBook(head, history, id, false, "");
                } else if (choice == 7) {
                    int id = readInt("Enter Book ID to view waitlist: ");
                    viewBookWaitlist(head, id);
                } else if (choice == 8) {
                    undoLastAction(head, history);
                } else if (choice == 9) {
                    displaySortedById(head, true);
                } else if (choice == 10) {
                    displaySortedByTitle(head, true);
                }
            }
        }
    }

    history.clearStack();
    freeBooks(head);
    return 0;
}
