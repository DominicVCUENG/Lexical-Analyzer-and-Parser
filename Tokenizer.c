#include "Tokenizer.h"

_Bool tokenizer(struct lexics *aLex, int *numLex, FILE *inf) {

char currentLine[LEXEME_MAX];
char fulline[LEXEME_MAX];
char tmparr[LEXEME_MAX];

int i, count, countlex, c;

while ( fgets(currentLine, MY_CHAR_MAX, inf) != NULL ) {

for(i=0; i<LEXEME_MAX; i++) {
    if( currentLine[i] == '\n' || currentLine[i] == '\0'){
    fulline[i] = '\0';
    break;
    }
    fulline[i] = currentLine[i];
    count++;
}

for(i=0; i<count; i++){

if( !isalnum(fulline[i]) && c > 0 && isalnum(tmparr[c-1]) ){
    tmparr[c] = '\0';
    strcpy(aLex[countlex].lexeme, tmparr);
    countlex++;
    c = 0;
    if( isspace(fulline[i]) ) {
        continue;
    }

}

if ( !isalnum(fulline[i]) && !isspace(fulline[i]) ) {

    if( (fulline[i] == '!' || fulline[i] == '=' ) && fulline[i+1] == '=' ) {
        tmparr[c] = fulline[i];
        tmparr[c+1] = fulline[i+1];
        tmparr[c+2] = '\0';
        strcpy(aLex[countlex].lexeme, tmparr);
        countlex++;
        c = 0;
        i++;
        continue;
    }

    else {
        tmparr[c] = fulline[i];
        tmparr[c+1] = '\0';
        strcpy(aLex[countlex].lexeme, tmparr);
        countlex++;
        c = 0;
        continue;
    }

}

if (isalnum(fulline[i])) {
    tmparr[c] = fulline[i];
    c++;
    continue;
}

}


memset(fulline, '\0', sizeof(LEXEME_MAX));
memset(currentLine, '\0', sizeof(LEXEME_MAX));
memset(tmparr, '\0', sizeof(LEXEME_MAX));
count = 0;
c = 0;
}

*numLex = countlex;


char plussign[] = "+";
char starsign[] = "*";
char notequal[] = "!=";
char isequal[] = "==";
char modsign[] = "%";

char leftparent[] = "(";
char rightparent[] = ")";
char leftbrack[] = "{";
char rightbrack[] = "}";
char equalsign[] = "=";
char commasign[] = ",";
char semicol[] = ";";
char whilekey[] = "while";
char returnkey[] = "return";

char vartypevoid[] = "void";
char vartypeint[] = "int";


for(i=0;i<countlex;i++){

    if (
    strcmp(aLex[i].lexeme, plussign) == 0 ||
    strcmp(aLex[i].lexeme, starsign) == 0 ||
    strcmp(aLex[i].lexeme, notequal) == 0 ||
    strcmp(aLex[i].lexeme, isequal) == 0 ||
    strcmp(aLex[i].lexeme, modsign) == 0
    ){
    aLex[i].token = BINOP;
    continue;
    }

    if ( strcmp(aLex[i].lexeme, leftparent) == 0){
    aLex[i].token = LEFT_PARENTHESIS;
    continue;
    }

    if ( strcmp(aLex[i].lexeme, rightparent) == 0){
    aLex[i].token = RIGHT_PARENTHESIS;
    continue;
    }

    if ( strcmp(aLex[i].lexeme, leftbrack) == 0){
    aLex[i].token = LEFT_BRACKET;
    continue;
    }

    if ( strcmp(aLex[i].lexeme, rightbrack) == 0){
    aLex[i].token = RIGHT_BRACKET;
    continue;
    }

    if ( strcmp(aLex[i].lexeme, equalsign) == 0){
    aLex[i].token = EQUAL;
    continue;
    }

    if ( strcmp(aLex[i].lexeme, commasign) == 0){
    aLex[i].token = COMMA;
    continue;
    }

    if ( strcmp(aLex[i].lexeme, semicol) == 0){
    aLex[i].token = EOL;
    continue;
    }

    if ( strcmp(aLex[i].lexeme, whilekey) == 0){
    aLex[i].token = WHILE_KEYWORD;
    continue;
    }

    if ( strcmp(aLex[i].lexeme, returnkey) == 0){
    aLex[i].token = RETURN_KEYWORD;
    continue;
    }

    if ( strcmp(aLex[i].lexeme, vartypeint) == 0 ||
    strcmp(aLex[i].lexeme, vartypevoid) == 0
    ){
    aLex[i].token = VARTYPE;
    continue;
    }

    if ( validNumber(aLex[i].lexeme) ){
    aLex[i].token = NUMBER;
    continue;
    }

    if ( validIdentifier(aLex[i].lexeme) ){
    aLex[i].token = IDENTIFIER;
    continue;
    }

}

return TRUE;
}