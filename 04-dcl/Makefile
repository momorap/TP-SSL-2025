# Archivo de prueba
TEST = ./tests/testeo.c
OUT = ./tests/testeo.s
BORRAR_COMENTS = ../03-SinComentarios
C_FLAGS=-g

OUT_DIR = $(shell pwd)/out

.PHONY:  testParser clean

testParser: build
	$(MAKE) -C $(BORRAR_COMENTS) RemoveComments1
	$(BORRAR_COMENTS)/RemoveComments1 < $(TEST) > $(OUT)
	./dcl < $(OUT)
	rm $(OUT)

build: 
	make -C ./src OUT_DIR=$(OUT_DIR) C_FLAGS=$(C_FLAGS)
	cc $(C_FLAGS) $(OUT_DIR)/main.o $(OUT_DIR)/scanner.o $(OUT_DIR)/parser.o $(OUT_DIR)/ut.o -o dcl

clean:
	rm -f $(OUT_DIR)/*.o dcl $(OUT)
	$(MAKE) -C $(BORRAR_COMENTS) clean