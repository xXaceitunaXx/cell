CC     = gcc
CFLAGS = -Wall -Wextra -Iinclude -Ivendor -Ibuild
TARGET = cell
BUILD  = build
SRC    = src/cell.c src/data.c src/ast.c src/functions.c src/ranges.c src/help.c src/stb_ds_impl.c
PARSER = $(BUILD)/cell.tab.c
LEXER  = $(BUILD)/lex.yy.c

all: $(TARGET)

$(BUILD):
	mkdir -p $(BUILD)

$(BUILD)/cell.tab.c $(BUILD)/cell.tab.h: grammar/cell.y | $(BUILD)
	bison -d -o $(BUILD)/cell.tab.c grammar/cell.y

$(BUILD)/lex.yy.c: grammar/cell.l $(BUILD)/cell.tab.h | $(BUILD)
	flex -o $(BUILD)/lex.yy.c grammar/cell.l

$(TARGET): $(LEXER) $(PARSER) $(SRC)
	$(CC) $(CFLAGS) $(LEXER) $(PARSER) $(SRC) -o $(TARGET) -lreadline -lm

clean:
	rm -rf $(BUILD) $(TARGET)

.PHONY: all clean
