GPP_OPTIONS=-std=c++11 -g

all : fischerc-st-entry.o fischerc-bst.o fischerc-st.o 
	g++ ${GPP_OPTIONS} -o fischerc1.exe build/obj/fischerc-st-entry.o build/obj/fischerc-bst.o build/obj/fischerc-st.o fischerc1.cpp

run : all
	./fischerc1.exe

test : bst_test st_entry_test st_test
	@echo "\nBEGIN TESTING\n"
	@echo "Testing BST"
	./build/bst_test.exe
	@echo "Finished Testing BST"
	@echo "Testing ST_entry BST"
	./build/st_entry_test.exe
	@echo "Finished Testing ST_entry BST"
	@echo "Testing ST"
	./build/st_test.exe
	@echo "Finished Testing ST"
	@echo "TESTING COMPLETE\n"

bst_test : tests/bst_test.cpp fischerc-st-entry.o fischerc-bst.o buildDir
	g++ ${GPP_OPTIONS} -o build/bst_test.exe -I. build/obj/fischerc-st-entry.o build/obj/fischerc-bst.o tests/bst_test.cpp

st_entry_test : tests/st_entry_test.cpp fischerc-st-entry.o fischerc-bst.o buildDir
	g++ ${GPP_OPTIONS} -o build/st_entry_test.exe -I. build/obj/fischerc-st-entry.o build/obj/fischerc-bst.o tests/st_entry_test.cpp

st_test : tests/st_test.cpp fischerc-st-entry.o fischerc-bst.ofischerc-st.o buildDir
	g++ ${GPP_OPTIONS} -o build/st_test.exe -I. build/obj/fischerc-st.o build/obj/fischerc-st-entry.o build/obj/fischerc-bst.o tests/st_test.cpp

fischerc-st-entry.o : fischerc-st-entry.cpp buildDir
	g++ ${GPP_OPTIONS} -c fischerc-st-entry.cpp -o build/obj/fischerc-st-entry.o

fischerc-bst.o : fischerc-bst.cpp fischerc-bst.hpp buildDir
	g++ ${GPP_OPTIONS} -c fischerc-bst.cpp -o build/obj/fischerc-bst.o

fischerc-st.o : fischerc-st.hpp fischerc-st.cpp buildDir
	g++ ${GPP_OPTIONS} -c fischerc-st.cpp -o build/obj/fischerc-st.o

buildDir:
	@if [ ! -d "build" ]; then mkdir build; fi;
	@if [ ! -d "build/obj" ]; then mkdir build/obj; fi;

clean : 
	rm -rf build
	if [ -d "fischercst.exe" ]; then rm fischercst.exe; fi;