BUILD_DIR=build
OBJ_DIR=${BUILD_DIR}/obj
MKDIR=@mkdir -p ${OBJ_DIR}
TEST_DIR=tests

TEST_EXES=${BUILD_DIR}/lt-test.exe

GPP_OPTIONS=-std=c++11 -g -I.

.PHONY: all
all : ${TEST_EXES}

.PHONY: test
test : ${TEST_EXES}
	@echo "\nBEGIN TESTING\n"
	@echo "Testing LT"
	./${BUILD_DIR}/lt-test.exe
	@echo "Finished Testing LT"
	@echo "\nFINISH TESTING\n"
	
${BUILD_DIR}/lt-test.exe : tests/lt-test.cpp ${OBJ_DIR}/fischerc-lt.o ${OBJ_DIR}/fischerc-lt-entry.o
	g++ ${GPP_OPTIONS} $^ -o $@

${OBJ_DIR}/fischerc-lt.o : fischerc-lt.cpp
	${MKDIR}
	g++ ${GPP_OPTIONS} -c $^ -o $@

${OBJ_DIR}/fischerc-lt-entry.o : fischerc-lt-entry.cpp
	${MKDIR}
	g++ ${GPP_OPTIONS} -c $^ -o $@

.PHONY: clean
clean : 
	rm -rf ${BUILD_DIR}