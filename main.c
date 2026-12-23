#include "node.h"
#include "syntax.tab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern FILE *yyin;
extern Ast *g_program;
int yylex(void);
int yyparse(void);
int show_tokens = 0;

static void usage(const char *program) {
    fprintf(stderr, "Usage: %s --tokens|--ast|--run <program.pseed>\n", program);
}
int main(int argc, char **argv) {
    if (argc != 3 || (strcmp(argv[1], "--tokens") && strcmp(argv[1], "--ast") && strcmp(argv[1], "--run"))) {
        usage(argv[0]);
        return 1;
    }
    yyin = fopen(argv[2], "r");
    if (!yyin) { perror(argv[2]); return 1; }
    if (strcmp(argv[1], "--tokens") == 0) {
        show_tokens = 1;
        puts("LINE   TOKEN        LEXEME");
        int token;
        while ((token = yylex()) != 0) {
            if (token == IDENT) free(yylval.name);
        }
        fclose(yyin);
        return 0;
    }
    if (yyparse() != 0) { fclose(yyin); ast_destroy(g_program); return 1; }
    fclose(yyin);
    int status = 0;
    if (strcmp(argv[1], "--ast") == 0) ast_display(g_program);
    else status = ast_execute(g_program);
    ast_destroy(g_program);
    return status;
}
