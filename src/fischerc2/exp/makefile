BUILD_DIR=build
OBJ_DIR=${BUILD_DIR}/obj
MKDIR=@mkdir -p ${OBJ_DIR}
TEST_DIR=tests

GPP_OPTIONS=-std=c++11 -g -I.

.PHONY: all
all : 

.PHONY: test
test : 
	

${BUILD_DIR}/bst_test.exe : tests/bst_test.cpp ${OBJ_DIR}/fischerc-st-entry.o ${OBJ_DIR}/fischerc-bst.o
	g++ ${GPP_OPTIONS} $^ -o $@

${OBJ_DIR}/fischerc-stio.o : fischerc-stio.cpp
	${MKDIR}
	g++ ${GPP_OPTIONS} -c $^ -o $@

.PHONY: clean
clean : 
	rm -rf ${BUILD_DIR}