
#include <stdio.h>
#include "lexer.h"



int main()
{
    char filename[100];

    printf("Enter the C file name: ");
    scanf("%99s", filename);

    analyze_file(filename);

    return 0;
}
