# Archivo de prueba
TEST = testeo.c

.PHONY:  testParser clean

testParser: dcl
	./dcl < $(TEST)

scanner.o: scanner.c scanner.h
	cc -c scanner.c -o scanner.o

parser.o: parser.c parser.h scanner.h
	cc -c parser.c -o parser.o

main.o: parser.h main.c
	cc -c main.c -o main.o

dcl: main.o scanner.o parser.o
	cc main.o scanner.o parser.o -o dcl

clean:
	rm -f *.o dcl