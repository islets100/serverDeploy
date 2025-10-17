%{
#include "serverdeploy.tab.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int yyerror(const char *errormsg);

void trim(char *str) {
    char *end;
    while(isspace((unsigned char)*str)) str++;
    if(*str == 0) return;
    end = str + strlen(str) - 1;
    while(end > str && isspace((unsigned char)*end)) end--;
    *(end+1) = 0;
}
%}

%%

server          { return SERVER; }
database        { return DATABASE; }
cache           { return CACHE; }
load_balancer   { return LOAD_BALANCER; }
application     { return APPLICATION; }

name            { return NAME; }
host            { return HOST; }
port            { return PORT; }
type            { return TYPE; }
instances       { return INSTANCES; }
memory          { return MEMORY; }
cpu             { return CPU; }
environment     { return ENVIRONMENT; }
version         { return VERSION; }
replicas        { return REPLICAS; }

[0-9]+          { yylval.num = atoi(yytext); return NUMBER; }
[0-9]+\.[0-9]+  { yylval.fval = atof(yytext); return FLOAT; }

\"[^\"]*\"      { 
    yylval.str = (char*)malloc(strlen(yytext)-1);
    strncpy(yylval.str, yytext+1, strlen(yytext)-2);
    yylval.str[strlen(yytext)-2] = '\0';
    trim(yylval.str);
    return STRING; 
}

\{              { return '{'; }
\}              { return '}'; }
:               { return ':'; }
,               { return ','; }
\n              ;
[ \t]+          ;
.               { yyerror("Invalid character"); }

%%

int yywrap(void) {
    return 1;
}