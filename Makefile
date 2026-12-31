MODE ?= release
INET_ROOT ?= $(abspath ../inet-4.8.0)
INET_LIBRARY = $(INET_ROOT)/src/libINET$(if $(filter debug,$(MODE)),_dbg).so
OPTIONS = --deep --make-so -o MIoT -O out -pMIoT -DINET_IMPORT \
          -I. -I"$(INET_ROOT)/src" -L"$(INET_ROOT)/src" '-lINET$$(D)' -lcrypto

.PHONY: all makefiles clean check check-python check-integration
all: makefiles
	$(MAKE) -C src MODE=$(MODE)

makefiles:
	@test -f "$(INET_LIBRARY)" && test "$$("$(INET_ROOT)/bin/inet_version")" = 4.8.0 || \
	    { echo "Set INET_ROOT to an INET 4.8.0 checkout built with MODE=$(MODE)"; exit 1; }
	cd src && opp_makemake -f $(OPTIONS)

clean:
	@if test -f src/Makefile; then $(MAKE) -C src MODE=$(MODE) clean; fi

check-python:
	python3 tests/quality/report.py
	python3 tests/quality/check_standards.py
	python3 doc/project/evidence/standard/requirements.py
	python3 -m unittest discover -s tests/runner

check: check-python all
	python3 tests/check-examples.py --mode $(MODE)

.PHONY: check-iot check-iot-smoke
check-iot-smoke: all
	python3 tests/check-energy-lifecycle.py --mode $(MODE)
	python3 tests/check-schc-uplink.py --mode $(MODE)
	python3 tests/check-thread-recovery.py --mode $(MODE)
	python3 tests/check-thread-sleepy.py --mode $(MODE)
	python3 tests/check-matter.py --mode $(MODE)

check-iot: check-iot-smoke
	python3 tests/check-access.py --mode $(MODE)
	python3 tests/check-mqtt-routing.py --mode $(MODE)
	python3 tests/check-tsch-slots.py --mode $(MODE)
	python3 tests/check-packet-profiles.py --mode $(MODE)
	python3 tests/check-field-delivery.py --mode $(MODE)
	python3 tests/check-credit-and-paging.py --mode $(MODE)
	python3 tests/check-protocol-recovery.py --mode $(MODE)
	python3 tests/check-uplink-grants.py --mode $(MODE)
	python3 tests/check-iot-profiles.py --mode $(MODE)
	python3 tests/check-iot-extensions.py --mode $(MODE)
	python3 tests/check-device-energy.py --mode $(MODE)
	python3 tests/check-energy-calibration.py --mode $(MODE)
	python3 tests/check-schc-downlinks.py --mode $(MODE)
	python3 tests/check-schc-renewal.py --mode $(MODE)
	python3 tests/check-schc-fragmented-downlinks.py --mode $(MODE)
	python3 tests/check-thread-routing.py --mode $(MODE)
	python3 tests/check-thread-services.py --mode $(MODE)
	python3 tests/check-protocols.py --mode $(MODE)
	python3 tests/check-profile-boundaries.py --mode $(MODE)
	python3 tests/check-rpl-asymmetric.py --mode $(MODE)
	python3 tests/check-rpl-report.py --mode $(MODE)
	python3 tests/check-ble-reconfiguration.py --mode $(MODE)
	python3 tests/check-schc-ipv6.py --mode $(MODE)
	python3 tests/check-thread-continuity.py --mode $(MODE)

# Match the debug default of tests/run-test for local integration runs.
check-integration: MODE = debug
check-integration: check-python all
	MODE=$(MODE) xargs -a tests/integration-tests.txt tests/run-test

.PHONY: docs
docs:
	INET_ROOT="$(INET_ROOT)" python3 doc/build.py

.PHONY: preview-assets
preview-assets:
	@test -f doc/_build/preview/html/index.html || { echo "Run python doc/build.py --preview first"; exit 1; }
	cp doc/_static/*.css doc/_static/*.js doc/_build/preview/html/_static/
