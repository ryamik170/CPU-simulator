//https://stackoverflow.com/questions/57856072/how-to-change-uint16-t-to-two-uint8-t
#include "memory.hpp"
#include <cstdlib>
#include <iostream>
#include <cstdint>
#include <cmath>

using namespace std;

//ecrit ou plus concretement l'ecriture se fait dans Mypair, a cause de la surcharge on ne pouvait pas pas ecrire mais en utilisant un Proxy cela est faisable
//return un MyPair modifiable

MyPair Memory::operator[](uint8_t address) {
	return MyPair(MEM[address], MEM[address + 1]);
}

//read
uint16_t Memory::operator[](uint8_t address) const {
	return (MEM[address] << 8) | MEM[address + 1];
}

void Memory::push(uint16_t value) {
	if (stack_pointer + 1 >= size) {
		exit(1);
	}
	uint8_t partA = static_cast<uint8_t>((value & 0xFF00) >> 8);
	uint8_t partB = static_cast<uint8_t>(value & 0x00FF);
	MEM[stack_pointer] = partA;
	MEM[stack_pointer + 1] = partB;
	stack_pointer += 2;
}

uint16_t Memory::pop() {
	if (stack_pointer < 2) {
		exit(1);
	}
	stack_pointer -= 2;
	return (MEM[stack_pointer] << 8) | MEM[stack_pointer + 1];  
}
