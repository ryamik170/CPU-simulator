#include "instruction.hpp"
#include <string>
#include <vector>
#include <map>
using namespace std;

vector<string> split(string line) {
    vector<string> list;
    string strng = "";

    for (char c : line) {
        if (c != ' ') {
            strng = strng + string(1, c);
        } else if (!strng.empty()) {
            list.push_back(strng);
            strng = "";
        }
    }
    if (!strng.empty()) list.push_back(strng);
    return list;
}

//https://www.w3schools.com/cpp/cpp_maps.asp#:~:text=Loop%20Through%20a%20Map&text=You%20should%20use%20the%20auto,for%20each%20key%2Dvalue%20pair.
Opcode convert_string_to_opcode(const string& str) {
    static const map<string, Opcode> s_to_o = {
        {"SETv",  Opcode::SETv},
        {"SETr",  Opcode::SETr},
        {"ADDv",  Opcode::ADDv},
        {"ADDr",  Opcode::ADDr},
        {"SUBv",  Opcode::SUBv},
        {"SUBr",  Opcode::SUBr},
        {"PRINT", Opcode::PRINT},
        {"IFNZ",  Opcode::IFNZ},
        {"POP",   Opcode::POP},
        {"PUSH",  Opcode::PUSH},
        {"STORE", Opcode::STORE},
        {"LOAD",  Opcode::LOAD}
    };

    auto it = s_to_o.find(str);
    if (it != s_to_o.end()) return it->second;
    return Opcode::NONE;
}

Instruction::Instruction(const string& raw)
: opcode(Opcode::NONE) {
    operands[0] = nullptr;
    operands[1] = nullptr;

    vector<string> list = split(raw);

    Opcode opc = convert_string_to_opcode(list[0]);
    const_cast<Opcode&>(opcode) = opc;

    Operand operand;

	// 1er operande de l'instruction
    if (list.size() > 1) {
        if (!list[1].empty() && isdigit(list[1][0])) {
            operand.type = OperandType::NUMERIC;
            operand.parsed = static_cast<uint16_t>(stoi(list[1])); // comme c'est NUMERIC, on transforme directement le string en uint16_t
        } else {
            operand.type = OperandType::REGISTER;
            operand.parsed = static_cast<uint16_t>(list[1][0] - 'a'); // un char est un entier codé sur 8 bits, Mes registres sont déclarés dans un tableau de 4 éléments, a,b,c et d et pour les utiliser je dois donc avoir soit 0, 1, 2 ou 3 exemple tab[0] = a
        }
        operands[0] = new Operand{operand.type, operand.parsed};
    }
	// si on a plus de 2 éléments dans l'instruction, on aura 2 opérandes 
 
    if (list.size() > 2) {
        if (!list[2].empty() && isdigit(list[2][0])) {
            operand.type = OperandType::NUMERIC;
            operand.parsed = static_cast<uint16_t>(stoi(list[2]));
        } else {
            operand.type = OperandType::REGISTER;
            operand.parsed = static_cast<uint16_t>(list[2][0] - 'a'); // un char est un entier codé sur 8 bits, Mes registres sont déclarés dans un tableau de 4 éléments, a,b,c et d et pour les utiliser je dois donc avoir soit 0, 1, 2 ou 3 exemple tab[0] = a
        }
        operands[1] = new Operand{operand.type, operand.parsed};
    }
}
