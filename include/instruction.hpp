#ifndef INSTRUCTION_HPP
#define INSTRUCTION_HPP

#include <cstdint>
#include <string>
#include <vector>
using namespace std;

enum class Opcode {
	 NONE,
	 SETv,
	 SETr,
	 ADDr,
	 ADDv,
	 SUBr,
	 SUBv,
	 PRINT,
	 IFNZ,
	 POP,
	 PUSH,
	 STORE,
	 LOAD,
};

enum class OperandType {
	 NUMERIC,
	 REGISTER
};

struct Operand {
	 OperandType type;
	 uint16_t parsed;       
};

struct Instruction {
	const Opcode opcode;
	const Operand* operands[2];    //tableau de 2 pointeurs contenant des références à 2 opérandes
	
	Instruction(const string& raw);
	inline ~Instruction(){
		delete operands[0];
		delete operands[1];
		}
	
	private:
		Instruction(std::vector<std::string> const & list);
};

#endif
