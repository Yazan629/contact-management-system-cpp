# Contact Management System

A clean, console-based contact manager written in C++. It allows users to manage a personal address book with real-time input validation and persistent file storage.

## 🚀 Features

- **Add contacts:** Validates names, checks for unique emails via Regex, and enforces a minimum phone length (5 digits).
- **Search contacts:** Quick lookup by name or phone number (case-insensitive).
- **Edit contacts:** Modify existing entries with full real-time re-validation.
- **Delete contacts:** Safe deletion with a confirmation prompt.
- **Sort contacts:** Automatically sorts all entries alphabetically by name.
- **File Storage:** Saves data automatically to a local text file (`contacts.txt`).
- **Loop Protection:** Clears streams (`cin.clear()`) to prevent infinite error loops.

## 🛠 Technologies

- **Language:** C++ (Standard: C++11 or higher)
- **Data Structure:** `std::vector` (dynamic memory management)
- **File Handling:** `std::ifstream` & `std::ofstream`
- **Validation:** `std::regex` for standard email formats

## 💻 How to Run

### Compile:

```sh
g++ -std=c++11 main.cpp -o contacts
```

### Run:

```sh                   
./contacts
```

## 📂 Storage Format

Data is stored in `contacts.txt` using a clean, line-separated format:
``` text 
[Name]
[Phone Number]
[Email]
```