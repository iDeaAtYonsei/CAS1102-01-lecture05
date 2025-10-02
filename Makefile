CXX ?= c++

CXXVER := $(shell $(CXX) --version | head -n 1)
ifeq ($(findstring Apple clang,$(CXXVER)),Apple clang)
  STD := -std=c++2b
else
  STD := -std=c++23
endif

CXXFLAGS := $(STD) -O2 -Wall -Wextra -pedantic -Ithird_party/stb
LDFLAGS  :=
TARGET   := main

SRC := main.cpp
OBJ := $(SRC:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ) $(LDFLAGS)

main.o: main.cpp main.hpp third_party/stb/stb_image.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

.PHONY: run clean
run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJ) $(TARGET)
