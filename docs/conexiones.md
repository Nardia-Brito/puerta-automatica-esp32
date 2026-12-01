# Conexiones del circuito (versión física final)

Todas las tierras (GND) van unidas: ESP32, fuente externa, L293D y sensores comparten el mismo riel azul.
Pines según [`codigo/puerta_automatica/puerta_automatica.ino`](../codigo/puerta_automatica/puerta_automatica.ino).

## Resumen de pines del ESP32

| Pin ESP32 | Conectado a | Función |
|---|---|---|
| D26 | L293D pata 2 (Input 1) | Giro del motor, sentido A |
| D27 | L293D pata 7 (Input 2) | Giro del motor, sentido B |
| D18 | HC-SR04 TRIG | Disparo del ultrasónico |
| D35 | HC-SR04 ECHO | Lectura del eco (pin solo de entrada) |
| D19 | Botón azul | Botón de salida (INPUT_PULLUP, va a GND) |
| D5  | LED azul (+) | Indica apertura desde adentro |
| D2  | LED verde (+) | Indica que el sensor detectó el paso |
| D23 | Buzzer (+) | Sonidos de apertura, cierre y error |
| D21 | LCD SDA | Datos I2C |
| D22 | LCD SCL (en algunos módulos dice SCK) | Reloj I2C |
| D13, D12, D14, D32 | Teclado filas 1–4 | Teclado matricial 4×4 |
| D33, D25, D15, D4 | Teclado columnas 1–4 | Teclado matricial 4×4 |

## Driver de motor L293D

Muesca (media luna) hacia arriba: la pata 1 queda arriba a la izquierda.

| Pata | Nombre | Conectar a | Para qué sirve |
|---|---|---|---|
| 1 | Enable 1,2 | 5V (riel rojo) | Activa el lado izquierdo del chip. Sin esto el motor no se mueve |
| 2 | Input 1 | D26 | Señal de giro A |
| 3 | Output 1 | Motor, terminal A | Salida al motor |
| 4 | GND | GND (riel azul) | Tierra |
| 5 | GND | GND (riel azul) | Tierra |
| 6 | Output 2 | Motor, terminal B | Salida al motor |
| 7 | Input 2 | D27 | Señal de giro B |
| 8 | VCC 2 | Fuente externa (+) | Potencia del motor |
| 16 | VCC 1 | 5V (riel rojo) | Alimentación de la lógica del chip |

Si el motor gira al revés, se invierten los `HIGH/LOW` en el código (no hace falta recablear).

## Sensor ultrasónico HC-SR04

| Pata | Conectar a | Nota |
|---|---|---|
| VCC | 5V (riel rojo) | Con 3.3 V mide mal o no mide |
| GND | GND (riel azul) | |
| TRIG | D18 | |
| ECHO | D35 | |

## Pantalla LCD 16×2 con módulo I2C (dirección 0x27)

| Pata | Conectar a |
|---|---|
| GND | GND |
| VCC | 5V |
| SDA | D21 |
| SCL / SCK | D22 |

## Botón y LEDs

| Componente | Pata | Conectar a |
|---|---|---|
| Botón azul | Pata 1 | D19 |
| Botón azul | Pata 2 | GND (sin resistencia, usa la resistencia interna del ESP32) |
| LED azul | Larga (+) | D5 |
| LED azul | Corta (−) | Resistencia 220–330 Ω → GND |
| LED verde | Larga (+) | D2 |
| LED verde | Corta (−) | Resistencia 220–330 Ω → GND |
| Buzzer | + | D23 |
| Buzzer | − | GND |

## Alimentación

- **ESP32:** por USB (computadora o cargador).
- **Motor y protoboard:** módulo de fuente para protoboard alimentado con un adaptador de pared de 9–12 V.
- **GND común:** el negativo de la fuente externa tiene que estar unido al GND del ESP32.
