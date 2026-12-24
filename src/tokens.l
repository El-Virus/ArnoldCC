%{
	#include "parser.hpp"

	extern char *base_source_file;
	static yy::location::filename_type *source;
	#define YY_USER_INIT source = new std::string(base_source_file)

	static yy::location location;
	#define YY_USER_ACTION location.initialize(source, yylineno, 0);

	#define yyerror() return yy::parser::make_YYerror(location)
	#define yyundef() return yy::parser::make_YYUNDEF(location)
	#define yyterminate() return yy::parser::make_YYEOF(location)

	#define RETURN_TOKEN(token, ...) return yy::parser::make_##token(__VA_ARGS__ __VA_OPT__(,) location)
%}

%option noyywrap yylineno

%x STRING

%%
"LISTEN TO ME VERY CAREFULLY"					RETURN_TOKEN(METHODBEGIN);
"HASTA LA VISTA, BABY"							RETURN_TOKEN(METHODEND);
"I NEED YOUR CLOTHES YOUR BOOTS AND YOUR MOTORCYCLE"	RETURN_TOKEN(METHODARG);
"GIVE THESE PEOPLE AIR"							RETURN_TOKEN(NONVOIDMETHOD);
"I'LL BE BACK"									RETURN_TOKEN(RETURN);
"IT'S SHOWTIME"									RETURN_TOKEN(MAINBEGIN);
"YOU HAVE BEEN TERMINATED"						RETURN_TOKEN(MAINEND);

"HEY CHRISTMAS TREE"							RETURN_TOKEN(DINT);
"YOU SET US UP"									RETURN_TOKEN(INIVAL);

"GET TO THE CHOPPER"							RETURN_TOKEN(VARASSBEGIN);
"HERE IS MY INVITATION"							RETURN_TOKEN(SETVAL);
"GET UP"										RETURN_TOKEN(ADD);
"GET DOWN"										RETURN_TOKEN(SUB);
"YOU'RE FIRED"									RETURN_TOKEN(MUL);
"HE HAD TO SPLIT"								RETURN_TOKEN(DIV);
"I LET HIM GO"									RETURN_TOKEN(MOD);
"YOU ARE NOT YOU YOU ARE ME"					RETURN_TOKEN(CEQ);
"LET OFF SOME STEAM BENNET"						RETURN_TOKEN(CGT);
"CONSIDER THAT A DIVORCE"						RETURN_TOKEN(LOR);
"KNOCK KNOCK"									RETURN_TOKEN(LAND);
"ENOUGH TALK"									RETURN_TOKEN(VARASSEND);

"BECAUSE I'M GOING TO SAY PLEASE"				RETURN_TOKEN(IF);
"BULLSHIT"										RETURN_TOKEN(ELSE);
"YOU HAVE NO RESPECT FOR LOGIC"					RETURN_TOKEN(ENDIF);
"STICK AROUND"									RETURN_TOKEN(WHILE);
"CHILL"											RETURN_TOKEN(ENDWHILE);

"GET YOUR ASS TO MARS"							RETURN_TOKEN(RETVAL);
"DO IT NOW"										RETURN_TOKEN(CALL);

"TALK TO THE HAND"								RETURN_TOKEN(PRINT);
"I WANT TO ASK YOU A BUNCH OF QUESTIONS AND I WANT TO HAVE THEM ANSWERED IMMEDIATELY"	RETURN_TOKEN(READINT);

"@I LIED"										RETURN_TOKEN(INTEGER, 0);
"@NO PROBLEMO"									RETURN_TOKEN(INTEGER, 1);

[a-zA-Z][a-zA-Z0-9_]*							RETURN_TOKEN(IDENTIFIER, std::string(yytext, yyleng));
\-?[0-9]+										RETURN_TOKEN(INTEGER, atoi(yytext));

\"												BEGIN(STRING);
<STRING>{
	\n											printf("The string is missing \" before newline\n"); yyerror();
	<<EOF>>										printf("The string is missing \" before EOF\n"); yyerror();
	([^\\\"\n])*								{char *str = static_cast<char *>(malloc(yyleng + 1)); strcpy(str, yytext); RETURN_TOKEN(STRING, str);}
	\"											BEGIN(INITIAL);
	.											;
}

[ \t\n]											;

.												printf("Unknown token!\n"); yyundef();
%%
