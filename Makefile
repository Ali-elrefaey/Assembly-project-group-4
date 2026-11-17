SRC = A/dec.cpp A/ldst.cpp B/alu.cpp C/mem.cpp C/svc.cpp C/main.cpp

iss: $(SRC) iss.h
	g++ -O2 -Wall -o iss $(SRC)

clean:
	rm -f iss
