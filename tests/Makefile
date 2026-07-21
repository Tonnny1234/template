CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra

TESTS := test_binpow test_modpow test_dsu test_fenwick
BINS := $(addprefix bin/,$(TESTS))

.PHONY: all test clean

all: test

bin:
	mkdir -p bin

$(BINS): bin/%: %.cpp test_framework.h | bin
	$(CXX) $(CXXFLAGS) $< -o $@

test: $(BINS)
	@fail=0; \
	for t in $(TESTS); do \
		echo "=== $$t ==="; \
		./bin/$$t || fail=1; \
		echo; \
	done; \
	if [ $$fail -ne 0 ]; then echo "SOME TESTS FAILED"; exit 1; fi; \
	echo "ALL TESTS PASSED"

clean:
	rm -rf bin
