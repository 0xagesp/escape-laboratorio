#include "TerminalBase.h"
TerminalBase::TerminalBase(std::string nombre, int zona)
    : Mecanismo(nombre, zona){
    activada=false;
}
bool TerminalBase::cumpleCondicion()const{
    return !activada;
}
bool TerminalBase::interactuarTerminal(){
    if(cumpleCondicion()){
        activada=true;
        reparado=true;
        return true;
    }
    return false;
}