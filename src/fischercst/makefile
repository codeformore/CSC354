bst.o : bst.cpp bst.hpp
	g++ -c bst.cpp -o build/obj/bst.o

bst_test : bst_test.cpp bst.o
	g++ -o build/bst_test.exe build/obj/bst.o bst_test.cpp

test : bst_test
	@echo "\nBEGIN TESTING\n"
	./build/bst_test.exe
	@echo "TESTING COMPLETE\n"

clean : 
	rm -rf build/*
	mkdir build/obj