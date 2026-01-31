/*
    Project: Library Management System (LMS)
    Description: A system to manage books, DVDs, and magazines using OOP principles.
    Author: [Your Name]
    Duration: 4 Hours
    Marks: 10
*/

#include <iostream>
#include <string>
#include <limits> // For numeric limits
#include <vector> // For flexible management, though raw pointers are used as requested

using namespace std;

// ==========================================
// 1. ABSTRACT BASE CLASS (Abstraction) [cite: 29]
// ==========================================
class LibraryItem {
private:
    // Encapsulation: Private data members [cite: 43-47]
    string title;
    string author;
    string dueDate;
    bool isCheckedOut; // Helper to track status

public:
    // Constructor
    LibraryItem(string t, string a, string d) : title(t), author(a), dueDate(d), isCheckedOut(false) {}

    // Virtual Destructor (Crucial for Polymorphism memory cleanup)
    virtual ~LibraryItem() {}

    // Encapsulation: Public Getters and Setters [cite: 48-55]
    string getTitle() const { return title; }
    string getAuthor() const { return author; }
    string getDueDate() const { return dueDate; }
    bool getStatus() const { return isCheckedOut; }

    void setTitle(string newTitle) { title = newTitle; }
    void setAuthor(string newAuthor) { author = newAuthor; }
    void setDueDate(string newDueDate) { dueDate = newDueDate; }
    void setStatus(bool status) { isCheckedOut = status; }

    // Pure Virtual Functions [cite: 32-35]
    virtual void checkOut() = 0;
    virtual void returnItem() = 0;
    virtual void displayDetails() = 0;
};

// ==========================================
// 2. DERIVED CLASSES (Inheritance) [cite: 56]
// ==========================================

// --- Class: Book ---
class Book : public LibraryItem {
private:
    string ISBN; // Additional attribute [cite: 58]

public:
    Book(string t, string a, string d, string isbn) : LibraryItem(t, a, d), ISBN(isbn) {}

    // Implementation of checkOut [cite: 60]
    void checkOut() override {
        if (getStatus()) {
            cout << "Error: The book '" << getTitle() << "' is already checked out." << endl;
        } else {
            setStatus(true);
            cout << "Success: Book '" << getTitle() << "' checked out successfully." << endl;
        }
    }

    // Implementation of returnItem [cite: 61]
    void returnItem() override {
        if (!getStatus()) {
            cout << "Error: The book '" << getTitle() << "' was not checked out." << endl;
        } else {
            setStatus(false);
            cout << "Success: Book '" << getTitle() << "' returned successfully." << endl;
        }
    }

    // Implementation of displayDetails [cite: 62]
    void displayDetails() override {
        cout << "---------------------------------" << endl;
        cout << "[BOOK] Title: " << getTitle() << endl;
        cout << "       Author: " << getAuthor() << endl;
        cout << "       ISBN: " << ISBN << endl;
        cout << "       Due Date: " << getDueDate() << endl;
        cout << "       Status: " << (getStatus() ? "Checked Out" : "Available") << endl;
        cout << "---------------------------------" << endl;
    }
};

// --- Class: DVD ---
class DVD : public LibraryItem {
private:
    int duration; // Duration in minutes [cite: 58]

public:
    DVD(string t, string a, string d, int dur) : LibraryItem(t, a, d) {
        // Exception Handling: Invalid input logic [cite: 40]
        if (dur <= 0) {
            throw invalid_argument("DVD duration must be positive.");
        }
        duration = dur;
    }

    void checkOut() override {
        if (getStatus()) {
            cout << "Error: The DVD '" << getTitle() << "' is already checked out." << endl;
        } else {
            setStatus(true);
            cout << "Success: DVD '" << getTitle() << "' checked out successfully." << endl;
        }
    }

    void returnItem() override {
        if (!getStatus()) {
            cout << "Error: The DVD '" << getTitle() << "' was not checked out." << endl;
        } else {
            setStatus(false);
            cout << "Success: DVD '" << getTitle() << "' returned successfully." << endl;
        }
    }

    void displayDetails() override {
        cout << "---------------------------------" << endl;
        cout << "[DVD]  Title: " << getTitle() << endl;
        cout << "       Director: " << getAuthor() << endl; // Author field used as Director for DVD
        cout << "       Duration: " << duration << " mins" << endl;
        cout << "       Due Date: " << getDueDate() << endl;
        cout << "       Status: " << (getStatus() ? "Checked Out" : "Available") << endl;
        cout << "---------------------------------" << endl;
    }
};

