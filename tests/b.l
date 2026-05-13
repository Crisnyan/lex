%{

#include <stdio.h>
%}

%option noyywrap

%%
[0-9]+ {
	printf("int %s\n", yytext);
	}
[A-Za-z]+ {
	printf("word %s\n", yytext);
	}

.|\n {
	printf("other char: |%s|\n", yytext);
	}

%%

int main(void) 
{
	yylex();
	return 0;
}
