#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <regex.h>
#include "Givens.h"
#include "Tokenizer.h"
#include "Parser.h"

int main() {
    FILE *infile = NULL; 
    char filename[MY_CHAR_MAX];  

    while (infile == NULL) {  
        printf("Enter filename: ");  
        scanf("%s", filename);
        infile = fopen(filename, "r");
        if (infile == NULL) { 
            printf("ERROR: file %s cannot be opened\n", filename);
        }
    }

    struct lexics allLexics[1024];
    int numberOfLexics = 0;
    if (!tokenize(allLexics, &numberOfLexics, infile)) {
        printf("Tokenization failed.\n");
        return 1;
    }

    printf("Number of lexemes: %d\n", numberOfLexics);
    printf("Lexemes: ");
    for (int i = 0; i < numberOfLexics; i++) {
        printf("%s  ", allLexics[i].lexeme);
    }
    printf("\nTokens: ");
    for (int i = 0; i < numberOfLexics; i++) {
        printf("%s  ", tokenEnumToString(allLexics[i].token));
    }
    printf("\n");

    printf("Did parse: %d\n", parser(allLexics, numberOfLexics));

    fclose(infile);
    return 0;
}

const char* tokenEnumToString(enum token aToken) {
    switch (aToken) {
        case LEFT_PARENTHESIS: return "LEFT_PARENTHESIS";
        case RIGHT_PARENTHESIS: return "RIGHT_PARENTHESIS";
        case LEFT_BRACKET: return "LEFT_BRACKET";
        case RIGHT_BRACKET: return "RIGHT_BRACKET";
        case WHILE_KEYWORD: return "WHILE_KEYWORD";
        case RETURN_KEYWORD: return "RETURN_KEYWORD";
        case EQUAL: return "EQUAL";
        case COMMA: return "COMMA";
        case EOL: return "EOL";
        case VARTYPE: return "VARTYPE";
        case IDENTIFIER: return "IDENTIFIER";
        case BINOP: return "BINOP";
        case NUMBER: return "NUMBER";
        default: return "ERROR-INVALID_TOKEN";
    }
}
