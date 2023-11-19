BUILD_DIR=build
OBJ_DIR=${BUILD_DIR}/obj
MKDIR=@mkdir -p ${OBJ_DIR}

st_DIR=st
st_OBJ_DIR=${st_DIR}/${OBJ_DIR}

lt_DIR=lt
lt_OBJ_DIR=${lt_DIR}/${OBJ_DIR}

exp_DIR=exp
exp_OBJ_DIR=${exp_DIR}/${OBJ_DIR}

ot_DIR=ot
ot_OBJ_DIR=${ot_DIR}/${OBJ_DIR}

err_DIR=err
err_OBJ_DIR=${err_DIR}/${OBJ_DIR}

INCLUDES=-I${st_DIR} -I${lt_DIR} -I${ot_DIR} -I${exp_DIR} -I${err_DIR}
GPP_OPTIONS=-std=c++11 -g -I. ${INCLUDES}

TEST_EXES=${BUILD_DIR}/pass1-parsing-test.exe ${BUILD_DIR}/mrt-test.exe ${BUILD_DIR}/oft-test.exe

#run, all, and test
.PHONY: run
run : all
	./fischerc4.exe

.PHONY: all
all : fischerc4.exe ${TEST_EXES}

.PHONY: test
test : test_st test_lt test_exp test_ot ${TEST_EXES}
	@echo "TESTING BEGIN"
	@echo "\n\nTesting MRT"
	./${BUILD_DIR}/mrt-test.exe
	@echo "\n\nTesting OFT"
	./${BUILD_DIR}/oft-test.exe
	@echo "\n\nTesting Pass 1"
	./${BUILD_DIR}/pass1-parsing-test.exe
	@echo "TESTING COMPLETE"

#Compile Commands
fischerc4.exe : err lt st exp ot ${OBJ_DIR}/fischerc-pass1.o ${OBJ_DIR}/fischerc-pass2.o ${OBJ_DIR}/fischerc-oft.o ${OBJ_DIR}/fischerc-mrt.o ${OBJ_DIR}/fischerc-parse.o fischerc4.cpp
	g++ ${GPP_OPTIONS} -o $@ ${OBJ_DIR}/fischerc-pass1.o ${OBJ_DIR}/fischerc-pass2.o ${OBJ_DIR}/fischerc-oft.o ${OBJ_DIR}/fischerc-mrt.o ${OBJ_DIR}/fischerc-parse.o ${err_OBJ_DIR}/* ${ot_OBJ_DIR}/* ${lt_OBJ_DIR}/* ${st_OBJ_DIR}/* ${exp_OBJ_DIR}/* fischerc4.cpp

${BUILD_DIR}/pass1-parsing-test.exe : err lt st exp ot ${OBJ_DIR}/fischerc-pass1.o ${OBJ_DIR}/fischerc-parse.o tests/pass1-parsing-test.cpp 
	g++ ${GPP_OPTIONS} -o $@ ${OBJ_DIR}/fischerc-pass1.o ${OBJ_DIR}/fischerc-parse.o ${err_OBJ_DIR}/* ${ot_OBJ_DIR}/* ${lt_OBJ_DIR}/* ${st_OBJ_DIR}/* ${exp_OBJ_DIR}/* tests/pass1-parsing-test.cpp

${BUILD_DIR}/mrt-test.exe : ${OBJ_DIR}/fischerc-mrt.o tests/mrt-test.cpp
	g++ ${GPP_OPTIONS} -o $@ ${OBJ_DIR}/fischerc-mrt.o tests/mrt-test.cpp

${BUILD_DIR}/oft-test.exe : err st ${OBJ_DIR}/fischerc-parse.o ${OBJ_DIR}/fischerc-mrt.o ${OBJ_DIR}/fischerc-oft.o tests/oft-test.cpp
	g++ ${GPP_OPTIONS} -o $@ ${err_OBJ_DIR}/* ${st_OBJ_DIR}/* ${OBJ_DIR}/fischerc-parse.o ${OBJ_DIR}/fischerc-mrt.o ${OBJ_DIR}/fischerc-oft.o tests/oft-test.cpp

${OBJ_DIR}/fischerc-parse.o: fischerc-parse.cpp
	${MKDIR}
	g++ ${GPP_OPTIONS} -c -o $@ $^

${OBJ_DIR}/fischerc-mrt.o: fischerc-mrt.cpp
	${MKDIR}
	g++ ${GPP_OPTIONS} -c -o $@ $^

${OBJ_DIR}/fischerc-oft.o: fischerc-oft.cpp
	${MKDIR}
	g++ ${GPP_OPTIONS} -c -o $@ $^

${OBJ_DIR}/fischerc-pass1.o: fischerc-pass1.cpp
	${MKDIR}
	g++ ${GPP_OPTIONS} -c -o $@ $^

${OBJ_DIR}/fischerc-pass2.o: fischerc-pass2.cpp
	${MKDIR}
	g++ ${GPP_OPTIONS} -c -o $@ $^

#clean
.PHONY: clean
clean : clean_st clean_lt clean_exp
	rm -rf build
	rm fischerc4.exe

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

#ot MODULE MAKE
.PHONY: ot clean_ot test_ot
ot :
	${MAKE} -C ${ot_DIR} all
clean_ot:
	${MAKE} -C ${ot_DIR} clean
test_ot :
	@echo "\n\tTESTING ot\n\n"
	${MAKE} -C ${ot_DIR} test
	@echo "\n\tFINISH TESTING ot\n\n"

#exp MODULE MAKE
.PHONY: exp clean_exp test_exp
exp : 
	${MAKE} -C ${exp_DIR} all
clean_exp:
	${MAKE} -C ${exp_DIR} clean
test_exp :
	@echo "\n\tTESTING exp\n\n"
	${MAKE} -C ${exp_DIR} test
	@echo "\n\tFINISH TESTING exp\n\n"

#err MODULE MAKE
.PHONY: err clean_err
err :
	${MAKE} -C ${err_DIR} all
clean_err:
	${MAKE} -C ${err_DIR} clean