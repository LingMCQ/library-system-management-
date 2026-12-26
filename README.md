# Library Management System

A console program for a small library. An admin manages books and looks up students. A student creates an account, deposits money, borrows a book, and returns it.

Accounts and books stay in memory. Closing the program clears them.

## Build and run

From this folder, with g++ installed:

```bash
g++ -std=c++17 -Wall -Wextra -o output/main.exe main.cpp
output/main.exe
```

## Login

Both roles use the password `password`.

1. Admin
2. Student
0. Exit

## Admin

1. Add a book (title, author, ISBN). ISBN must be unique.
2. Edit a book's title and author by ISBN.
3. View every book, including who borrowed it.
4. View enrolled students.
5. View one student's balance by roll number.
0. Back to login.

## Student

Enter a roll number. If it is new, the program can create an account: roll number, first name, and a starting balance (0 or more).

1. View balance
2. Deposit an amount greater than 0
3. Issue a book from the numbered list of available books
4. Return a book from the numbered list of books this student has out
0. Back to login

Enter `0` at an issue or return prompt to cancel. A number outside the printed list is rejected.

## Limits

| Item | Limit |
| --- | --- |
| Students | 20 |
| Books | 15 |
| Name, title, or author | 49 characters |

The library starts with no books. An admin adds them.
