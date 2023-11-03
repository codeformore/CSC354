BUILD_DIR=build
OBJ_DIR=${BUILD_DIR}/obj
MKDIR=@mkdir -p ${OBJ_DIR}
TEST_DIR=tests

TEST_EXES=${BUILD_DIR}/ot-test.exe

GPP_OPTIONS=-std=c++11 -g -I.

.PHONY: all
all : ${TEST_EXES}

.PHONY: test
test : ${TEST_EXES}
	@echo "\nBEGIN TESTING\n"
	./${BUILD_DIR}/ot-test.exe
	@echo "\nFINISH TESTING\n"

${BUILD_DIR}/ot-test.exe : ${OBJ_DIR}/ot.o tests/ot-test.cpp
	g++ ${GPP_OPTIONS} -o $@ $^

${OBJ_DIR}/ot.o : ot.cpp
	${MKDIR}
	g++ ${GPP_OPTIONS} -c -o $@ $^

.PHONY: clean
clean : 
	rm -rf ${BUILD_DIR}