// --- Class: Magazine ---
class Magazine : public LibraryItem {
private:
    int issueNumber; // Specific attribute [cite: 58]

public:
    Magazine(string t, string a, string d, int issue) : LibraryItem(t, a, d) {
        if (issue <= 0) {
            throw invalid_argument("Issue number must be positive.");
        }
        issueNumber = issue;
    }

    void checkOut() override {
        cout << "Note: Magazines are for library use only. Checking out for 2 hours." << endl;
        setStatus(true);
    }

    void returnItem() override {
        setStatus(false);
        cout << "Success: Magazine '" << getTitle() << "' returned." << endl;
    }

    void displayDetails() override {
        cout << "---------------------------------" << endl;
        cout << "[MAG]  Title: " << getTitle() << endl;
        cout << "       Editor: " << getAuthor() << endl;
        cout << "       Issue #: " << issueNumber << endl;
        cout << "       Due Date: " << getDueDate() << endl;
        cout << "       Status: " << (getStatus() ? "In Use" : "Available") << endl;
        cout << "---------------------------------" << endl;
    }
};

// ==========================================
// 3. MAIN LOGIC & USER INTERACTION [cite: 76]
// ==========================================
int main() {
    // Polymorphism: Array of LibraryItem pointers [cite: 64-65]
    // Using a constant MAX_ITEMS size as suggested by the array syntax in prompt
    const int MAX_ITEMS = 100;
    LibraryItem* libraryItems[MAX_ITEMS]; 
    int itemCount = 0;

    int choice;

    do {
        cout << "\n=== Library Management System ===" << endl;
        cout << "1. Add Book" << endl;
        cout << "2. Add DVD" << endl;
        cout << "3. Add Magazine" << endl;
        cout << "4. Display All Items" << endl;
        cout << "5. Check Out Item" << endl;
        cout << "6. Return Item" << endl;
        cout << "7. Exit" << endl;
        cout << "Enter your choice: ";
        
        if (!(cin >> choice)) {
            // General Exception/Error handling for non-integer menu input [cite: 41]
            cout << "Invalid input! Please enter a number." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(); // Clear newline buffer

        try {
            if (choice >= 1 && choice <= 3) {
                if (itemCount >= MAX_ITEMS) {
                    throw runtime_error("Library catalog is full!");
                }

                string t, a, d;
                cout << "Enter Title: "; getline(cin, t);
                cout << "Enter Author/Creator: "; getline(cin, a);
                cout << "Enter Due Date (YYYY-MM-DD): "; getline(cin, d);

                // Dynamic Memory Allocation [cite: 69]
                if (choice == 1) {
                    string isbn;
                    cout << "Enter ISBN: "; getline(cin, isbn);
                    libraryItems[itemCount++] = new Book(t, a, d, isbn);
                } 
                else if (choice == 2) {
                    int dur;
                    cout << "Enter Duration (mins): "; cin >> dur;
                    libraryItems[itemCount++] = new DVD(t, a, d, dur);
                } 
                else if (choice == 3) {
                    int issue;
                    cout << "Enter Issue Number: "; cin >> issue;
                    libraryItems[itemCount++] = new Magazine(t, a, d, issue);
                }
                cout << "Item added successfully!" << endl;
            }
            else if (choice == 4) {
                if (itemCount == 0) cout << "No items in the library." << endl;
                for (int i = 0; i < itemCount; i++) {
                    // Polymorphism: Calling virtual function [cite: 67]
                    libraryItems[i]->displayDetails();
                }
            }
            else if (choice == 5 || choice == 6) {
                string searchTitle;
                cout << "Enter Title of item: "; getline(cin, searchTitle);
                bool found = false;
                
                for (int i = 0; i < itemCount; i++) {
                    if (libraryItems[i]->getTitle() == searchTitle) {
                        if (choice == 5) libraryItems[i]->checkOut();
                        else libraryItems[i]->returnItem();
                        found = true;
                        break;
                    }
                }
                if (!found) cout << "Item not found." << endl;
            }
        }
        // Exception Handling Catch Blocks [cite: 39-40]
        catch (const invalid_argument& e) {
            cout << "Input Error: " << e.what() << endl;
        }
        catch (const exception& e) {
            cout << "System Error: " << e.what() << endl;
        }

    } while (choice != 7);

    // Memory Management: Release memory [cite: 75]
    for (int i = 0; i < itemCount; i++) {
        delete libraryItems[i];
    }

    cout << "Exiting system. Goodbye!" << endl;
    return 0;
}
