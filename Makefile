MODE ?= release
INET_ROOT ?= $(abspath ../inet-4.8.0)
INET_LIBRARY = $(INET_ROOT)/src/libINET$(if $(filter debug,$(MODE)),_dbg).so
OPTIONS = --deep --make-so -o MIoT -O out -pMIoT -DINET_IMPORT \
          -I. -I"$(INET_ROOT)/src" -L"$(INET_ROOT)/src" '-lINET$$(D)'

.PHONY: all makefiles clean check
all: makefiles
	$(MAKE) -C src MODE=$(MODE)

makefiles:
	@test -f "$(INET_LIBRARY)" && test "$$("$(INET_ROOT)/bin/inet_version")" = 4.8.0 || \
	    { echo "Set INET_ROOT to an INET 4.8.0 checkout built with MODE=$(MODE)"; exit 1; }
	cd src && opp_makemake -f $(OPTIONS)

clean:
	@if test -f src/Makefile; then $(MAKE) -C src MODE=$(MODE) clean; fi

check: all
	python3 tests/check-examples.py --mode $(MODE)

.PHONY: docs
docs:
	INET_ROOT="$(INET_ROOT)" python3 doc/build.py
