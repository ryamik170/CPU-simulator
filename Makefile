# etudiant : Ryan Emeraude Mikobi
# matricule : 000590963
# Cours: langage de programmation - Project Phase 3

EXEC := exec
SRC := src/main.cpp src/register.cpp src/instruction.cpp src/memory.cpp
INCLUDE := include
CXX := g++
CXXFLAGS := -Wall -Wextra -std=c++20 -I$(INCLUDE)

$(EXEC): $(SRC)
	$(CXX) $(CXXFLAGS) -o $(EXEC) $(SRC)

run1: $(EXEC)
	./$(EXEC) programs/example1.txt

run2: $(EXEC)
	./$(EXEC) programs/example2.txt

run3: $(EXEC)
	./$(EXEC) programs/example3.txt

test: $(EXEC)
	python3 tests3.py ./$(EXEC)

clean:
	rm -f $(EXEC) *.o
