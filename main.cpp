#include <iostream>
#include <cstring>
#include <iomanip>
#include <string>

using namespace std;

const int MAX_STUDENTS = 20;
const int MAX_BOOKS = 15;
const int MAX_NAME_LENGTH = 50;
const char PASSWORD[] = "password";

struct Student {
    int roll;
    char name[MAX_NAME_LENGTH];
    double balance;
};

struct Book {
    char title[MAX_NAME_LENGTH];
    char author[MAX_NAME_LENGTH];
    int isbn;
    bool available;
    int borrower_roll;
};

Student students[MAX_STUDENTS];
Book books[MAX_BOOKS];
int student_count = 0;
int book_count = 0;

void create_account();
void display(int roll);
void deposit_amount(int roll, double amount);
void issue_item(int roll);
void return_book(int roll);
void add_book();
void edit_book();
void view_books();
void list_students();
void admin_menu();
void student_menu();
int find_student(int roll);
int find_book(int isbn);
void read_text(const char *prompt, char dest[]);

int main() {
    int option;
    string password;

    while (true) {
        cout << "\nLogin as:\n1. Admin\n2. Student\n0. Exit\n";
        cin >> option;

        if (option == 0) {
            break;
        }
        if (option != 1 && option != 2) {
            cout << "Invalid option.\n";
            continue;
        }

        cout << "Enter password: ";
        cin >> password;
        if (password != PASSWORD) {
            cout << "Incorrect password.\n";
            continue;
        }

        if (option == 1) {
            admin_menu();
        } else {
            student_menu();
        }
    }

    return 0;
}

void admin_menu() {
    while (true) {
        int option;
        cout << "\nAdmin options:\n"
             << "1. Add book\n"
             << "2. Edit book\n"
             << "3. View book status\n"
             << "4. View enrolled students\n"
             << "5. View student balance\n"
             << "0. Back\n";
        cin >> option;

        if (option == 0) {
            return;
        }

        switch (option) {
            case 1:
                add_book();
                break;
            case 2:
                edit_book();
                break;
            case 3:
                view_books();
                break;
            case 4:
                list_students();
                break;
            case 5: {
                int roll;
                cout << "Enter student roll number: ";
                cin >> roll;
                display(roll);
                break;
            }
            default:
                cout << "Invalid option.\n";
                break;
        }
    }
}

void student_menu() {
    int roll;
    cout << "Enter your roll number: ";
    cin >> roll;

    if (find_student(roll) == -1) {
        int option;
        cout << "Student not found. Create an account? (1. Yes / 2. No): ";
        cin >> option;
        if (option == 1) {
            create_account();
        }
        return;
    }

    while (true) {
        int option;
        cout << "\nStudent options:\n"
             << "1. View balance\n"
             << "2. Deposit amount\n"
             << "3. Issue item\n"
             << "4. Return book\n"
             << "0. Back\n";
        cin >> option;

        if (option == 0) {
            return;
        }

        switch (option) {
            case 1:
                display(roll);
                break;
            case 2: {
                double amount;
                cout << "Enter the amount to deposit: ";
                cin >> amount;
                deposit_amount(roll, amount);
                break;
            }
            case 3:
                issue_item(roll);
                break;
            case 4:
                return_book(roll);
                break;
            default:
                cout << "Invalid option.\n";
                break;
        }
    }
}

void read_text(const char *prompt, char dest[]) {
    cout << prompt;
    cin.ignore();
    cin.getline(dest, MAX_NAME_LENGTH);
}

void create_account() {
    if (student_count >= MAX_STUDENTS) {
        cout << "Student limit reached. Cannot create more accounts.\n";
        return;
    }

    int roll;
    char name[MAX_NAME_LENGTH];
    double deposit;

    cout << "Enter roll number (BBRRRR format): ";
    cin >> roll;
    if (find_student(roll) != -1) {
        cout << "Account already exists for this roll number.\n";
        return;
    }

    read_text("Enter student first name: ", name);

    cout << "Enter initial deposit amount: ";
    cin >> deposit;
    if (deposit < 0) {
        cout << "Deposit cannot be negative.\n";
        return;
    }

    students[student_count].roll = roll;
    strcpy(students[student_count].name, name);
    students[student_count].balance = deposit;
    student_count++;
    cout << "Account created.\n";
}

void display(int roll) {
    int index = find_student(roll);
    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }

    cout << "Roll No: " << students[index].roll << endl;
    cout << "Name: " << students[index].name << endl;
    cout << "Balance: $" << fixed << setprecision(2) << students[index].balance << endl;
}

