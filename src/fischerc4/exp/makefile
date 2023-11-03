BUILD_DIR=build
OBJ_DIR=${BUILD_DIR}/obj
MKDIR=@mkdir -p ${OBJ_DIR}

st_DIR=../st
st_OBJ_DIR=${st_DIR}/${OBJ_DIR}

lt_DIR=../lt
lt_OBJ_DIR=${lt_DIR}/${OBJ_DIR}

err_DIR=../err
err_OBJ_DIR=${err_DIR}/${OBJ_DIR}

INCLUDES=-I${st_DIR} -I${lt_DIR} -I${err_DIR}
GPP_OPTIONS=-std=c++11 -g ${INCLUDES}

.PHONY: run

.PHONY: all
all : ${BUILD_DIR}/exp-parse-test.exe

.PHONY: test
test : ${BUILD_DIR}/exp-parse-test.exe
	@echo "TESTING EXP-PARSE BEGIN"
	./${BUILD_DIR}/exp-parse-test.exe
	@echo "TESTING EXP-PARSE END"

${BUILD_DIR}/exp-parse-test.exe : err lt st ${OBJ_DIR}/fischerc-exp-parse.o ${OBJ_DIR}/fischerc-exp-io.o tests/exp-parse-test.cpp
	g++ ${GPP_OPTIONS} -o $@ ${OBJ_DIR}/fischerc-exp-parse.o ${OBJ_DIR}/fischerc-exp-io.o ${lt_OBJ_DIR}/* ${st_OBJ_DIR}/* ${err_OBJ_DIR}/* tests/exp-parse-test.cpp

${OBJ_DIR}/fischerc-exp-parse.o : fischerc-exp-parse.cpp
	${MKDIR}
	g++ ${GPP_OPTIONS} -c -o $@ $^

${OBJ_DIR}/fischerc-exp-io.o : fischerc-exp-io.cpp
	${MKDIR}
	g++ ${GPP_OPTIONS} -c -o $@ $^

.PHONY: clean
clean : clean_st
	rm -rf build
	rm fischerc2.exe

#st MODULE MAKE
.PHONY: st clean_st test_st
st :
	${MAKE} -C ${st_DIR} all
clean_st:
	${MAKE} -C ${st_DIR} clean
test_st :
	@echo "\n\tTESTING st\n\n"
	${MAKE} -C ${st_DIR} test
	@echo "\n\tFINISH TESTING st\n\n"

#lt MODULE MAKE
.PHONY: lt clean_lt test_lt
lt :
	${MAKE} -C ${lt_DIR} all
clean_lt:
	${MAKE} -C ${lt_DIR} clean
test_lt :
	@echo "\n\tTESTING lt\n\n"
	${MAKE} -C ${lt_DIR} test
	@echo "\n\tFINISH TESTING lt\n\n"

#err MODULE MAKE
.PHONY: err clean_err
err :
	${MAKE} -C ${err_DIR} all
clean_err:
	${MAKE} -C ${err_DIR} clean