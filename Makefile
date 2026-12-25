CXX			= clang++
YACC		= bison
LEX			= flex
LLVMCONFIG	= llvm-config
ALD			= $(LD)

DIR_SRC			= src
DIR_INCLUDE		= include
DIR_BUILD		= build
DIR_BUILD_SRC	= $(DIR_BUILD)/src
DIR_ARNOLDTIME	= arnoldtime

CPPFLAGS	= -I$(DIR_INCLUDE) -I$(DIR_BUILD_SRC)
CXXFLAGS	= `$(LLVMCONFIG) --cppflags` -std=c++17
LDFLAGS		= `$(LLVMCONFIG) --ldflags` -lpthread -ldl -lz -lncurses -rdynamic
LDLIBS		= `$(LLVMCONFIG) --libs`
YFLAGS		= -d -Wcounterexamples
LFLAGS		= -F

ifneq ($(origin DEBUG),undefined)
	CPPFLAGS += -DDEBUG
endif

include $(DIR_ARNOLDTIME)/arch.mk
ifeq ($(ARCH),C)
	ALD = $(CC)
endif

SOURCES	= $(shell find $(DIR_SRC) -type f -name '*.cpp')
OBJECTS	= $(SOURCES:$(DIR_SRC)%.cpp=$(DIR_BUILD)%.o) $(DIR_BUILD)/tokens.o $(DIR_BUILD)/parser.o 

.PHONY: all clean

all: arnoldcc

arnoldcc: $(OBJECTS)
	$(CXX) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(DIR_BUILD)/arnoldcc.o			: $(DIR_BUILD_SRC)/parser.hpp $(DIR_BUILD_SRC)/lexer.h
$(DIR_BUILD)/ast/operator.o		: $(DIR_BUILD_SRC)/parser.hpp
$(DIR_BUILD)/tokens.o			: $(DIR_BUILD_SRC)/parser.hpp
$(DIR_BUILD)/parser.o			: $(DIR_BUILD_SRC)/lexer.h
$(DIR_BUILD_SRC)/parser.cpp		: $(DIR_BUILD_SRC)/ast.hpp

$(DIR_BUILD_SRC)/parser.hpp		:| $(DIR_BUILD_SRC)/parser.cpp
$(DIR_BUILD_SRC)/location.hpp	:| $(DIR_BUILD_SRC)/parser.cpp
$(DIR_BUILD_SRC)/lexer.h		:| $(DIR_BUILD_SRC)/tokens.cpp

%: %.arnoldc $(DIR_ARNOLDTIME)/arnoldtime.a arnoldcc
	./arnoldcc -o $@.o $<
	$(ALD) $@.o $(DIR_ARNOLDTIME)/arnoldtime.a -o $@

$(DIR_ARNOLDTIME)/arnoldtime.a: $(DIR_ARNOLDTIME)
	$(MAKE) -C $< $(@F)

$(DIR_BUILD)/%.o: $(DIR_SRC)/%.cpp | $(DIR_BUILD_SRC) $(DIR_BUILD_SRC)/location.hpp
	$(COMPILE.cc) -o $@ $<

$(DIR_BUILD)/%.o: $(DIR_BUILD_SRC)/%.cpp | $(DIR_BUILD_SRC)
	$(COMPILE.cc) -o $@ $<

$(DIR_BUILD_SRC)/%.cpp: $(DIR_SRC)/%.l | $(DIR_BUILD_SRC)
	$(LEX) $(LFLAGS) --header-file=$(DIR_BUILD_SRC)/lexer.h -o $@ $<

$(DIR_BUILD_SRC)/%.cpp: $(DIR_SRC)/%.y | $(DIR_BUILD_SRC)
	$(YACC.y) -o $@ $<

$(DIR_BUILD_SRC)/ast.hpp: $(DIR_INCLUDE)/ast
	find $(DIR_INCLUDE)/ast -mindepth 1 -type f -printf '#include "ast/%P"\n' > $@

$(DIR_BUILD_SRC):
	mkdir -p $@
	for d in $(shell find $(DIR_SRC) -mindepth 1 -type d -printf "%P\n"); do \
		mkdir $(DIR_BUILD)/$$d ;\
	done

clean:
	$(RM) -rf arnoldcc build/*