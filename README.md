*This project has been created as part of the 42 advanced curriculum by rrichard*

# ReadySetBoole

![C++14](https://img.shields.io/badge/C%2B%2B-14-00599C?logo=c%2B%2B&logoColor=white)

## Description

This project is an introduction to boolean algebra, in which I was required to learn the fundamentals of hardware-level bitwise arithmetic, symbolic AST manipulation and SAT solving. The entire project is written from scratch with no external mathematical libraries. Starting from a basic adder using only bitwise gates, to constructing an abstract syntax tree to transform formulas into different forms using De Morgan's boolean laws, this project allowed me to go even lower, almost in the thought process of the actual processors.

## Instructions

**Requirements:** C++14 compiler

Each exercise comes with an ex*.cpp testing the exercise implementation.

### Build with Make
```bash
make        # builds every ex*.cpp (-Wall -Wextra -Werror -std=c++14)
make clean  # removes object files
make fclean # removes objects and binary
make re     # full rebuild
```

### Run & Test
```bash
./bin/ex00  # or any ex00 - ex11
```

## Resources

### Docs

https://en.cppreference.com/

### AI USAGE

AI was used for pretty printing the AST horizontally, and for documenting some functions.

## Technical choices

The Abstract Syntax Tree was implemented using recursive descent and smart pointers from C++11 and smart pointers creation via `std::make_unique` from C++14. The use of recursion to create the tree makes it very intuitive to understand the precedence of every operator, as every recursion level describes a precedence. Using smart pointers avoids manual memory management, effectively reducing cases of memory leaks. Since each node has a single owner, `std::unique_ptr` is the only case of smart pointer in this project.

## Example

### Ex05 Transformation to Negation Normal Form with AST Visualizer
```bash
$ ./bin/ex05 "AB="
┌── B
=
└── A
----------
    ┌── !
    │   └── B
┌── &
│   └── !
│       └── A
|
│   ┌── B
└── &
    └── A
AB&A!B!&|
```