main: source_program.cpp
	g++ -std=c++11 source_program.cpp -o main
clean:
	rm -f *.o main