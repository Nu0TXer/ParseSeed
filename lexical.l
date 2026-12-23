%option noyywrap yylineno noinput nounput
%{
#include "syntax.tab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern int show_tokens;

static int emit(int token, const char *category);
%}
%%
"input"                 { return emit(INPUT, "KEYWORD"); }
"let"                   { return emit(LET, "KEYWORD"); }
"print"                 { return emit(PRINT, "KEYWORD"); }
[0-9]+                  { yylval.number = atoi(yytext); return emit(NUMBER, "INTEGER"); }
[a-zA-Z_][a-zA-Z0-9_]*  {
                            yylval.name = (char *)malloc((size_t)yyleng + 1);
                            if (!yylval.name) { perror("malloc"); exit(EXIT_FAILURE); }
                            memcpy(yylval.name, yytext, (size_t)yyleng + 1);
                            return emit(IDENT, "IDENTIFIER");
                        }
[-+*()=;]                { return emit((unsigned char)yytext[0], "OP/PUNC"); }
[ \t\r\n]+               { /* ignore whitespace, yylineno is updated by flex */ }
"//"[^\n]*              { /* ignore a single-line comment */ }
.                       {
                            fprintf(stderr, "lexical error at line %d: invalid character '%s'\n", yylineno, yytext);
                            exit(EXIT_FAILURE);
                        }
%%
static int emit(int token, const char *category) {
    if (show_tokens) printf("%-6d %-12s %s\n", yylineno, category, yytext);
    return token;
}
