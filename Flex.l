%option noyywrap
%option yylineno

%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Parser.tab.h"
%}

%%

    /*Expressão regular para comentario de bloco*/
"/*"([^*]|(\*+[^*/]))*\*+"/" {}

    /*Palavras-chave do c-*/
"if"             { return T_IF; }
"else"           { return T_ELSE; }
"int"            { return T_INT; }
"return"         { return T_RETURN; }
"void"           { return T_VOID; }
"while"          { return T_WHILE; }
"output"         { return T_OUT; }
"input"          { return T_IN; }

    /*Simbolos especiais reconhecidos pelo c-*/
"+"              { return T_MAIS; }
"-"              { return T_MENOS; }
"*"              { return T_MULT; }
"/"              { return T_DIV; }
"<"              { return T_MENOR; }
"<="             { return T_MENORI; }
">"              { return T_MAIOR; }
">="             { return T_MAIORI; }
"=="             { return T_IGUAL; }
"!="             { return T_DIFE; }
"="              { return T_ATRIB; }
";"              { return T_PONTOVIR; }
","              { return T_VIRGULA; }
"("              { return T_APAR; }
")"              { return T_FPAR; }
"["              { return T_LBRACKET; }
"]"              { return T_RBRACKET; }
"{"              { return T_LBRACE; }
"}"              { return T_RBRACE; }

    /*Numero inteiro (Há somente a declaração e uso de numeros inteiros em c-)*/
[0-9]+           { yylval.ival = atoi(yytext); return T_NUM; }

    /*Variaveis em c- (Nesta linguagem as variaveis são formadas apenas por letras, com diferença entre maiusculas e minusculas)*/
[a-zA-Z_][a-zA-Z0-9_]*   { yylval.id = strdup(yytext); return T_ID; }

    /*Ignora qualquer caractere de espaço em branco*/
[ \t\r\n]+       {}

    /*Se houver algo fora do padrão rentorna uma mensagem de erro*/
.                { printf("ERRO LEXICO: '%s' LINHA: %d\n", yytext, yylineno); exit(1);}

%%