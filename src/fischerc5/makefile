BUILD_DIR=build
OBJ_DIR=${BUILD_DIR}/obj
MKDIR=@mkdir -p ${OBJ_DIR}

err_DIR=err
err_OBJ_DIR=${err_DIR}/${OBJ_DIR}

st_DIR=st
st_OBJ_DIR=${st_DIR}/${OBJ_DIR}

INCLUDES=-I${err_DIR} -I${st_DIR}
GPP_OPTIONS=-std=c++11 -g -I. ${INCLUDES}

#run and all
.PHONY: run
run : all
	./fischerc5.exe

.PHONY: all
all : fischerc5.exe

fischerc5.exe : fischerc5.cpp ${OBJ_DIR}/fischerc-pass1.o ${OBJ_DIR}/fischerc-pass2.o st err
	g++ ${GPP_OPTIONS} -o fischerc5.exe fischerc5.cpp ${OBJ_DIR}/fischerc-pass1.o ${OBJ_DIR}/fischerc-pass2.o ${st_OBJ_DIR}/* ${err_OBJ_DIR}/*

${OBJ_DIR}/fischerc-pass1.o : fischerc-pass1.cpp
	${MKDIR}
	g++ -c ${GPP_OPTIONS} -o $@ $^

${OBJ_DIR}/fischerc-pass2.o : fischerc-pass2.cpp
	${MKDIR}
	g++ -c ${GPP_OPTIONS} -o $@ $^

#clean
.PHONY: clean
clean : clean_st clean_err
	rm -rf build
	rm fischerc5.exe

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

#err MODULE MAKE
.PHONY: err clean_err
err :
	${MAKE} -C ${err_DIR} all
clean_err:
	${MAKE} -C ${err_DIR} clean