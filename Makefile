# Zachranna vyprava po katastrofe
CC     = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic -O2

# vsetky moduly okrem main.c (testy maju vlastny main)
MODULES = src/utils.c src/map.c src/team.c src/display.c src/survivors.c src/events.c
TESTS   = tests/test_utils tests/test_map tests/test_team tests/test_survivors tests/test_events

.PHONY: all test skeleton clean

all: rescue

rescue: $(MODULES) src/main.c src/*.h
	$(CC) $(CFLAGS) -o rescue $(MODULES) src/main.c

tests/%: tests/%.c tests/test.h tests/test_helpers.c $(MODULES) src/*.h
	$(CC) $(CFLAGS) -Isrc -o $@ $< tests/test_helpers.c $(MODULES)

test: $(TESTS)
	@ok=1; for t in $(TESTS); do echo "===== $$t"; ./$$t || ok=0; done; \
	if [ $$ok -eq 1 ]; then echo "VSETKY TESTY PRESLI"; else echo "NIEKTORE TESTY ZLYHALI"; exit 1; fi

skeleton:
	python3 tools/make_skeleton.py

clean:
	rm -f rescue rescue.exe $(TESTS) tests/*.exe tests/vstup.tmp
