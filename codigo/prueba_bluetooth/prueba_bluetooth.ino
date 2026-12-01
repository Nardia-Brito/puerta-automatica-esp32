#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

void setup() {
  // Bluetooth con nombre que espera la app
  SerialBT.begin("ESP32-PUERTA");
}

void loop() {

  if (SerialBT.available()) {

    String mensaje = SerialBT.readStringUntil('\n');
    mensaje.trim();

    // La app pide un código
    if (mensaje == "GET_CODE") {

      // Generar nuevo código de 4 dígitos
      String codigo = String(random(1000, 9999));

      // Enviar a la app
      SerialBT.println(codigo);
    }
  }
}
