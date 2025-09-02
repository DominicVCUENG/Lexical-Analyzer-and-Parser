#ifndef PARSER_H
#define PARSER_H

#include "Givens.h"

static int consume = 0;

_Bool parser(struct lexics *someLexics, int numberOfLexics);
_Bool parseFunction(struct lexics *someLexics);
_Bool parseHeader(struct lexics *someLexics);
_Bool parseArgdecl(struct lexics *someLexics);
_Bool parseBody(struct lexics *someLexics);
_Bool parseStatement(struct lexics *someLexics);
_Bool parseAssignment(struct lexics *someLexics);
_Bool parseWhile(struct lexics *someLexics);
_Bool parseReturn(struct lexics *someLexics);
_Bool parseExpression(struct lexics *someLexics);
_Bool parseTerm(struct lexics *someLexics);
_Bool parseFactor(struct lexics *someLexics);

#endif
