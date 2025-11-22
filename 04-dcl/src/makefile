
.PHONY: all

all: main.o ut.o parser.o scanner.o

scanner.o: scanner.c scanner.h
	cc $(C_FLAGS) -c scanner.c -o $(OUT_DIR)/scanner.o

parser.o: parser.c parser.h scanner.h ut.h
	cc $(C_FLAGS) -c parser.c -o $(OUT_DIR)/parser.o

main.o: main.c ut.h
	cc $(C_FLAGS) -c main.c -o $(OUT_DIR)/main.o

ut.o: ut.c ut.h parser.h
	cc $(C_FLAGS) -c ut.c -o $(OUT_DIR)/ut.o