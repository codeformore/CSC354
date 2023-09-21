BUILD_DIR=build
OBJ_DIR=${BUILD_DIR}/obj
MKDIR=@mkdir -p ${OBJ_DIR}

BST_DIR=bst
BST_OBJ_DIR=${BST_DIR}/${OBJ_DIR}

INCLUDES=${BST_DIR}
GPP_OPTIONS=-std=c++11 -g -I${BST_DIR}

.PHONY: run
run : all
	./fischerc1.exe

.PHONY: all
all : fischerc1.exe

.PHONY: test
test : test_bst
	@echo "TESTING COMPLETE"

fischerc1.exe : bst fischerc1.cpp
	g++ ${GPP_OPTIONS} -o $@ ${BST_OBJ_DIR}/* fischerc1.cpp

.PHONY: clean
clean : clean_bst
	rm -rf build
	rm fischerc1.exe

#BST MODULE MAKE
.PHONY: bst clean_bst test_bst
bst :
	${MAKE} -C ${BST_DIR} all
clean_bst:
	${MAKE} -C ${BST_DIR} clean
test_bst :
	@echo "\n\tTESTING BST\n\n"
	${MAKE} -C ${BST_DIR} test
	@echo "\n\tFINISH TESTING BST\n\n"