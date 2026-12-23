%code requires {
    #include "node.h"
}
%{
#include <stdio.h>
#include <stdlib.h>
#include "node.h"

int yylex(void);
void yyerror(const char *message);
extern int yylineno;
Ast *g_program = NULL;
%}

%define parse.error verbose
%union {
    int number;
    char *name;
    Ast *node;
}
%token INPUT LET PRINT
%token <number> NUMBER
%token <name> IDENT
%type <node> program statements statement expression term primary
%start program
%%
program:
    statements                  { g_program = $1; $$ = $1; }
    ;
statements:
    %empty                      { $$ = NULL; }
    | statements statement      { $$ = ast_append($1, $2); }
    ;
statement:
      INPUT IDENT ';'           { $$ = ast_input($2); free($2); }
    | LET IDENT '=' expression ';'
                                 { $$ = ast_let($2, $4); free($2); }
    | PRINT expression ';'      { $$ = ast_print($2); }
    ;
expression:
      expression '+' term       { $$ = ast_binary('+', $1, $3); }
    | expression '-' term       { $$ = ast_binary('-', $1, $3); }
    | term                      { $$ = $1; }
    ;
term:
      term '*' primary          { $$ = ast_binary('*', $1, $3); }
    | primary                   { $$ = $1; }
    ;
primary:
      NUMBER                    { $$ = ast_number($1); }
    | IDENT                     { $$ = ast_variable($1); free($1); }
    | '(' expression ')'        { $$ = $2; }
    ;
%%
void yyerror(const char *message) {
    fprintf(stderr, "syntax error at line %d: %s\n", yylineno, message);
}
