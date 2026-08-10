# Proyecto 1 - Contenedor de Transporte Inteligente

## Universidad del Valle de Guatemala

**Curso:** BE3029 - Electrónica Digital 2  
**Estudiante:** Stephany Mejía  
**Microcontrolador:** ESP32 DevKit 1.0  
**Fecha:** 2026  

--- 

## Descripción del proyecto

Este proyecto consiste en el diseño e implementación de un contenedor de transporte inteligente para realizar inspecciones de temperatura en puntos de control durante el traslado de una carga.

El sistema utiliza un ESP32 como microcontrolador principal. La medición se realiza cuando el encargado presiona un botón, momento en el cual el sistema obtiene la temperatura mediante un sensor LM35.

Dependiendo de la temperatura obtenida, el sistema determina el estado térmico de la carga y realiza diferentes acciones mediante un LED RGB y una compuerta controlada por un servomotor.

La temperatura se muestra localmente mediante un display de 7 segmentos multiplexado y la información también se envía mediante WiFi a Adafruit IO para su visualización remota.

---

## Objetivos

- Implementar la lectura de temperatura mediante un sensor analógico LM35.
- Utilizar una interrupción externa para detectar la pulsación de un botón.
- Mostrar la temperatura utilizando un display de 7 segmentos multiplexado.
- Implementar un timer para controlar el multiplexado del display.
- Utilizar PWM para controlar un LED RGB.
- Controlar la posición de una compuerta mediante un servomotor.
- Clasificar diferentes condiciones de temperatura.
- Enviar información mediante WiFi a Adafruit IO.
- Visualizar la temperatura y el estado del sistema mediante un dashboard.

---

## Componentes utilizados

- ESP32 DevKit 1.0
- Sensor de temperatura LM35
- Display de 7 segmentos
- LED RGB de cátodo común
- Servomotor
- Push button
- Resistencias
- Transistores para el multiplexado del display
- Protoboard
- Cables de conexión
- Fuente de alimentación

---

## Funcionamiento general

El sistema permanece a la espera de que el usuario presione el botón de inspección.

Cuando se detecta una pulsación, una interrupción externa activa una bandera. Posteriormente, dentro del programa principal, se realiza la lectura del sensor LM35.

La temperatura obtenida se utiliza para realizar tres acciones principales:

1. Mostrar la temperatura en el display de 7 segmentos.
2. Determinar el color correspondiente en el LED RGB y la posición de la compuerta.
3. Enviar la información a Adafruit IO.

El sistema posee cuatro estados dependiendo de la temperatura medida.

| Temperatura | Estado | LED RGB | Posición de compuerta |
|---|---|---|---|
| T < 23 °C | Riesgo por frío | Azul | Cerrada, 0° |
| 23 °C ≤ T ≤ 25 °C | Rango seguro | Verde | Media, 45° |
| 25 °C < T < 27 °C | Cerca del límite | Amarillo | Media, 45° |
| T ≥ 27 °C | Riesgo por calor | Rojo | Abierta, 90° |

---

## Sensor de temperatura LM35

Para medir la temperatura se utiliza un sensor LM35 conectado a una entrada analógica del ESP32.

El ESP32 obtiene directamente el voltaje calibrado del sensor en milivoltios mediante:

```cpp
milivoltios = analogReadMilliVolts(LM35);
```

El LM35 proporciona aproximadamente 10 mV por cada grado Celsius. Por esta razón, la temperatura se obtiene mediante:

```cpp
temperatura = milivoltios / 10.0;
```

La temperatura calculada se almacena como un valor `float` y se utiliza posteriormente para controlar los demás elementos del sistema.

---

## Push button e interrupción externa

El sistema realiza una nueva medición cuando se presiona un push button.

El botón está conectado al GPIO35 del ESP32 y utiliza una resistencia pull-down externa.

La detección de la pulsación se realiza mediante una interrupción externa en flanco ascendente:

```cpp
attachInterrupt(digitalPinToInterrupt(BOTON), B1_ISR, RISING);
```

La rutina de interrupción únicamente modifica una bandera:

```cpp
void IRAM_ATTR B1_ISR(void)
{
    B1_presionado = true;
}
```

La lectura del sensor y el control de los demás componentes se realizan posteriormente dentro del programa principal.

También se implementa un tiempo de antirrebote de 200 ms para evitar múltiples detecciones provocadas por una sola pulsación.

---

## Display de 7 segmentos

La temperatura obtenida se muestra mediante tres dígitos de un display de 7 segmentos.

El formato utilizado permite visualizar:

```text
Decenas - Unidades - Decimal
```

Por ejemplo:

```text
26.8
```

Para controlar los tres dígitos se utiliza multiplexado.

En lugar de mantener todos los dígitos activados simultáneamente, el ESP32 enciende cada uno durante un intervalo muy pequeño. Debido a la velocidad de conmutación, visualmente se perciben los tres dígitos encendidos al mismo tiempo.

---

## Timer para multiplexado

El multiplexado del display se controla utilizando un timer de hardware del ESP32.

El timer utiliza un divisor de 80:

```cpp
timerDisplay = timerBegin(0, 80, true);
```

Posteriormente se configura una interrupción cada 3000 microsegundos:

```cpp
timerAlarmWrite(timerDisplay, 3000, true);
```

Esto equivale a una interrupción aproximadamente cada 3 ms.

Dentro de la ISR se realiza el cambio entre los tres dígitos:

```text
Dígito 1 -> Decenas
Dígito 2 -> Unidades y punto decimal
Dígito 3 -> Decimal
```

Antes de activar el siguiente dígito, todos los displays son apagados para evitar efectos visuales no deseados.

---

## Librería del display

