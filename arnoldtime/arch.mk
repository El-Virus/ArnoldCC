ifeq ($(origin ARCH),undefined)
	ARCH = $(shell $(CC) -dumpmachine | awk -F '-' '{print $$1}')
endif

pwd := $(patsubst %/,%,$(dir $(abspath $(lastword $(MAKEFILE_LIST)))))
ifeq ($(wildcard $(pwd)/$(ARCH)/.*),)
	ARCH = C
endif