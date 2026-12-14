# Build the Q1 / Q2 driver: your solution.cpp + the provided btree_ref.so.
#
#   make
#   ./btree

UNAME_S := $(shell uname -s)

# On macOS prefer Apple clang (/usr/bin/clang++): Homebrew llvm/g++ often
# targets the wrong arch or fails against the system SDK.
# Override with `make CXX=...` if you must.
ifeq ($(UNAME_S),Darwin)
  ifeq ($(origin CXX),default)
    CXX := /usr/bin/clang++
  endif
  ifeq ($(findstring g++,$(CXX)),g++)
    CXX := /usr/bin/clang++
  endif
  ifeq ($(findstring /opt/llvm,$(CXX)),/opt/llvm)
    CXX := /usr/bin/clang++
  endif
  ifeq ($(findstring /usr/local/opt/llvm,$(CXX)),/usr/local/opt/llvm)
    CXX := /usr/bin/clang++
  endif
else
  ifeq ($(origin CXX),default)
    CXX := g++
  endif
endif

CXXFLAGS ?= -std=c++17 -Wall -O2

ifeq ($(UNAME_S),Darwin)
  RPATH = -Wl,-rpath,@loader_path
  EXTRA_LDFLAGS =
else
  RPATH = -Wl,-rpath,'$$ORIGIN'
  EXTRA_LDFLAGS = -rdynamic
endif

.PHONY: all clean

all: btree

btree: main.cpp solution.cpp btree.hpp btree_ref.so
	$(CXX) $(CXXFLAGS) main.cpp solution.cpp btree_ref.so \
	  $(RPATH) $(EXTRA_LDFLAGS) -o btree

clean:
	rm -f btree
