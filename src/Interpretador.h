#ifndef INTERPRETADOR_H
#define INTERPRETADOR_H

#include "Command.h"

#include <iosfwd>
#include <vector>

class Interpretador {
public:
    // Each execute call starts with an empty stack and an empty variable map.
    void executar(const std::vector<Command>& comandos, std::ostream& saida) const;
};

#endif
