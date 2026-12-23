#ifndef PARSESEED_NODE_H
#define PARSESEED_NODE_H

typedef enum {
    AST_INPUT,
    AST_LET,
    AST_PRINT,
    AST_NUMBER,
    AST_VARIABLE,
    AST_BINARY
} AstKind;

typedef struct Ast {
    AstKind kind;
    int value;
    char op;
    char *name;
    struct Ast *left;
    struct Ast *right;
    struct Ast *next;
} Ast;

Ast *ast_input(const char *name);
Ast *ast_let(const char *name, Ast *value);
Ast *ast_print(Ast *value);
Ast *ast_number(int value);
Ast *ast_variable(const char *name);
Ast *ast_binary(char op, Ast *left, Ast *right);
Ast *ast_append(Ast *list, Ast *statement);
void ast_display(const Ast *program);
int ast_execute(const Ast *program);
void ast_destroy(Ast *program);

#endif
