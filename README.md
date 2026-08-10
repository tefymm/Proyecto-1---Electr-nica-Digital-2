# Proyecto 1 - Contenedor de Transporte Inteligente

## Universidad del Valle de Guatemala

**Curso:** BE3029 - Electrónica Digital 2  
**Estudiante:** Stephany Mejía  
**Microcontrolador:** ESP32 DevKit 1.0  
**Año:** 2026  

---

## Descripción

Este proyecto consiste en un contenedor de transporte inteligente diseñado para realizar inspecciones de temperatura en puntos de control durante el traslado de una carga.

El sistema utiliza un ESP32 y un sensor LM35 para medir la temperatura cuando el usuario presiona un botón. Dependiendo de la temperatura obtenida, se controla un LED RGB y una compuerta mediante un servomotor.

La temperatura se muestra en un display de 7 segmentos multiplexado y los datos también son enviados mediante WiFi a Adafruit IO para su visualización remota.

---

## Objetivos

- Medir la temperatura utilizando un sensor LM35 y un ESP32.
- Mostrar la temperatura mediante un display de 7 segmentos multiplexado.
- Controlar un LED RGB y un servomotor dependiendo de la temperatura.
- Enviar y visualizar los datos del sistema mediante Adafruit IO.

---

## Componentes utilizados

- ESP32 DevKit 1.0
- Sensor LM35
- Display de 7 segmentos de 4 dígitos
- LED RGB de cátodo común
- Servomotor
- Push button
- Transistores
- Resistencias
- Protoboard
- Cables de conexión

---

## Asignación de GPIO

### Sensor, botón, LED RGB y servomotor

```cpp
// Sensor LM35
#define LM35 34

// Botón
#define BOTON 35

// LED RGB cátodo común
#define LED_R 25
#define LED_G 26
#define LED_B 27

// Servomotor
#define SERVO 33
```

| Componente | GPIO |
|---|---:|
| LM35 | 34 |
| Botón | 35 |
| LED rojo | 25 |
| LED verde | 26 |
| LED azul | 27 |
| Servomotor | 33 |

### Display de 7 segmentos

Los pines correspondientes al display se encuentran definidos dentro de la librería `Display7seg`.

```cpp
// Segmentos
#define SEG_A 23
#define SEG_B 22
#define SEG_C 5
#define SEG_D 19
#define SEG_E 21
#define SEG_F 32
#define SEG_G 17
#define SEG_DP 18

// Dígitos utilizados
#define DIGITO_1 16
#define DIGITO_2 4
#define DIGITO_3 2
```

| Elemento del display | GPIO |
|---|---:|
| Segmento A | 23 |
| Segmento B | 22 |
| Segmento C | 5 |
| Segmento D | 19 |
| Segmento E | 21 |
| Segmento F | 32 |
| Segmento G | 17 |
| Punto decimal | 18 |
| Dígito 1 | 16 |
| Dígito 2 | 4 |
| Dígito 3 | 2 |

---

## Librerías utilizadas

El proyecto utiliza las librerías estándar de Arduino y una librería desarrollada específicamente para el control del display de 7 segmentos.

```cpp
#include <stdio.h>
#include <stdint.h>
#include <Arduino.h>

#include "Display7seg.h"
#include "config.h"
```

### `Display7seg.h`

Contiene los prototipos de las funciones utilizadas para controlar el display.

Entre las funciones principales se encuentran:

```cpp
configurarDisplay();
displayNum();
displayPunto();
apagarDigitos();
activarDigito();
```

### `Display7seg.cpp`

Contiene la implementación de las funciones para:

- Configurar los GPIO de los segmentos.
- Mostrar números del 0 al 9.
- Activar el punto decimal.
- Seleccionar cada dígito.
- Apagar los dígitos durante el multiplexado.

### `config.h`

Contiene la configuración utilizada para establecer la comunicación WiFi y la conexión con Adafruit IO.

---

## Funcionamiento

Al presionar el botón se genera una interrupción externa que activa una bandera. Posteriormente, el ESP32 realiza una lectura del sensor LM35.

La temperatura obtenida se muestra en el display y se utiliza para determinar el estado del sistema.

| Temperatura | Estado | LED | Compuerta |
|---|---|---|---|
| T < 23 °C | Riesgo por frío | Azul | Cerrada - 0° |
| 23 °C ≤ T ≤ 25 °C | Rango seguro | Verde | Media - 45° |
| 25 °C < T < 27 °C | Cerca del límite | Amarillo | Media - 45° |
| T ≥ 27 °C | Riesgo por calor | Rojo | Abierta - 90° |

---

## Lectura de temperatura

El sensor LM35 entrega aproximadamente 10 mV por cada grado Celsius.

La lectura se realiza mediante:

```cpp
milivoltios = analogReadMilliVolts(LM35);
temperatura = milivoltios / 10.0;
```

---

## Interrupción del botón

El botón está conectado al GPIO35 y utiliza una resistencia pull-down externa.

La interrupción se configura en flanco ascendente:

```cpp
attachInterrupt(digitalPinToInterrupt(BOTON), B1_ISR, RISING);
```

La ISR únicamente activa una bandera:

```cpp
void IRAM_ATTR B1_ISR(void)
{
    B1_presionado = true;
}
```

También se implementa un antirrebote de 200 ms.

---

## Display y multiplexado

La temperatura se muestra utilizando tres dígitos con un decimal.

Ejemplo:

```text
26.8
```

El display se controla mediante multiplexado utilizando un timer de hardware del ESP32.

La interrupción del timer ocurre cada 3000 microsegundos:

```cpp
timerAlarmWrite(timerDisplay, 3000, true);
```

En cada interrupción se activa uno de los tres dígitos:

```text
Dígito 1 -> Decenas
Dígito 2 -> Unidades y punto decimal
Dígito 3 -> Decimal
```

---

## LED RGB

El LED RGB indica visualmente el estado de la temperatura.

Los canales PWM utilizados son:

```cpp
#define CANAL_R 0
#define CANAL_G 1
#define CANAL_B 2
```

La frecuencia PWM es de 5000 Hz con una resolución de 8 bits.

El amarillo se obtiene combinando los canales rojo y verde.

---

## Servomotor

El servomotor está conectado al GPIO33 y controla la posición de la compuerta.

Las posiciones utilizadas son:

```cpp
#define COMPUERTA_CERRADA 0
#define COMPUERTA_MEDIA 45
#define COMPUERTA_ABIERTA 90
```

El servo trabaja mediante PWM a 50 Hz.

---

## Adafruit IO

El ESP32 se conecta mediante WiFi a Adafruit IO.

Se utilizan tres feeds:

```cpp
AdafruitIO_Feed *canalTemperatura = io.feed("temperatura");
AdafruitIO_Feed *canalLED = io.feed("led");
AdafruitIO_Feed *canalCompuerta = io.feed("compuerta");
```

Los feeds permiten visualizar:

- Temperatura actual.
- Historial de temperatura.
- Color del LED.
- Estado de la compuerta.

---

## Software utilizado

- Visual Studio Code
- PlatformIO
- Arduino Framework
- Adafruit IO

---

## Video de funcionamiento

Video demostrativo del funcionamiento del proyecto:

**YouTube:**  
Agregar enlace del video
