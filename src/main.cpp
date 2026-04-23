// étudiant  : Ryan Mikobi
// Matricule : 000590963
// faculté   : Science informatique
// Cours     : Langage de programmation phase1
// Professeur: Christophe Petit

#include "memory.hpp"
#include "register.hpp"
#include "instruction.hpp"
#include <iostream>
#include <string>
#include <fstream>                                               //utile pour pouvoir lire le fichier program.txt comme donner dans l'énoncé
#include <cstdint>                                               //utile pour pouvoir utiliser le type uint16_t
																 // utilisation de uint16_t et non pas d'un int ( pour eviter un warning et surtout pour ne pas dépasser une valeur de 16 bits vu qu'un entier n'a pas de taille fixe.)
																 // rappel pour moi. uint16_t == entier non signé sur 16 bits
#include <vector>

using namespace std;

// help_exec est une fonction qui va me permettre d'alléger la fonction exec ( pour eviter que la fonction contienne trop de ligne de code ) 

uint16_t help_exec(Register regs[], Memory& mem, const Instruction& instr, bool& skip) {
    const Operand* op1 = instr.operands[0];  // pointeur vers un operand. Dans instruction je déclare const Operand* operands[2] qui est un tableau de 2 pointeurs..
    const Operand* op2 = instr.operands[1];  // pointeur vers un operand.       ... et dans mon constructeur je déclare operands[0] = new Operand{...};
                                             // exemple pointeur 0x556abcde , op1 = { type=REGISTER, parsed=0 }
                                             // op2 = { type=NUMERIC, parsed=10 }
    uint16_t val2 = 0;
    if (op2 != nullptr) {
		if (op2->type == OperandType::REGISTER) {
			val2 = regs[op2->parsed];
		} else {
			val2 = op2->parsed;
		}
	}

    switch (instr.opcode) {
        case Opcode::SETv:
            regs[op1->parsed] = val2;  //regs[0] += 10 deferencement puis j'accede a parsed
            break;

        case Opcode::SETr:
            regs[op1->parsed] = regs[op2->parsed]; //deferencement puis j'accede a parsed
            break;
		
		//op1 doit etre le registre de destination
		//val2 doit etre soit un nombre soit un autre registre
        case Opcode::ADDv:
        case Opcode::ADDr:
            regs[op1->parsed] += val2; 
            break;
		
		//op1 doit etre le registre de destination
		//val2 doit etre soit un nombre soit un autre registre
        case Opcode::SUBv:
        case Opcode::SUBr:
            regs[op1->parsed] -= val2;
            break;

        case Opcode::PRINT:
			//cout << "je suis rentrer dans le print en bien" << endl;
            cout << static_cast<uint16_t>(regs[op1->parsed]) << endl;
            break;

        case Opcode::IFNZ:
            if (regs[op1->parsed] == 0) {skip = true;};
            break;

        case Opcode::PUSH:
            mem.push(static_cast<uint16_t>(regs[op1->parsed]));
            break;

        case Opcode::POP:
            regs[op1->parsed] = mem.pop();
            break;

        case Opcode::STORE:
            mem[op1->parsed] = static_cast<uint16_t>(regs[op2->parsed]);
            break;

        case Opcode::LOAD:
            regs[op2->parsed] = mem[op1->parsed];
            break;

        default:
            break;
    }

    if (op1 != nullptr) {
		return static_cast<uint16_t>(regs[op1->parsed]);
	}
}

void exec(const string& program_path) {	
	Register registers[4]; //a = 0, b = 1, c = 2, d = 3;
	Memory mem(256 - 1);
	bool skip = false;

	ifstream readfile(program_path);
	if (!readfile) {
		cerr << "Error: cannot open file " << program_path << endl;
		return;
	}
	string line;

	while (getline(readfile, line)) {
		if (skip == true) {
			skip = false;
			continue;
		}
		//cout << "EXECUTING: " << line << endl;
		Instruction instr(line);
		
		//if (instr.opcode == Opcode::None) {continue;}
		
		help_exec(registers, mem, instr, skip);
		
	}
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cout << "Usage: ./exec <program file>" << std::endl;
        return 1;
    }

    exec(argv[1]);
    return 0;
}
