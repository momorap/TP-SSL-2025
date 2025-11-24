# Archivo de prueba
TEST = ./tests/testeo.c
OUT = ./tests/testeo.s
BORRAR_COMENTS = ../03-SinComentarios
C_FLAGS=-g

OUT_DIR := out

.PHONY:  testParser clean build

testParser: build
	$(MAKE) -C $(BORRAR_COMENTS) RemoveComments1
	$(BORRAR_COMENTS)/RemoveComments1 < $(TEST) > $(OUT)
	./dcl < $(OUT)
	rm $(OUT)

build: $(OUT_DIR)
	$(MAKE) -C src OUT_DIR=$(abspath $(OUT_DIR)) C_FLAGS="$(C_FLAGS)"
	$(CC) $(C_FLAGS) $(OUT_DIR)/main.o $(OUT_DIR)/scanner.o $(OUT_DIR)/parser.o $(OUT_DIR)/ut.o -o dcl

$(OUT_DIR):
	mkdir -p $(OUT_DIR)
clean:
	rm -f $(OUT_DIR)/*.o dcl $(OUT)
	$(MAKE) -C $(BORRAR_COMENTS) clean