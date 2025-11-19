# Archivo de prueba

TEST = testeo.c
OUT = testeo.s
BORRAR_COMENTS = ../03-SinComentarios
.PHONY:  testParser clean

testParser: dcl
	$(MAKE) -C $(BORRAR_COMENTS) RemoveComments1
	$(BORRAR_COMENTS)/RemoveComments1 < $(TEST) > $(OUT)
	./dcl < $(OUT)
	rm $(OUT)

scanner.o: scanner.c scanner.h
	cc -c scanner.c -o scanner.o

parser.o: parser.c parser.h scanner.h ut.h
	cc -c parser.c -o parser.o

main.o: main.c ut.h
	cc -c main.c -o main.o

ut.o: ut.c ut.h parser.h
	cc -c ut.c -o ut.o

dcl: main.o scanner.o parser.o ut.o
	cc main.o scanner.o parser.o ut.o -o dcl

clean:
	rm -f *.o dcl
