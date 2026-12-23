#include "node.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static Ast *create(AstKind kind) {
    Ast *n = (Ast *)calloc(1, sizeof(*n));
    if (!n) { perror("calloc"); exit(EXIT_FAILURE); }
    n->kind = kind;
    return n;
}

static char *copy_string(const char *text) {
    size_t length = strlen(text) + 1;
    char *copy = (char *)malloc(length);
    if (!copy) { perror("malloc"); exit(EXIT_FAILURE); }
    memcpy(copy, text, length);
    return copy;
}

Ast *ast_input(const char *name) {
    Ast *n = create(AST_INPUT);
    n->name = copy_string(name);
    return n;
}
Ast *ast_let(const char *name, Ast *value) {
    Ast *n = create(AST_LET);
    n->name = copy_string(name);
    n->left = value;
    return n;
}
Ast *ast_print(Ast *value) {
    Ast *n = create(AST_PRINT);
    n->left = value;
    return n;
}
Ast *ast_number(int value) {
    Ast *n = create(AST_NUMBER);
    n->value = value;
    return n;
}
Ast *ast_variable(const char *name) {
    Ast *n = create(AST_VARIABLE);
    n->name = copy_string(name);
    return n;
}
Ast *ast_binary(char op, Ast *left, Ast *right) {
    Ast *n = create(AST_BINARY);
    n->op = op;
    n->left = left;
    n->right = right;
    return n;
}
Ast *ast_append(Ast *list, Ast *statement) {
    if (!list) return statement;
    Ast *tail = list;
    while (tail->next) tail = tail->next;
    tail->next = statement;
    return list;
}

static void indent(int depth) {
    for (int i = 0; i < depth; ++i) printf("  ");
}
static void display_node(const Ast *n, int depth) {
    if (!n) return;
    indent(depth);
    switch (n->kind) {
        case AST_INPUT: printf("INPUT %s\n", n->name); break;
        case AST_LET:
            printf("LET %s\n", n->name);
            display_node(n->left, depth + 1);
            break;
        case AST_PRINT:
            printf("PRINT\n");
            display_node(n->left, depth + 1);
            break;
        case AST_NUMBER: printf("NUMBER %d\n", n->value); break;
        case AST_VARIABLE: printf("VARIABLE %s\n", n->name); break;
        case AST_BINARY:
            printf("BINARY %c\n", n->op);
            display_node(n->left, depth + 1);
            display_node(n->right, depth + 1);
            break;
    }
}
void ast_display(const Ast *program) {
    puts("PROGRAM");
    for (const Ast *p = program; p; p = p->next) display_node(p, 1);
}

#define MAX_VARIABLES 128
typedef struct { const char *name; int value; } Variable;
typedef struct { Variable symbols[MAX_VARIABLES]; int count; int failed; } Context;

static Variable *lookup(Context *ctx, const char *name) {
    for (int i = 0; i < ctx->count; ++i)
        if (strcmp(ctx->symbols[i].name, name) == 0) return &ctx->symbols[i];
    return NULL;
}
static void assign(Context *ctx, const char *name, int value) {
    Variable *v = lookup(ctx, name);
    if (v) { v->value = value; return; }
    if (ctx->count == MAX_VARIABLES) {
        fprintf(stderr, "runtime error: too many variables\n");
        ctx->failed = 1;
        return;
    }
    ctx->symbols[ctx->count].name = name;
    ctx->symbols[ctx->count].value = value;
    ++ctx->count;
}
static int eval(Context *ctx, const Ast *n) {
    if (!n || ctx->failed) return 0;
    switch (n->kind) {
        case AST_NUMBER: return n->value;
        case AST_VARIABLE: {
            Variable *v = lookup(ctx, n->name);
            if (v) return v->value;
            fprintf(stderr, "runtime error: undefined variable '%s'\n", n->name);
            ctx->failed = 1;
            return 0;
        }
        case AST_BINARY: {
            int a = eval(ctx, n->left);
            if (ctx->failed) return 0;
            int b = eval(ctx, n->right);
            if (ctx->failed) return 0;
            switch (n->op) {
                case '+': return a + b;
                case '-': return a - b;
                case '*': return a * b;
                default: ctx->failed = 1; return 0;
            }
        }
        default: ctx->failed = 1; return 0;
    }
}
int ast_execute(const Ast *program) {
    Context ctx = {0};
    for (const Ast *p = program; p && !ctx.failed; p = p->next) {
        if (p->kind == AST_INPUT) {
            int value;
            printf("input %s: ", p->name);
            fflush(stdout);
            if (scanf("%d", &value) != 1) {
                fprintf(stderr, "runtime error: integer input required\n");
                ctx.failed = 1;
            } else assign(&ctx, p->name, value);
        } else if (p->kind == AST_LET) {
            int value = eval(&ctx, p->left);
            if (!ctx.failed) assign(&ctx, p->name, value);
        } else if (p->kind == AST_PRINT) {
            int value = eval(&ctx, p->left);
            if (!ctx.failed) printf("%d\n", value);
        }
    }
    return ctx.failed ? 1 : 0;
}
void ast_destroy(Ast *program) {
    while (program) {
        Ast *next = program->next;
        ast_destroy(program->left);
        ast_destroy(program->right);
        free(program->name);
        free(program);
        program = next;
    }
}
