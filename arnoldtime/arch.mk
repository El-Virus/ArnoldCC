ifeq ($(origin ARCH),undefined)
	ARCH = $(shell $(CC) -dumpmachine | cut -d- -f1)
endif

pwd := $(patsubst %/,%,$(dir $(abspath $(lastword $(MAKEFILE_LIST)))))
ifeq ($(wildcard $(pwd)/$(ARCH)/.*),)
	ARCH = C
endif