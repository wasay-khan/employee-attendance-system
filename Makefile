# Employee Attendance System — Makefile
# Istemaal:  make        (program banana)
#            make run    (banana + chalana)
#            make test   (scripted test session chalana)
#            make clean  (build files saaf karna)

CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Iinclude
SRC      := $(wildcard src/*.cpp)
BIN      := attendance

$(BIN): $(SRC) $(wildcard include/*.h)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(BIN)

.PHONY: run test clean

run: $(BIN)
	./$(BIN)

test: $(BIN)
	bash tests/run_tests.sh

clean:
	rm -f $(BIN)
