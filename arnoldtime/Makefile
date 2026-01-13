DIR_BUILD = build

CPPFLAGS = -I.
CFLAGS = -fno-stack-protector -fno-builtin -O2

include arch.mk
VPATH += $(ARCH)

SOURCES = $(wildcard *.c) $(subst $(ARCH)/,,$(wildcard $(ARCH)/*))
OBJECTS = $(patsubst %.s,$(DIR_BUILD)/%.o,$(patsubst %.c,$(DIR_BUILD)/%.o,$(SOURCES)))

ifeq ($(ARCH),C)
	CFLAGS += -DCARCH
	OBJECTS += $(patsubst %,$(DIR_BUILD)/%,crt1.o crti.o crtn.o)
endif

.PHONY: all clean

all: arnoldtime.a

arnoldtime.a: $(OBJECTS)
	$(AR) $(ARFLAGS) $@ $^

$(DIR_BUILD)/%.o: %.c | $(DIR_BUILD)
	$(COMPILE.c) -o $@ $<

$(DIR_BUILD)/%.o: %.s | $(DIR_BUILD)
	$(COMPILE.s) -o $@ $<

$(DIR_BUILD)/crt%.o:| $(DIR_BUILD)
	cp `$(CC) --print-file-name=$(@F)` $@

$(DIR_BUILD):
	mkdir $@

clean:
	rm -rf arnoldtime.a $(DIR_BUILD)