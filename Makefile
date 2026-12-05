SRC = A/dec.cpp A/ldst.cpp B/alu.cpp C/mem.cpp C/svc.cpp C/main.cpp

all: iss

iss: $(SRC) iss.h
	g++ -std=c++17 -O2 -Wall -o iss $(SRC)

clean:
	rm -f iss
