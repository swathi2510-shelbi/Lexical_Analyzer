LEXICAL ANALYZER
*===============*

OBJECTIVE:
To develop a Lexical Analyzer in C that reads a source
code file, identifies different tokens, and detects
basic lexical errors.

------------------------------------------------------------------------

FEATURES:

1. Identifies keywords and identifiers.
2. Identifies integer and decimal constants.
3. Identifies operators and special symbols.
4. Identifies string and character constants.
5. Identifies single-line and multi-line comments.
6. Identifies preprocessor directives.
7. Detects basic lexical errors such as invalid characters
   and unterminated string literals.

------------------------------------------------------------------------

FILES USED:

1. main.c  - Contains the main function and gets the input filename.
2. lexer.c - Contains the lexical analysis implementation.
3. lexer.h - Contains the function declaration.
4. sample.c - Contains sample C code for testing.

------------------------------------------------------------------------

COMPILATION:

gcc main.c lexer.c -o lexer

EXECUTION:

./lexer

Enter the C source filename when prompted.
Example: sample.c

------------------------------------------------------------------------

SAMPLE OUTPUT:

Enter the C file name: sample.c

KEYWORD : int
IDENTIFIER : main
SPECIAL SYMBOL : (
SPECIAL SYMBOL : )
OPERATOR : =
CONSTANT : 20
SPECIAL SYMBOL : ;

LEXICAL ERROR:
Invalid character '@'
Unterminated string literal
