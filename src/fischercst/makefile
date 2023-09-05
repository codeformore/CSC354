GPP_OPTIONS=-std=c++11 -g

all : st_entry.o bst.o st.o 
	g++ ${GPP_OPTIONS} -o fischercst.exe build/obj/st_entry.o build/obj/bst.o build/obj/st.o fischercst.cpp

run : all
	./fischercst.exe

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

bst_test : tests/bst_test.cpp st_entry.o bst.o buildDir
	g++ ${GPP_OPTIONS} -o build/bst_test.exe -I. build/obj/st_entry.o build/obj/bst.o tests/bst_test.cpp

st_entry_test : tests/st_entry_test.cpp st_entry.o bst.o buildDir
	g++ ${GPP_OPTIONS} -o build/st_entry_test.exe -I. build/obj/st_entry.o build/obj/bst.o tests/st_entry_test.cpp

st_test : tests/st_entry_test.cpp st_entry.o bst.o st.o buildDir
	g++ ${GPP_OPTIONS} -o build/st_test.exe -I. build/obj/st.o build/obj/st_entry.o build/obj/bst.o tests/st_test.cpp

st_entry.o : st_entry.cpp buildDir
	g++ ${GPP_OPTIONS} -c st_entry.cpp -o build/obj/st_entry.o

bst.o : bst.cpp bst.hpp buildDir
	g++ ${GPP_OPTIONS} -c bst.cpp -o build/obj/bst.o

st.o : st.hpp st.cpp buildDir
	g++ ${GPP_OPTIONS} -c st.cpp -o build/obj/st.o

buildDir:
	@if [ ! -d "build" ]; then mkdir build; fi;
	@if [ ! -d "build/obj" ]; then mkdir build/obj; fi;

clean : 
	rm -rf build
	if [ -d "fischercst.exe" ]; then rm fischercst.exe; fi;