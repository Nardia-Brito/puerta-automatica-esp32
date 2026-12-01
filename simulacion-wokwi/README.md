# Simulación en Wokwi

Primera versión del sistema, probada en el simulador [Wokwi](https://wokwi.com) antes de armar el circuito real.

**Cómo abrirla:** entra a [wokwi.com/projects/new/esp32](https://wokwi.com/projects/new/esp32), reemplaza el contenido de `sketch.ino` y `diagram.json` por los de esta carpeta y presiona el botón de play.

## Diferencias con la versión física

| En la simulación | En el prototipo real |
|---|---|
| LED azul en D26 representa la puerta abierta | Motor BO con L293D (D26 y D27) |
| Botón verde en D18 simula el sensor de paso | Sensor ultrasónico HC-SR04 (TRIG D18, ECHO D35) |
| La app se simula escribiendo `GET_CODE` en el monitor serie | App Android real por Bluetooth |
| Botón rojo de salida en D19 | Botón azul de salida en D19 |

Wokwi no tiene motor DC, por eso se usó un LED para representar la puerta.
