BUILD_DIR=build
OBJ_DIR=${BUILD_DIR}/obj
MKDIR=@mkdir -p ${OBJ_DIR}
TEST_DIR=tests

GPP_OPTIONS=-std=c++11 -g -I.

.PHONY: all
all : ${OBJ_DIR}/err.o

${OBJ_DIR}/err.o : err.cpp
	${MKDIR}
	g++ ${GPP_OPTIONS} -c -o $@ $^

.PHONY: clean
clean : 
	rm -rf ${BUILD_DIR}