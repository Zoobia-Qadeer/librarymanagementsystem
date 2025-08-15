#include <fstream>
#include <iostream>
#include <string>
using namespace std;

class bookshop {
public:
    void control_menu();
    void add_book();
    void show_book();
    void check_book();
    void update_book();
    void del_book();
};

class eBook : public bookshop {
public:
    void read_eBook();
    void print_eBookInfo();
};

class audioBook : public bookshop {
public:
    void listen_audioBook();
    void print_audioBookInfo();
};

// eBook methods
void eBook::read_eBook() {
    cout << "Reading the eBook..." << endl;
}

void eBook::print_eBookInfo() {
    cout << "\n=== eBook Information ===" << endl;
    show_book();
    cout << "Additional eBook-specific info goes here.\n";
}

// audioBook methods
void audioBook::listen_audioBook() {
    cout << "Listening to the Audio Book..." << endl;
}

void audioBook::print_audioBookInfo() {
    cout << "\n=== Audio Book Information ===" << endl;
    show_book();
    cout << "Additional audioBook-specific info goes here.\n";
}

// bookshop methods
void bookshop::control_menu() {
    cout << "\n1. ADD BOOK";
    cout << "\n2. DISPLAY BOOKS";
    cout << "\n3. CHECK PARTICULAR BOOK";
    cout << "\n4. UPDATE BOOK";
    cout << "\n5. DELETE BOOK";
    cout << "\n6. EXIT";
}

void bookshop::add_book() {
    fstream file;
    int no_copy;
    string b_name, a_name, b_id;
    cout << "\nBook ID : ";
    cin >> b_id;
    cout << "Book Name : ";
    cin >> b_name;
    cout << "Author Name : ";
    cin >> a_name;
    cout << "No. of Books : ";
    cin >> no_copy;
    file.open("D://book.txt", ios::out | ios::app);
    file << " " << b_id << " " << b_name << " " << a_name << " " << no_copy << "\n";
    file.close();
}

void bookshop::show_book() {
    fstream file;
    int no_copy;
    string b_name, b_id, a_name;
    file.open("D://book.txt", ios::in);
    if (!file) {
        cout << "File Opening Error!";
        return;
    }
    cout << "\nBook ID\tBook\tAuthor\tNo. of Books\n";
    file >> b_id >> b_name >> a_name >> no_copy;
    while (!file.eof()) {
        cout << b_id << "\t" << b_name << "\t" << a_name << "\t" << no_copy << "\n";
        file >> b_id >> b_name >> a_name >> no_copy;
    }
    file.close();
}

void bookshop::check_book() {
    fstream file;
    int no_copy, count = 0;
    string b_id, b_name, a_name, b_idd;
    cout << "\nEnter Book ID to check: ";
    cin >> b_idd;
    file.open("D://book.txt", ios::in);
    if (!file) {
        cout << "File Opening Error!";
        return;
    }
    file >> b_id >> b_name >> a_name >> no_copy;
    while (!file.eof()) {
        if (b_idd == b_id) {
            cout << "\nBook Found:\n";
            cout << "ID: " << b_id << ", Name: " << b_name << ", Author: " << a_name << ", Copies: " << no_copy << "\n";
            count++;
            break;
        }
        file >> b_id >> b_name >> a_name >> no_copy;
    }
    if (count == 0)
        cout << "Book ID Not Found.\n";
    file.close();
}

void bookshop::update_book() {
    fstream file, file1;
    int no_copy, no_co, count = 0;
    string b_name, b_na, a_name, a_na, b_idd, b_id;
    cout << "\nEnter Book ID to update: ";
    cin >> b_id;
    file.open("D://book.txt", ios::in);
    file1.open("D://book1.txt", ios::out | ios::app);
    if (!file) {
        cout << "File Opening Error!";
        return;
    }
    file >> b_idd >> b_name >> a_name >> no_copy;
    while (!file.eof()) {
        if (b_id == b_idd) {
            cout << "\nNew Book Name: ";
            cin >> b_na;
            cout << "New Author Name: ";
            cin >> a_na;
            cout << "New No. of Books: ";
            cin >> no_co;
            file1 << " " << b_id << " " << b_na << " " << a_na << " " << no_co << "\n";
            count++;
        } else
            file1 << " " << b_idd << " " << b_name << " " << a_name << " " << no_copy << "\n";
        file >> b_idd >> b_name >> a_name >> no_copy;
    }
    if (count == 0)
        cout << "Book ID Not Found.\n";
    file.close();
    file1.close();
    remove("D://book.txt");
    rename("D://book1.txt", "D://book.txt");
}

void bookshop::del_book() {
    fstream file, file1;
    int no_copy, count = 0;
    string b_id, b_idd, b_name, a_name;
    cout << "\nEnter Book ID to delete: ";
    cin >> b_id;
    file.open("D://book.txt", ios::in);
    file1.open("D://book1.txt", ios::out | ios::app);
    if (!file) {
        cout << "File Opening Error!";
        return;
    }
    file >> b_idd >> b_name >> a_name >> no_copy;
    while (!file.eof()) {
        if (b_id != b_idd)
            file1 << " " << b_idd << " " << b_name << " " << a_name << " " << no_copy << "\n";
        else
            count++;
        file >> b_idd >> b_name >> a_name >> no_copy;
    }
    if (count == 0)
        cout << "Book ID Not Found.\n";
    else
        cout << "Book Deleted Successfully.\n";
    file.close();
    file1.close();
    remove("D://book.txt");
    rename("D://book1.txt", "D://book.txt");
}

// Main function
int main() {
    eBook ebook;
    audioBook audiobook;
    int choice;
    char typeChoice;

    while (true) {
        cout << "\nSelect type of book:\n";
        cout << "E - eBook\nA - AudioBook\nX - Exit\n";
        cout << "Enter choice: ";
        cin >> typeChoice;

        if (typeChoice == 'X' || typeChoice == 'x')
            break;

        bookshop* selectedBook = nullptr;
        if (typeChoice == 'E' || typeChoice == 'e')
            selectedBook = &ebook;
        else if (typeChoice == 'A' || typeChoice == 'a')
            selectedBook = &audiobook;
        else {
            cout << "Invalid choice!\n";
            continue;
        }

        selectedBook->control_menu();
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            selectedBook->add_book();
            break;
        case 2:
            if (typeChoice == 'E' || typeChoice == 'e')
                ebook.print_eBookInfo();
            else
                audiobook.print_audioBookInfo();
            break;
        case 3:
            selectedBook->check_book();
            break;
        case 4:
            selectedBook->update_book();
            break;
        case 5:
            selectedBook->del_book();
            break;
        case 6:
            exit(0);
        default:
            cout << "INVALID CHOICE\n";
        }
    }
    return 0;
}

