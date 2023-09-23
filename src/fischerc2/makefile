BUILD_DIR=build
OBJ_DIR=${BUILD_DIR}/obj
MKDIR=@mkdir -p ${OBJ_DIR}

st_DIR=st
st_OBJ_DIR=${st_DIR}/${OBJ_DIR}

INCLUDES=${st_DIR}
GPP_OPTIONS=-std=c++11 -g -I${st_DIR}

.PHONY: run
run : all
	./fischerc2.exe

.PHONY: all
all : fischerc2.exe

.PHONY: test
test : test_st
	@echo "TESTING COMPLETE"

fischerc2.exe : st fischerc2.cpp
	g++ ${GPP_OPTIONS} -o $@ ${st_OBJ_DIR}/* fischerc2.cpp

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