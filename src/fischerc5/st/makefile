BUILD_DIR=build
OBJ_DIR=${BUILD_DIR}/obj
MKDIR=@mkdir -p ${OBJ_DIR}
TEST_DIR=tests

err_DIR=../err
err_OBJ_DIR=${err_DIR}/${OBJ_DIR}

GPP_OPTIONS=-std=c++11 -g -I. -I${err_DIR}

.PHONY: all
all : ${BUILD_DIR}/bst_test.exe ${BUILD_DIR}/st_entry_test.exe ${BUILD_DIR}/st_test.exe ${BUILD_DIR}/stio_test.exe

.PHONY: test
test : ${BUILD_DIR}/bst_test.exe ${BUILD_DIR}/st_entry_test.exe ${BUILD_DIR}/st_test.exe ${BUILD_DIR}/stio_test.exe
	@echo "\nBEGIN TESTING\n"
	@echo "Testing BST"
	./${BUILD_DIR}/bst_test.exe
	@echo "Finished Testing BST"
	@echo "Testing ST_entry BST"
	./${BUILD_DIR}/st_entry_test.exe
	@echo "Finished Testing ST_entry BST"
	@echo "Testing ST"
	./${BUILD_DIR}/st_test.exe
	@echo "Finished Testing ST"
	@echo "Testing STIO"
	./${BUILD_DIR}/stio_test.exe
	@echo "Finished Testing STIO"
	@echo "TESTING COMPLETE\n"

${BUILD_DIR}/bst_test.exe : err tests/bst_test.cpp ${OBJ_DIR}/fischerc-st-entry.o ${OBJ_DIR}/fischerc-bst.o
	g++ ${GPP_OPTIONS} ${err_OBJ_DIR}/* tests/bst_test.cpp ${OBJ_DIR}/fischerc-st-entry.o ${OBJ_DIR}/fischerc-bst.o -o $@

${BUILD_DIR}/st_entry_test.exe : err tests/st_entry_test.cpp ${OBJ_DIR}/fischerc-st-entry.o ${OBJ_DIR}/fischerc-bst.o
	g++ ${GPP_OPTIONS} ${err_OBJ_DIR}/* tests/st_entry_test.cpp ${OBJ_DIR}/fischerc-st-entry.o ${OBJ_DIR}/fischerc-bst.o -o $@

${BUILD_DIR}/st_test.exe : err tests/st_test.cpp ${OBJ_DIR}/fischerc-st-entry.o ${OBJ_DIR}/fischerc-bst.o ${OBJ_DIR}/fischerc-st.o
	g++ ${GPP_OPTIONS} ${err_OBJ_DIR}/* tests/st_test.cpp ${OBJ_DIR}/fischerc-st-entry.o ${OBJ_DIR}/fischerc-bst.o ${OBJ_DIR}/fischerc-st.o -o $@

${BUILD_DIR}/stio_test.exe : err tests/stio_test.cpp ${OBJ_DIR}/fischerc-stio.o ${OBJ_DIR}/fischerc-st-entry.o ${OBJ_DIR}/fischerc-bst.o ${OBJ_DIR}/fischerc-st.o
	g++ ${GPP_OPTIONS} ${err_OBJ_DIR}/* tests/stio_test.cpp ${OBJ_DIR}/fischerc-stio.o ${OBJ_DIR}/fischerc-st-entry.o ${OBJ_DIR}/fischerc-bst.o ${OBJ_DIR}/fischerc-st.o -o $@

${OBJ_DIR}/fischerc-st-entry.o : fischerc-st-entry.cpp 
	${MKDIR}
	g++ ${GPP_OPTIONS} -c $^ -o $@

${OBJ_DIR}/fischerc-bst.o : fischerc-bst.cpp
	${MKDIR}
	g++ ${GPP_OPTIONS} -c $^ -o $@

${OBJ_DIR}/fischerc-st.o : fischerc-st.cpp
	${MKDIR}
	g++ ${GPP_OPTIONS} -c $^ -o $@

${OBJ_DIR}/fischerc-stio.o : fischerc-stio.cpp
	${MKDIR}
	g++ ${GPP_OPTIONS} -c $^ -o $@

.PHONY: clean
clean : 
	rm -rf ${BUILD_DIR}

#err MODULE MAKE
.PHONY: err clean_err
err :
	${MAKE} -C ${err_DIR} all
clean_err:
	${MAKE} -C ${err_DIR} clean