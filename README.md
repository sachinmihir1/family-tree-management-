Family Tree Management System

About the Project

Family Tree Management System is a simple console-based application developed using C programming language.

It helps users create and manage a family tree by adding members, displaying family relationships, and deleting members along with their descendants.

Features

- Create a root member.
- Add child members under any existing member.
- Display the complete family tree.
- Delete a member and all their descendants.
- View parent and child relationships.
- Dynamic memory allocation for creating nodes.

Technologies Used

- C Programming Language
- Structures
- Pointers
- Dynamic Memory Allocation
- Recursion
- Linked List Concepts

Data Structure

This project uses a General Tree data structure.

Each node contains:

- Name of the member
- Parent pointer
- First child pointer
- Next sibling pointer

This representation allows each family member to have multiple children.

How to Run

Requirements

- GCC Compiler
- VS Code or any C compiler
- Windows, Linux, or macOS

Compile

gcc main.c -o family_tree

Run on Windows

family_tree.exe

Run on Linux or macOS

./family_tree

Menu Options

1. Create Root
2. Insert Member
3. Display Family Tree
4. Delete Member
5. View Relations
6. Exit

Project Structure

Family-Tree-Management/
│
├── main.c
└── README.md

Author

Developed as a C Programming project.

License

This project is available for educational purposes.