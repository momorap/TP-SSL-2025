
.PHONY: all

all: main.o ut.o parser.o scanner.o

scanner.o: scanner.c scanner.h
	cc -c scanner.c -o $(OUT_DIR)/scanner.o

parser.o: parser.c parser.h scanner.h ut.h
	cc -c parser.c -o $(OUT_DIR)/parser.o

main.o: main.c ut.h
	cc -c main.c -o $(OUT_DIR)/main.o

ut.o: ut.c ut.h parser.h
	cc -c ut.c -o $(OUT_DIR)/ut.o