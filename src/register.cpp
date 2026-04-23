#include "register.hpp"
#include <cstdint>

Register::Register() : value(0) {}


void Register::operator=(uint16_t param) {
		value = param;
}

void Register::operator+=(uint16_t param) {
	    if (param + value > 65535) {
			value = 65535;
		} else {
			value += param;
		}
}

void Register::operator-=(uint16_t param) {
	   if (param > value) {
		   value = 0;
       } else {
		   value -= param;
	   }   
}

Register::operator uint16_t() const {
	   return value;
}
