/*
 * Puerta automática inteligente con ESP32 (versión física final)
 * ---------------------------------------------------------------
 * - La app del celular pide un código por Bluetooth ("GET_CODE").
 * - El ESP32 genera un código de 4 dígitos de un solo uso.
 * - Se ingresa en el teclado 4x4 (# = confirmar, * = borrar).
 * - Si es correcto, el motor BO mueve la puerta (piñón-cremallera).
 * - El sensor ultrasónico espera a que la persona cruce y luego cierra.
 * - Botón azul interior: abre sin código (salida).
 * - Buzzer con sonidos distintos para abrir, cerrar y error
 *   (pensado para personas con baja visión).
 *
 * Librerías: LiquidCrystal I2C (Frank de Brabander), Keypad (Mark Stanley).
 * BluetoothSerial viene incluida con el paquete de placas ESP32.
 * Conexiones completas en docs/conexiones.md
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include "BluetoothSerial.h"

// --- OBJETOS ---
BluetoothSerial SerialBT;
LiquidCrystal_I2C lcd(0x27, 16, 2);

// --- PINES ---
#define PIN_MOTOR_A  26
#define PIN_MOTOR_B  27

// SISTEMA AZUL (SALIDA)
#define PIN_BOTON_AZUL 19
#define PIN_LED_AZUL   5

// SISTEMA VERDE (SENSOR ULTRASÓNICO + LED)
#define PIN_TRIG       18  // Trig del Sensor
#define PIN_ECHO       35  // Echo del Sensor
#define PIN_LED_VERDE  2   // Led Verde

#define PIN_BUZZER     23

// --- TECLADO ---
const byte FILAS = 4;
const byte COLUMNAS = 4;
char keys[FILAS][COLUMNAS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte pinesFilas[FILAS] = {13, 12, 14, 32};
byte pinesColumnas[COLUMNAS] = {33, 25, 15, 4};

Keypad teclado = Keypad(makeKeymap(keys), pinesFilas, pinesColumnas, FILAS, COLUMNAS);

// VARIABLES
String codigoSecreto = "";
String codigoIngresado = "";

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32-PUERTA");

  lcd.init();
  lcd.backlight();

  pinMode(PIN_MOTOR_A, OUTPUT);
  pinMode(PIN_MOTOR_B, OUTPUT);
  pinMode(PIN_LED_AZUL, OUTPUT);
  pinMode(PIN_BOTON_AZUL, INPUT_PULLUP);
  pinMode(PIN_BUZZER, OUTPUT);

  pinMode(PIN_LED_VERDE, OUTPUT);
  pinMode(PIN_TRIG, OUTPUT); // TRIG como Salida
  pinMode(PIN_ECHO, INPUT);  // ECHO como Entrada

  digitalWrite(PIN_MOTOR_A, LOW);
  digitalWrite(PIN_MOTOR_B, LOW);
  digitalWrite(PIN_LED_AZUL, LOW);
  digitalWrite(PIN_LED_VERDE, LOW);

  mensajeInicial();
}

void loop() {
  // 1. BLUETOOTH
  if (SerialBT.available()) {
    String mensaje = SerialBT.readStringUntil('\n');
    mensaje.trim();
    if (mensaje == "GET_CODE") {
       generarNuevoCodigo();
    }
  }

  // 2. BOTÓN AZUL (SALIDA)
  if (digitalRead(PIN_BOTON_AZUL) == LOW) {
    delay(50);
    if (digitalRead(PIN_BOTON_AZUL) == LOW) {
       abrirPuerta(true);
    }
  }

  // 3. TECLADO
  char tecla = teclado.getKey();
  if (tecla) {
    tone(PIN_BUZZER, 2500, 50);
    if (tecla == '#') {
      verificarCodigo();
    } else if (tecla == '*') {
      codigoIngresado = "";
      actualizarPantallaCodigo();
    } else {
      if (codigoSecreto.length() > 0) {
        codigoIngresado += tecla;
        actualizarPantallaCodigo();
      }
    }
  }
}

// --- FUNCIONES ---

int obtenerDistancia() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  long duracion = pulseIn(PIN_ECHO, HIGH);
  int distancia = duracion * 0.034 / 2;
  return distancia;
}

void mensajeInicial() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("APP: Get Code");
  lcd.setCursor(0, 1);
  lcd.print("O pulse Azul");
}

void generarNuevoCodigo() {
  int num = random(1000, 9999);
  codigoSecreto = String(num);
  codigoIngresado = "";
  SerialBT.println(codigoSecreto);
  lcd.clear();
  lcd.print("CODIGO ENVIADO");
  tone(PIN_BUZZER, 1000, 100);
  delay(1000);
  actualizarPantallaCodigo();
}

void actualizarPantallaCodigo() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Ingrese Codigo:");
  lcd.setCursor(0, 1);
  if(codigoIngresado.length() > 0){
     String asteriscos = "";
     for(int i=0; i<codigoIngresado.length(); i++){
       asteriscos += "*";
     }
     lcd.print(asteriscos);
  }
}

void verificarCodigo() {
  if (codigoIngresado == codigoSecreto && codigoSecreto.length() > 0) {
    lcd.clear();
    lcd.print("ACCESO CORRECTO");
    digitalWrite(PIN_LED_VERDE, HIGH);
    tone(PIN_BUZZER, 2000, 100); delay(100); tone(PIN_BUZZER, 3000, 200);
    delay(1000);
    digitalWrite(PIN_LED_VERDE, LOW);
    abrirPuerta(false);
  } else {
    lcd.clear();
    lcd.print("CODIGO ERROR");
    tone(PIN_BUZZER, 200, 500);
    delay(2000);
    mensajeInicial();
    codigoSecreto = "";
  }
  codigoIngresado = "";
}

void abrirPuerta(bool esSalida) {
  lcd.clear();
  lcd.print("ABRIENDO...");

  // MOTOR INVERTIDO (LOW, HIGH)
  digitalWrite(PIN_MOTOR_A, LOW);
  digitalWrite(PIN_MOTOR_B, HIGH);

  if (esSalida) { digitalWrite(PIN_LED_AZUL, HIGH); }

  // TIEMPO 0.7 SEGUNDOS
  delay(700);

  digitalWrite(PIN_MOTOR_A, LOW);
  digitalWrite(PIN_MOTOR_B, LOW);

  esperarPaso();

  cerrarPuerta();
}

void esperarPaso() {
  lcd.clear();
  lcd.print("ESPERANDO PASO");
  lcd.setCursor(0,1);
  lcd.print("Cruce la puerta");

  bool pasoCompletado = false;

  while(!pasoCompletado) {
    int dist = obtenerDistancia();

    // RANGO 6 CM (Si pasa la mano muy cerca)
    if(dist > 1 && dist < 6) {
      lcd.clear();
      lcd.print("DETECTANDO PASO");
      lcd.setCursor(0,1);
      lcd.print("Dist: " + String(dist) + "cm");

      digitalWrite(PIN_LED_VERDE, HIGH);

      while(obtenerDistancia() < 6) {
        delay(100);
      }

      digitalWrite(PIN_LED_VERDE, LOW);
      pasoCompletado = true;
    }

    delay(100);
    if (SerialBT.available()) { SerialBT.readStringUntil('\n'); }
  }

  lcd.clear();
  lcd.print("CERRANDO EN 3s");
  delay(3000);
}

void cerrarPuerta() {
  lcd.clear();
  lcd.print("CERRANDO PUERTA");
  tone(PIN_BUZZER, 1000, 500);

  // MOTOR INVERTIDO AL CERRAR
  digitalWrite(PIN_MOTOR_A, HIGH);
  digitalWrite(PIN_MOTOR_B, LOW);

  // TIEMPO 0.7 SEGUNDOS
  delay(700);

  digitalWrite(PIN_MOTOR_A, LOW);
  digitalWrite(PIN_MOTOR_B, LOW);
  digitalWrite(PIN_LED_AZUL, LOW);

  mensajeInicial();
}
