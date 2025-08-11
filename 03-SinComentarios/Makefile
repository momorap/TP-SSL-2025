# Archivo de prueba
TEST = test.c

# Salidas
OUT1 = NoComments1.c
OUT2 = NoComments2.c

.PHONY: test1 test2 testBoth clean

RemoveComments1: RemoveComments1.c
	cc RemoveComments1.c -o RemoveComments1

RemoveComments2: RemoveComments2.c
	cc RemoveComments2.c -o RemoveComments2

test1: RemoveComments1
	./RemoveComments1 < $(TEST) > $(OUT1)

test2: RemoveComments2
	./RemoveComments2 < $(TEST) > $(OUT2)

testBoth: test1 test2

clean:
	rm -f RemoveComments1 RemoveComments2 $(OUT1) $(OUT2)