#ifndef MEMORY_HPP
#define MEMORY_HPP

#include <cstdint>
#include <iostream>

class MyPair {
public:
    MyPair(uint8_t& i1, uint8_t& i2) : int1(i1), int2(i2) {}

    void operator=(uint16_t value) {
        int1 = static_cast<uint8_t>((value & 0xFF00) >> 8);
        int2 = static_cast<uint8_t>(value & 0x00FF);
    }

    operator uint16_t() const {
        return (int1 << 8) | int2;
    }

    uint8_t& int1;
    uint8_t& int2;
};

class Memory {
	public:
		inline Memory(uint8_t nbytes) {
			MEM = new uint8_t[nbytes];
			size = nbytes;
			stack_pointer = 0;
			for (int i = 0; i < size; ++i) MEM[i] = 0;
		}

		inline ~Memory() {
			delete[] MEM;
		}

		MyPair operator[](uint8_t address);         // lecture/écriture
		uint16_t operator[](uint8_t address) const; // lecture seule

		void push(uint16_t value);
		uint16_t pop();

	private:
		uint8_t* MEM;
		uint8_t size;
		uint8_t stack_pointer;
};


//class Memory {
//	private:
//		uint8_t* MEM;
//		uint8_t size;
//		uint8_t stack_pointer;
		
//	public:
//		inline Memory(uint8_t nbytes);
//		inline ~Memory();

		//surcharge de l'opérateur [] pour lire et ecrire
//		void operator[](uint8_t address, uint16_t value);  //ecrire
//		uint16_t operator[](uint8_t address); //lire
		
//		uint16_t pop();
//		void push(uint16_t value);
//};
//void write(uint8_t address, uint16_t value);
//uint16_t read(uint8_t address);
//void test();

#endif
