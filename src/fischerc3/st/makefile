BUILD_DIR=build
OBJ_DIR=${BUILD_DIR}/obj
MKDIR=@mkdir -p ${OBJ_DIR}
TEST_DIR=tests

GPP_OPTIONS=-std=c++11 -g -I.

.PHONY: all
all : ${OBJ_DIR}/fischerc-st-entry.o ${OBJ_DIR}/fischerc-bst.o ${OBJ_DIR}/fischerc-st.o ${OBJ_DIR}/fischerc-stio.o ${BUILD_DIR}/bst_test.exe ${BUILD_DIR}/st_entry_test.exe ${BUILD_DIR}/st_test.exe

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

${BUILD_DIR}/bst_test.exe : tests/bst_test.cpp ${OBJ_DIR}/fischerc-st-entry.o ${OBJ_DIR}/fischerc-bst.o
	g++ ${GPP_OPTIONS} $^ -o $@

${BUILD_DIR}/st_entry_test.exe : tests/st_entry_test.cpp ${OBJ_DIR}/fischerc-st-entry.o ${OBJ_DIR}/fischerc-bst.o
	g++ ${GPP_OPTIONS} $^ -o $@

${BUILD_DIR}/st_test.exe : tests/st_test.cpp ${OBJ_DIR}/fischerc-st-entry.o ${OBJ_DIR}/fischerc-bst.o ${OBJ_DIR}/fischerc-st.o
	g++ ${GPP_OPTIONS} $^ -o $@

${BUILD_DIR}/stio_test.exe : tests/stio_test.cpp ${OBJ_DIR}/fischerc-stio.o ${OBJ_DIR}/fischerc-st-entry.o ${OBJ_DIR}/fischerc-bst.o ${OBJ_DIR}/fischerc-st.o
	g++ ${GPP_OPTIONS} $^ -o $@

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

${OBJ_DIR}/err.o : err/err.cpp
	${MKDIR}
	g++ ${GPP_OPTIONS} -c -o $@ $^

.PHONY: clean
clean : 
	rm -rf ${BUILD_DIR}