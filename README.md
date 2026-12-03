# Address Book Management System in C

## 📌 Project Overview

The **Address Book Management System** is a console-based application developed using C programming. It helps users manage their contact information efficiently by providing operations such as creating, searching, editing, deleting, sorting, and storing contacts.

The project uses structures, arrays, string manipulation, and file handling concepts to organize and manage contact details.

## 🚀 Features

- **Create Contact:** Add a new contact with name, phone number, and email address.
- **Search Contact:** Find contacts using name, phone number, or email.
- **Edit Contact:** Modify existing contact information.
- **Delete Contact:** Remove unwanted contacts with confirmation.
- **Display Contacts:** View all saved contacts.
- **Sort Contacts:** Sort contacts based on:
  - Name
  - Phone Number
  - Email Address
- **Input Validation:** Validate names, phone numbers, and email input.
- **File Storage:** Save contact details into a file and retrieve them when the application starts.
- **Maximum Contact Limit:** Supports up to 100 contacts.

## 🛠️ Technologies Used

- Programming Language: C
- Compiler: GCC
- Data Structure: Array of Structures
- File Handling: `fopen()`, `fwrite()`, `fread()`, `fclose()`
- String Handling: `strcmp()`, `strstr()`, `strcpy()`, `strcasecmp()`
- Sorting Algorithm: Bubble Sort

## 📂 Project Structure

```text
AddressBook-Project/
│
├── main.c          # Main program and menu-driven interface
├── contact.c       # Contact management operations
├── contact.h       # Contact structure and function declarations
├── file.c          # File saving and loading operations
├── file.h          # File handling function declarations
├── populate.c      # Sample contact data
├── populate.h      # Population function declaration
├── contacts.txt    # Contact data storage file
└── README.md       # Project documentation
```

## ⚙️ How to Compile

Make sure GCC is installed on your system.

Open the terminal in the project directory and execute:

```bash
gcc *.c
```

## ▶️ How to Run

**Linux / Ubuntu:**

```bash
./addressbook
```

**Windows:**

```bash
addressbook.exe
```

## 📋 Application Menu

```text
Address Book Menu:

1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Save contacts
7. Exit

Enter your choice:
```

## 💻 Sample Contact Details

```text
Enter the name  : Praveen Kumar
Enter the phone : 9876543210
Enter the e-mail: praveen@gmail.com
```

## 🧠 Concepts Learned

Through this project, I gained practical experience in:

- Structures and arrays in C
- Modular programming using multiple source files
- Functions and pointers
- String manipulation and comparison
- Input validation
- Searching and sorting techniques
- File handling and data persistence
- Menu-driven application development

## 🔮 Future Enhancements

- Prevent duplicate phone numbers and email addresses.
- Improve email validation.
- Add password-based authentication.
- Implement dynamic memory allocation.
- Add a graphical user interface.
- Improve input handling and error management.

## 👨‍💻 Author

**Praveen Kumar S.**

GitHub: [Praveen-Kumar-06](https://github.com/Praveen-Kumar-06)

---

⭐ If you find this project useful, feel free to explore the repository and share your feedback.

