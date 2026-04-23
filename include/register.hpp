#ifndef REGISTER_HPP
#define REGISTER_HPP

#include <cstdint>

class Register {
private:
    uint16_t value; //je veux me souvenir de la valeur actuelle du registre, je dois stocker quelque part la valeur actuelle du registre. Sinon, la classe ne pourra pas se souvenir de sa valeur entre deux opérations

public:
    Register(); 

    void operator=(uint16_t param);
    void operator+=(uint16_t param);
    void operator-=(uint16_t param);
    operator uint16_t() const;
};



#endif