void deposit_amount(int roll, double amount) {
    int index = find_student(roll);
    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }
    if (amount <= 0) {
        cout << "Deposit must be greater than 0.\n";
        return;
    }

    students[index].balance += amount;
    cout << "New balance: $" << fixed << setprecision(2) << students[index].balance << endl;
}

void issue_item(int roll) {
    int index = find_student(roll);
    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }

    int shown = 0;
    int book_index[MAX_BOOKS];

    cout << "Available books:\n";
    for (int i = 0; i < book_count; i++) {
        if (!books[i].available) {
            continue;
        }
        book_index[shown] = i;
        shown++;
        cout << shown << ". " << books[i].title
             << " by " << books[i].author
             << " (ISBN: " << books[i].isbn << ")\n";
    }

    if (shown == 0) {
        cout << "No books available.\n";
        return;
    }

    int choice;
    cout << "Enter the number of the book you want to issue (0 to cancel): ";
    cin >> choice;

    if (choice == 0) {
        return;
    }
    if (choice < 1 || choice > shown) {
        cout << "Invalid book number.\n";
        return;
    }

    int selected = book_index[choice - 1];
    books[selected].available = false;
    books[selected].borrower_roll = students[index].roll;
    cout << "Book issued successfully.\n";
}

void return_book(int roll) {
    int index = find_student(roll);
    if (index == -1) {
        cout << "Student not found.\n";
        return;
    }

    int shown = 0;
    int book_index[MAX_BOOKS];

    cout << "Books you have issued:\n";
    for (int i = 0; i < book_count; i++) {
        if (books[i].borrower_roll != students[index].roll) {
            continue;
        }
        book_index[shown] = i;
        shown++;
        cout << shown << ". " << books[i].title
             << " by " << books[i].author
             << " (ISBN: " << books[i].isbn << ")\n";
    }

    if (shown == 0) {
        cout << "You have no books to return.\n";
        return;
    }

    int choice;
    cout << "Enter the number of the book to return (0 to cancel): ";
    cin >> choice;

    if (choice == 0) {
        return;
    }
    if (choice < 1 || choice > shown) {
        cout << "Invalid book number.\n";
        return;
    }

    int selected = book_index[choice - 1];
    books[selected].available = true;
    books[selected].borrower_roll = -1;
    cout << "Book returned successfully.\n";
}

void list_students() {
    if (student_count == 0) {
        cout << "No students enrolled.\n";
        return;
    }

    for (int i = 0; i < student_count; i++) {
        cout << students[i].roll << " - " << students[i].name
             << " - Balance: $" << fixed << setprecision(2) << students[i].balance << endl;
    }
}

int find_student(int roll) {
    for (int i = 0; i < student_count; i++) {
        if (students[i].roll == roll) {
            return i;
        }
    }
    return -1;
}

int find_book(int isbn) {
    for (int i = 0; i < book_count; i++) {
        if (books[i].isbn == isbn) {
            return i;
        }
    }
    return -1;
}

void add_book() {
    if (book_count >= MAX_BOOKS) {
        cout << "Book limit reached. Cannot add more books.\n";
        return;
    }

    char title[MAX_NAME_LENGTH];
    char author[MAX_NAME_LENGTH];
    int isbn;

    read_text("Enter book title: ", title);
    cout << "Enter book author: ";
    cin.getline(author, MAX_NAME_LENGTH);

    cout << "Enter book ISBN: ";
    cin >> isbn;
    if (find_book(isbn) != -1) {
        cout << "A book with this ISBN already exists.\n";
        return;
    }

    strcpy(books[book_count].title, title);
    strcpy(books[book_count].author, author);
    books[book_count].isbn = isbn;
    books[book_count].available = true;
    books[book_count].borrower_roll = -1;
    book_count++;
    cout << "Book added.\n";
}

void edit_book() {
    int isbn;
    cout << "Enter book ISBN to edit: ";
    cin >> isbn;

    int index = find_book(isbn);
    if (index == -1) {
        cout << "Book not found.\n";
        return;
    }

    cout << "Current book title: " << books[index].title << endl;
    read_text("Enter new book title: ", books[index].title);

    cout << "Current book author: " << books[index].author << endl;
    cout << "Enter new book author: ";
    cin.getline(books[index].author, MAX_NAME_LENGTH);

    cout << "Book details updated.\n";
}

void view_books() {
    if (book_count == 0) {
        cout << "No books in the library.\n";
        return;
    }

    for (int i = 0; i < book_count; i++) {
        cout << "Title: " << books[i].title << endl;
        cout << "Author: " << books[i].author << endl;
        cout << "ISBN: " << books[i].isbn << endl;
        if (books[i].available) {
            cout << "Available: Yes" << endl << endl;
        } else {
            cout << "Available: No (borrowed by roll " << books[i].borrower_roll << ")" << endl << endl;
        }
    }
}
