#include "Display7seg.h"


//******************************************/
// Definiciones de segmentos
//******************************************/
#define SEG_A 23 // blanco J
#define SEG_B 22 //verde J
#define SEG_C 5 // gris J
#define SEG_D 19 //nefro J
#define SEG_E 21 //azul J
#define SEG_F 32 //gris J
#define SEG_G 17 //morado J
#define SEG_DP 18 //amarillo J



//******************************************/
// Definiciones de digitos
//******************************************/

#define DIGITO_1 16 //AMARILLO J
#define DIGITO_2 4 //ROJO J
#define DIGITO_3 2 // CAFE J

//******************************************/
// Configurar display
//******************************************/

void configurarDisplay(void)
{
    // Pines de segmentos
    uint8_t segmentos[] = {SEG_A, SEG_B, SEG_C, SEG_D,
                           SEG_E, SEG_F, SEG_G, SEG_DP};

    uint8_t digitos[] = {DIGITO_1,
                         DIGITO_2,
                         DIGITO_3};

    // Configurar segmentos
    for (int i = 0; i < 8; i++)
    {
        pinMode(segmentos[i], OUTPUT);
        digitalWrite(segmentos[i], LOW); // Apaga
    }

    // Configurar dígitos
    for (int i = 0; i < 3; i++)
    {
        pinMode(digitos[i], OUTPUT);
        digitalWrite(digitos[i], LOW);
    }
}

//******************************************/
// Punto decimal
//******************************************/

void displayPunto(uint8_t punto)
{
    if (punto == 1)
    {
        digitalWrite(SEG_DP, HIGH);
    }
    else
    {
        digitalWrite(SEG_DP, LOW);
    }
}


//******************************************/
// Mostrar numero
//******************************************/
void displayNum(uint8_t numero)
{
    // Apagar todos los segmentos
    digitalWrite(SEG_A, LOW);
    digitalWrite(SEG_B, LOW);
    digitalWrite(SEG_C, LOW);
    digitalWrite(SEG_D, LOW);
    digitalWrite(SEG_E, LOW);
    digitalWrite(SEG_F, LOW);
    digitalWrite(SEG_G, LOW);

    switch (numero)
    {
    case 0:
        digitalWrite(SEG_A, HIGH);
        digitalWrite(SEG_B, HIGH);
        digitalWrite(SEG_C, HIGH);
        digitalWrite(SEG_D, HIGH);
        digitalWrite(SEG_E, HIGH);
        digitalWrite(SEG_F, HIGH);
        break;

    case 1:
        digitalWrite(SEG_B, HIGH);
        digitalWrite(SEG_C, HIGH);
        break;

    case 2:
        digitalWrite(SEG_A, HIGH);
        digitalWrite(SEG_B, HIGH);
        digitalWrite(SEG_D, HIGH);
        digitalWrite(SEG_E, HIGH);
        digitalWrite(SEG_G, HIGH);
        break;

    case 3:
        digitalWrite(SEG_A, HIGH);
        digitalWrite(SEG_B, HIGH);
        digitalWrite(SEG_C, HIGH);
        digitalWrite(SEG_D, HIGH);
        digitalWrite(SEG_G, HIGH);
        break;

    case 4:
        digitalWrite(SEG_B, HIGH);
        digitalWrite(SEG_C, HIGH);
        digitalWrite(SEG_F, HIGH);
        digitalWrite(SEG_G, HIGH);
        break;

    case 5:
        digitalWrite(SEG_A, HIGH);
        digitalWrite(SEG_C, HIGH);
        digitalWrite(SEG_D, HIGH);
        digitalWrite(SEG_F, HIGH);
        digitalWrite(SEG_G, HIGH);
        break;

    case 6:
        digitalWrite(SEG_A, HIGH);
        digitalWrite(SEG_C, HIGH);
        digitalWrite(SEG_D, HIGH);
        digitalWrite(SEG_E, HIGH);
        digitalWrite(SEG_F, HIGH);
        digitalWrite(SEG_G, HIGH);
        break;

    case 7:
        digitalWrite(SEG_A, HIGH);
        digitalWrite(SEG_B, HIGH);
        digitalWrite(SEG_C, HIGH);
        break;

    case 8:
        digitalWrite(SEG_A, HIGH);
        digitalWrite(SEG_B, HIGH);
        digitalWrite(SEG_C, HIGH);
        digitalWrite(SEG_D, HIGH);
        digitalWrite(SEG_E, HIGH);
        digitalWrite(SEG_F, HIGH);
        digitalWrite(SEG_G, HIGH);
        break;

    case 9:
        digitalWrite(SEG_A, HIGH);
        digitalWrite(SEG_B, HIGH);
        digitalWrite(SEG_C, HIGH);
        digitalWrite(SEG_D, HIGH);
        digitalWrite(SEG_F, HIGH);
        digitalWrite(SEG_G, HIGH);
        break;

    default:
        // Si el número no es válido, deja el display apagado
        break;
    }
}

//******************************************/
// Apagar todos los digitos
//******************************************/
void apagarDigitos(void)
{    // Cada vez que se cambia de dígito
    digitalWrite(DIGITO_1, LOW);
    digitalWrite(DIGITO_2, LOW);
    digitalWrite(DIGITO_3, LOW);
}

//******************************************/
// Activar un digito
//******************************************/
void activarDigito(uint8_t digito)
{
    apagarDigitos();

    switch (digito)
    {
        case 1:
            digitalWrite(DIGITO_1, HIGH);
            break;

        case 2:
            digitalWrite(DIGITO_2, HIGH);
            break;

        case 3:
            digitalWrite(DIGITO_3, HIGH);
            break;

        default:
            break;
    }
}
