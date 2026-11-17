# Zachranna vyprava po katastrofe - preklad, testy, kostra
CC      = gcc
CFLAGS  ?= -std=c99 -Wall -Wextra -pedantic -O2
SRC_DIR  = src
TEST_DIR = tests

# vsetky moduly okrem main.c (ten maju iba hra, nie testy)
MODULES = utils map display menu movement vehicle supplies repair survivors \
          endgame summary events event_landslide event_engine
MODULE_SRC = $(addprefix $(SRC_DIR)/,$(addsuffix .c,$(MODULES)))
HEADERS    = $(wildcard $(SRC_DIR)/*.h)

TESTS = test_utils test_map test_display test_vehicle test_supplies test_repair test_survivors \
        test_endgame test_events test_movement test_summary test_scenarios
TEST_BINS = $(addprefix $(TEST_DIR)/,$(TESTS))

.PHONY: all test skeleton clean

all: rescue

rescue: $(MODULE_SRC) $(SRC_DIR)/main.c $(HEADERS)
	$(CC) $(CFLAGS) -o $@ $(MODULE_SRC) $(SRC_DIR)/main.c

$(TEST_DIR)/%: $(TEST_DIR)/%.c $(MODULE_SRC) $(HEADERS) $(TEST_DIR)/test_framework.h $(TEST_DIR)/test_helpers.c $(TEST_DIR)/test_helpers.h
	$(CC) $(CFLAGS) -I$(SRC_DIR) -o $@ $< $(TEST_DIR)/test_helpers.c $(MODULE_SRC)

test: rescue $(TEST_BINS)
	@mkdir -p $(TEST_DIR)/out
	@failed=0; for t in $(TESTS); do \
		echo "===== $$t ====="; \
		./$(TEST_DIR)/$$t || failed=1; \
	done; \
	if [ $$failed -ne 0 ]; then echo "NIEKTORE TESTY ZLYHALI"; exit 1; fi; \
	echo "VSETKY TESTY PRESLI"

skeleton:
	python3 tools/make_skeleton.py

clean:
	rm -f rescue rescue.exe $(TEST_BINS) $(TEST_DIR)/*.exe
	rm -rf $(TEST_DIR)/out
