LEX=flex
YACC=bison
CC=gcc

.PHONY: all clean smudge_lex smudge_lex_debug smudge_yacc smudge_yacc_debug

all: smudge_lex smudge_yacc

smudge_lex: smudge.l
	$(LEX) -o smudge.yy.c smudge.l

smudge_lex_debug: smudge.l smudge_lex
	$(CC)  -o smudge_lexer smudge.yy.c -DDEBUG=1 -lfl

smudge_yacc: smudge.y
	$(YACC) --defines=smudge.tab.h smudge.y

smudge_yacc_debug: smudge.y
	$(YACC) --debug --defines=smudge.tab.h smudge.y

clean: $(CLEAN_BACKENDS)
	rm -f smudge_lexer
	rm -f smudge.yy.c
	rm -f smudge.tab.c
	rm -f smudge.tab.h

