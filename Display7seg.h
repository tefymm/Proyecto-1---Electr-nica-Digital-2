
#ifndef DISPLAY7SEG_H
#define DISPLAY7SEG_H

#include <Arduino.h>

//Configurar pines display 
void configurarDisplay(void);

//Desplegar punto
void displayPunto(uint8_t punto);

//Desplegar número
void displayNum(uint8_t numero);

// Apagar todos los digitos
void apagarDigitos(void);

// Activar un digito
void activarDigito(uint8_t digito);

#endif
