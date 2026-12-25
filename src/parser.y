%require "3.2"
%language "c++"
%locations
%define api.value.type variant
%define api.token.constructor
%define api.value.automove
%define api.location.file "location.hpp"
%parse-param {std::vector<std::unique_ptr<AST::Function>> &fprogram}

%code requires {
	#include "ast.hpp"
}

%code provides {
	#define YY_DECL yy::parser::symbol_type yylex()
	YY_DECL;
}

%code {
	#include "lexer.h"

	#define TRACK_LOCATION yylhs.value.as<std::unique_ptr<AST::MetaContainer>>()->setLocation(yylhs.location)

	std::string protoName = "<UNSET>";

	extern void reportError(const yy::parser::location_type *location, const char *proto, const char *message);
	void yy::parser::error(const location_type& loc, const std::string &s) {
		reportError(&loc, protoName.c_str(), s.c_str());

		std::exit(1);
	}

	// Source: https://stackoverflow.com/a/46771893
	template<class T>
	struct movable_initializer_list {
		mutable T t;
		operator T() const&& { return std::move(t); }
		movable_initializer_list(T&& in): t(std::move(in)) {}
	};

	template<class T, class A=std::allocator<T>>
	std::vector<T,A> vector_from_il(std::initializer_list<movable_initializer_list<T>> il) {
		return std::vector<T,A>(std::make_move_iterator(il.begin()), std::make_move_iterator(il.end()));
	}

	#include "util/fresolve.hpp"
}

%token METHODBEGIN METHODEND NONVOIDMETHOD METHODARG RETURN MAINBEGIN MAINEND
%token DINT INIVAL VARASSBEGIN VARASSEND
%token CALL RETVAL READINT PRINT
%token IF ELSE ENDIF WHILE ENDWHILE
%token SETVAL ADD SUB MUL DIV MOD CEQ CGT LOR LAND
%token <int16_t> INTEGER
%token <std::string> IDENTIFIER
%token <char *> STRING

%type <std::unique_ptr<AST::Function>> function
%type <std::unique_ptr<AST::Prototype>> prototype mainproto
%type <std::unique_ptr<AST::Statement>> statement return declaration operation funcall readint print conditional loop
%type <std::unique_ptr<Operand>> operand
%type <std::unique_ptr<Operator>> operator
%type <std::vector<std::unique_ptr<AST::Function>>> program
%type <std::vector<std::unique_ptr<AST::Statement>>> statements
%type <std::vector<std::unique_ptr<Operator>>> opset
%type <std::vector<std::unique_ptr<Operand>>> operands
%type <std::vector<std::string>> method_args

%start top

%%
top			: program { fprogram = $1; }

program		: function { $$ = std::vector<std::unique_ptr<AST::Function>>(); $$.push_back($1); }
			| program function { $$ = $1; $$.push_back($2); };

function	: prototype statements METHODEND { $$ = std::make_unique<AST::Function>($1, $2); }
			| mainproto statements MAINEND { $$ = std::make_unique<AST::Function>($1, $2); };

mainproto	: MAINBEGIN { protoName = "main"; $$ = std::make_unique<AST::Prototype>(protoName, std::move(std::vector<std::string>()), true); };

prototype 	: METHODBEGIN IDENTIFIER method_args { protoName = $2; $$ = std::make_unique<AST::Prototype>(protoName, $3, false); }
			| METHODBEGIN IDENTIFIER method_args NONVOIDMETHOD { protoName = $2; $$ = std::make_unique<AST::Prototype>(protoName, $3, true); };

method_args : /* blank */ { $$ = std::vector<std::string>(); }
			| method_args METHODARG IDENTIFIER { $$ = $1; $$.push_back($3); };

statements	: /* blank */ { $$ = std::vector<std::unique_ptr<AST::Statement>>(); }
			| statements statement { $$ = $1; $$.push_back($2); };

statement	: operation | declaration | return | funcall | print | readint | conditional | loop;

