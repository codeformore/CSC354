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

INCLUDES=-I${st_DIR} -I${lt_DIR}
GPP_OPTIONS=-std=c++11 -g ${INCLUDES}

#run, all, and test
.PHONY: run
run : all
	./fischerc3.exe

.PHONY: all
all : fischerc3.exe

.PHONY: test
test : test_st test_lt test_exp
	@echo "TESTING COMPLETE"

#Compile Commands
fischerc3.exe : lt st exp ot fischerc3.cpp ${OBJ_DIR}/err.o 
	g++ ${GPP_OPTIONS} -o $@ ${OBJ_DIR}/err.o ${ot_OBJ_DIR}/* ${lt_OBJ_DIR}/* ${st_OBJ_DIR}/* ${exp_OBJ_DIR}/* fischerc3.cpp

${OBJ_DIR}/err.o : err/err.cpp
	${MKDIR}
	g++ ${GPP_OPTIONS} -c -o $@ $^

#clean
.PHONY: clean
clean : clean_st clean_lt clean_exp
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