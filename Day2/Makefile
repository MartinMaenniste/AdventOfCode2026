

SRC = main.cpp
OBJ = build/main.o
BIN = runProgram

all: $(BIN)

$(BIN): $(OBJ)
	g++ -o $@ $^

build/%.o: %.cpp
	@mkdir -p build
	g++ -c $< -o $@

run: $(BIN)
	./$(BIN)

clean:
	rm -r build $(BIN)