Para organizar el control del display de 7 segmentos se desarrolló una librería independiente.

Los archivos utilizados son:

```text
Display7seg.h
Display7seg.cpp
```

La librería contiene las funciones necesarias para:

- Configurar los GPIO del display.
- Mostrar números del 0 al 9.
- Controlar el punto decimal.
- Apagar los dígitos.
- Activar individualmente cada dígito.

Esto permite separar el control del display del programa principal.

---

## LED RGB

El sistema utiliza un LED RGB de cátodo común para representar visualmente el estado térmico de la carga.

Los GPIO utilizados son:

| Color | GPIO |
|---|---:|
| Rojo | 25 |
| Verde | 26 |
| Azul | 27 |

Cada color utiliza un canal PWM independiente.

```cpp
#define CANAL_R 0
#define CANAL_G 1
#define CANAL_B 2
```

Los canales del LED trabajan a una frecuencia de 5000 Hz y una resolución de 8 bits.

El color seleccionado depende de la temperatura obtenida:

```text
Azul      -> Riesgo por frío
Verde     -> Rango seguro
Amarillo  -> Cerca del límite
Rojo      -> Riesgo por calor
```

El amarillo se obtiene mediante la combinación de los canales rojo y verde.

---

## Control de la compuerta

La compuerta del sistema es controlada mediante un servomotor conectado al GPIO33.

El servomotor trabaja mediante PWM a una frecuencia de 50 Hz y utiliza un canal independiente de los utilizados por el LED RGB.

Se utilizan tres posiciones:

| Estado | Ángulo |
|---|---:|
| Cerrada | 0° |
| Media | 45° |
| Abierta | 90° |

La posición se determina automáticamente dependiendo del rango de temperatura.

Para temperaturas bajas, la compuerta permanece cerrada. En condiciones normales o cercanas al límite se mantiene en una posición media. Cuando existe riesgo por calor, la compuerta se abre.

---

## Adafruit IO

El proyecto utiliza Adafruit IO para visualizar de manera remota la información obtenida por el ESP32.

El ESP32 se conecta a Internet mediante WiFi y posteriormente establece comunicación con Adafruit IO.

En el programa se utilizan tres feeds:

```text
temperatura
led
compuerta
```

### Feed de temperatura

Almacena la temperatura obtenida mediante el LM35.

```cpp
canalTemperatura->save(temperatura);
```

### Feed del LED

Almacena el color correspondiente al estado actual utilizando formato hexadecimal.

Los valores utilizados son:

```text
Azul      -> #0000FF
Verde     -> #00FF00
Amarillo  -> #FFFF00
Rojo      -> #FF0000
```

### Feed de la compuerta

Almacena el estado de la compuerta:

```text
Cerrada
Medio
Abierta
```

---

## Dashboard

El dashboard de Adafruit IO permite visualizar el funcionamiento del sistema de manera remota.

Se muestran los siguientes elementos:

- Temperatura actual.
- Historial de temperatura.
- Color correspondiente al estado térmico.
- Estado de la compuerta.

Cada vez que se realiza una nueva inspección, los datos obtenidos son enviados a los feeds correspondientes.

---

## Pines utilizados

| Componente | GPIO |
|---|---:|
| LM35 | 34 |
| Push button | 35 |
| LED rojo | 25 |
| LED verde | 26 |
| LED azul | 27 |
| Servomotor | 33 |

Los pines correspondientes al display de 7 segmentos se encuentran definidos dentro de la librería `Display7seg`.

---

## Secuencia de funcionamiento

La secuencia general del sistema es:

```text
Inicio
  |
  v
Conexión con Adafruit IO
  |
  v
Configuración del ESP32
  |
  v
Configuración de GPIO y PWM
  |
  v
Configuración del display y timer
  |
  v
Esperar pulsación del botón
  |
  v
Activar interrupción
  |
  v
Leer LM35
  |
  v
Calcular temperatura
  |
  v
Evaluar rango de temperatura
  |
  +----------------------+
  |                      |
  v                      v
Actualizar LED       Mover servo
  |                      |
  +----------+-----------+
             |
             v
Mostrar temperatura
en el display
             |
             v
Enviar información
a Adafruit IO
             |
             v
Esperar nueva pulsación
```

---

## Comunicación y monitoreo serial

El proyecto utiliza una comunicación serial a:

```text
115200 baudios
```

El Monitor Serial permite observar información como:

```text
Voltaje: 0.268 V
Temperatura: 26.8 °C
Estado: Cerca del limite
Color LED: Amarillo
Compuerta: Medio
Angulo del servo: 45 grados
```

Esto permite verificar el funcionamiento del sensor y de las diferentes respuestas del sistema.

---

## Estructura del proyecto

El proyecto fue desarrollado utilizando PlatformIO con el framework de Arduino.

La organización general es:

```text
Proyecto-1/
|
├── include/
│   ├── Display7seg.h
│   └── config.h
|
├── src/
│   ├── main.cpp
│   └── Display7seg.cpp
|
├── platformio.ini
└── README.md
```

---

## Herramientas utilizadas

- ESP32
- Arduino Framework
- PlatformIO
- Visual Studio Code
- Adafruit IO

---

## Video de funcionamiento

El funcionamiento completo del proyecto se presenta en el siguiente video:

**YouTube:**  
Agregar enlace del video

En el video se demuestra:

- Lectura de temperatura.
- Funcionamiento del push button.
- Visualización en el display.
- Cambio de color del LED RGB.
- Movimiento de la compuerta.
- Comunicación con Adafruit IO.
- Visualización de los datos en el dashboard.

---

## Autor

**Stephany Mejía**  
Universidad del Valle de Guatemala  
BE3029 - Electrónica Digital 2  
2026
