C++ Calculator

A small single-file calculator implementing an infix expression parser (shunting-yard) and RPN evaluator.

Features
- Operators: +, -, *, /, ^ (power)
- Parentheses: ( )
- Unary minus and unary plus
- Floating point numbers

Build (Windows PowerShell)

Ensure you have a C++ compiler (g++ from MinGW or MSVC's cl). Example with g++:

```powershell
# compile
g++ -std=c++17 -O2 -o calc.exe "main.cpp"

# run
./calc.exe
```

Usage

Run the program and type expressions, one per line. Empty line or Ctrl+D to quit.

Examples
- 1 + 2 * 3
- (2+3)^2 / 5
- -3 + 4

Notes
This is a compact educational example. It doesn't support functions (sin, cos) or variables.