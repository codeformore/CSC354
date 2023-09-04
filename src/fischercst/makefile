buildDir:
	@if [ ! -d "build" ]; then mkdir build; fi;
	@if [ ! -d "build/obj" ]; then mkdir build/obj; fi;

st_entry.o : st_entry.cpp buildDir
	g++ -c st_entry.cpp -o build/obj/st_entry.o

bst.o : bst.cpp bst.hpp buildDir
	g++ -c bst.cpp -o build/obj/bst.o

st.o : st.hpp st.cpp buildDir
	g++ -c st.cpp -o build/obj/st.o

bst_test : bst_test.cpp st_entry.o bst.o st.o buildDir
	g++ -o build/bst_test.exe build/obj/st_entry.o build/obj/bst.o build/obj/st.o bst_test.cpp 

test : bst_test
	@echo "\nBEGIN TESTING\n"
	./build/bst_test.exe
	@echo "TESTING COMPLETE\n"

clean : 
	rm -rf build/*