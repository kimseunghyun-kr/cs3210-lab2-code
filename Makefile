# Makefile (C++)
CXX      ?= g++
CXXFLAGS ?= -O2 -std=c++17 -fopenmp -Wall -Wextra -Iinclude
LDFLAGS  ?=

BIN_DIR := bin
SRC := 00_parallel_basics.cpp \
       01_parallel_for_race_vs_reduction.cpp \
       02_sync_primitives.cpp \
       03_scoping.cpp \
       04_master_masked_single.cpp \
       05_nesting.cpp \
       06_schedule_and_stride.cpp \
       07_thread_local_and_threadprivate.cpp \
       08_tasks_basics.cpp \
       09_tasks_visualize.cpp \
       10_mergesort_tasks.cpp \
       11_race_bad.cpp

BINS := $(patsubst %.cpp,$(BIN_DIR)/%,$(SRC))

.PHONY: all clean
all: $(BINS)

$(BIN_DIR)/%: %.cpp | $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $< -o $@ $(LDFLAGS)

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

clean:
	rm -rf $(BIN_DIR)