loop		: WHILE operand statements ENDWHILE { $$ = std::make_unique<AST::Statements::While>($2, $3); };

conditional : IF operand statements ENDIF { $$ = std::make_unique<AST::Statements::If>($2, $3, std::vector<std::unique_ptr<AST::Statement>>()); }
			| IF operand statements ELSE statements ENDIF { $$ = std::make_unique<AST::Statements::If>($2, $3, $5); };

readint		: READINT { $$ = std::make_unique<AST::Statements::FunctionCall>(	getExternResolver("__read"), std::vector<std::unique_ptr<Operand>>());
																				 TRACK_LOCATION; }
			| RETVAL IDENTIFIER READINT { $$ = std::make_unique<AST::Statements::FunctionCall>(	getExternResolver("__read"),
																								std::vector<std::unique_ptr<Operand>>(), $2);
																								TRACK_LOCATION; };

print		: PRINT STRING { $$ = std::make_unique<AST::Statements::FunctionCall>(	getExternResolver("__print_char"),
																					vector_from_il<std::unique_ptr<Operand>>({ std::make_unique<Operand>($2) }));
																					TRACK_LOCATION; }
			| PRINT operand { $$ = std::make_unique<AST::Statements::FunctionCall>(	getExternResolver("__print_int"),
																					vector_from_il<std::unique_ptr<Operand>>({ $2 }));
																					TRACK_LOCATION; };

funcall		: CALL IDENTIFIER operands { $$ = std::make_unique<AST::Statements::FunctionCall>(getFunctionResolver($2), $3); TRACK_LOCATION; }
			| RETVAL IDENTIFIER CALL IDENTIFIER operands {	$$ = std::make_unique<AST::Statements::FunctionCall>(getFunctionResolver($4), $5, $2);
															TRACK_LOCATION; };

return		: RETURN operand { $$ = std::make_unique<AST::Statements::Return>($2); TRACK_LOCATION; };

declaration	: DINT IDENTIFIER { $$ = std::make_unique<AST::Statements::DeclareInt>($2); TRACK_LOCATION; }
			| DINT IDENTIFIER INIVAL operand { $$ = std::make_unique<AST::Statements::DeclareInt>($2, $4); TRACK_LOCATION; };

operation	: VARASSBEGIN IDENTIFIER opset VARASSEND { $$ = std::make_unique<AST::Statements::Operation>($2, $3); TRACK_LOCATION; };

opset		: /* blank */ { $$ = std::vector<std::unique_ptr<Operator>>(); }
			| opset operator { $$ = $1; $$.push_back($2); };

operator	: SETVAL operand { $$ = std::make_unique<AST::Operators::Arithmetic::SetValue>($2); }
			| ADD operand { $$ = std::make_unique<AST::Operators::Arithmetic::Addition>($2); }
			| SUB operand { $$ = std::make_unique<AST::Operators::Arithmetic::Substraction>($2); }
			| MUL operand { $$ = std::make_unique<AST::Operators::Arithmetic::Multiplication>($2); }
			| DIV operand { $$ = std::make_unique<AST::Operators::Arithmetic::Division>($2); }
			| MOD operand { $$ = std::make_unique<AST::Operators::Arithmetic::Modulo>($2); }
			| CEQ operand { $$ = std::make_unique<AST::Operators::Comparison::Equal>($2); }
			| CGT operand { $$ = std::make_unique<AST::Operators::Comparison::Greater>($2); }
			| LOR operand { $$ = std::make_unique<AST::Operators::Logic::Or>($2); }
			| LAND operand { $$ = std::make_unique<AST::Operators::Logic::And>($2); };

operands	: /* blank */ { $$ = std::vector<std::unique_ptr<Operand>>(); }
			| operands operand { $$ = $1; $$.push_back($2); };

operand		: INTEGER { $$ = std::make_unique<Operand>($1); }
			| IDENTIFIER { $$ = std::make_unique<Operand>($1); TRACK_LOCATION; };
%%
