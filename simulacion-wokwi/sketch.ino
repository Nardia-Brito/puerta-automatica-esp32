/*
   PROYECTO: PUERTA AUTOMÁTICA (MODO OTP + INSTRUCCIONES CLARAS)
   - El código se borra tras usarse.
   - El sistema te dice explícitamente qué escribir.
*/

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>

// --- OBJETOS ---
LiquidCrystal_I2C lcd(0x27, 16, 2); 

// --- PINES ---
const int PIN_LED_PUERTA = 26; // LED Azul
const int PIN_BUZZER = 23;
const int PIN_SENSOR_OBSTACULO = 18; // Botón Verde
const int PIN_BOTON_SALIDA = 19;     // Botón Rojo

// --- TECLADO ---
const byte FILAS = 4;
const byte COLUMNAS = 4;
char keys[FILAS][COLUMNAS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte pinFilas[FILAS] = {13, 12, 14, 32}; 
byte pinColumnas[COLUMNAS] = {33, 25, 15, 4}; 
Keypad teclado = Keypad(makeKeymap(keys), pinFilas, pinColumnas, FILAS, COLUMNAS);

// --- VARIABLES ---
String codigoSecreto = ""; 
String codigoIngresado = "";
bool puertaAbierta = false;
bool personaDetectada = false; 

void setup() {
  Serial.begin(115200); 
  lcd.init();
  lcd.backlight();
  
  pinMode(PIN_LED_PUERTA, OUTPUT);
  digitalWrite(PIN_LED_PUERTA, LOW); 
  
  pinMode(PIN_BUZZER, OUTPUT);
  pinMode(PIN_SENSOR_OBSTACULO, INPUT_PULLUP);
  pinMode(PIN_BOTON_SALIDA, INPUT_PULLUP);

  mensajeBienvenida();
  
  Serial.println("\n--- SISTEMA INICIADO ---");
  Serial.println("EL SISTEMA ESTA BLOQUEADO.");
  Serial.println(">> ESCRIBE 'GET_CODE' PARA EMPEZAR <<\n");
}

void loop() {
  // 1. BLUETOOTH
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim(); 
    if (cmd == "GET_CODE") generarNuevoCodigo();
  }

  // 2. LÓGICA DE CIERRE (SENSOR)
  if (puertaAbierta) {
    bool sensorPresionado = (digitalRead(PIN_SENSOR_OBSTACULO) == LOW);

    if (sensorPresionado) {
      personaDetectada = true; 
      lcd.setCursor(0, 1);
      lcd.print("DETECTANDO...   ");
    } 
    
    if (personaDetectada && !sensorPresionado) {
      delay(1000); 
      cerrarPuerta();
      personaDetectada = false; 
    }
  } 
  
  // 3. ABRIR
  else {
    if (digitalRead(PIN_BOTON_SALIDA) == LOW) {
      abrirPuerta("Vuelva Pronto!", 3);
      delay(500); 
    }
    
    char tecla = teclado.getKey();
    if (tecla) gestionarTeclado(tecla);
  }
  delay(20); 
}

// --- FUNCIONES ---

void abrirPuerta(String mensaje, int tono) {
  lcd.clear(); lcd.print("ABRIENDO...");
  lcd.setCursor(0, 1); lcd.print(mensaje);
  sonido(tono);
  
  digitalWrite(PIN_LED_PUERTA, HIGH); 
  puertaAbierta = true;
  personaDetectada = false; 
  
  // *** AQUÍ ESTÁ EL CAMBIO QUE PEDISTE ***
  codigoSecreto = ""; 
  Serial.println("\n------------------------------------------------");
  Serial.println(">> CODIGO CADUCADO. (Escribe 'GET_CODE' para uno nuevo) <<");
  Serial.println("------------------------------------------------\n");
  
  delay(1000); 
  lcd.clear(); 
  lcd.print("PASE POR FAVOR"); 
  lcd.setCursor(0,1);
  lcd.print("(ESPERANDO SENSOR)");
}

void cerrarPuerta() {
  lcd.clear(); lcd.print("CERRANDO...");
  sonido(4); 
  
  digitalWrite(PIN_LED_PUERTA, LOW); 
  
  delay(1000);
  puertaAbierta = false;
  mensajeBienvenida();
}

void generarNuevoCodigo() {
  codigoSecreto = String(random(1000, 9999));
  Serial.println("\n***********************************");
  Serial.println("[APP]: NUEVO CODIGO GENERADO -> " + codigoSecreto);
  Serial.println("***********************************\n");
  sonido(5);
  mensajeBienvenida(); 
}

void gestionarTeclado(char tecla) {
  if (tecla == '#') { 
    // VALIDACIÓN 1: ¿Existe un código generado?
    if (codigoSecreto == "") {
      lcd.clear(); 
      lcd.print("NO HAY CODIGO!");
      lcd.setCursor(0,1);
      lcd.print("Use: GET_CODE");
      sonido(2); 
      delay(2000); 
      mensajeBienvenida();
      codigoIngresado = "";
      return;
    }

    // VALIDACIÓN 2: ¿Es correcto?
    if (codigoIngresado == codigoSecreto) {
      abrirPuerta("Bienvenido", 1);
    } else {
      lcd.clear(); lcd.print("CODIGO INCORRECTO");
      sonido(2); delay(2000); mensajeBienvenida();
    }
    codigoIngresado = ""; 
  } else if (tecla == '*') { 
    codigoIngresado = ""; mensajeBienvenida();
  } else { 
    codigoIngresado += tecla;
    sonido(5); 
    
    lcd.setCursor(0, 1);
    for(int i=0; i<codigoIngresado.length(); i++) {
        lcd.print("*");
    }
    for(int i=codigoIngresado.length(); i<16; i++) {
        lcd.print(" ");
    }
  }
}

void mensajeBienvenida() {
  lcd.clear(); 
  if (codigoSecreto == "") {
    lcd.print("SISTEMA BLOQUEADO");
    lcd.setCursor(0, 1);
    lcd.print("PIDA: GET_CODE"); 
  } else {
    lcd.print("CODIGO:");
    lcd.setCursor(8, 0); 
    if(codigoIngresado.length() == 0) lcd.print("(#=ENTER)"); 
    
    lcd.setCursor(0, 1);
    lcd.print("App: GET_CODE"); 
  }
}

void sonido(int tipo) {
  if (tipo == 1) { tone(PIN_BUZZER, 2000, 100); delay(150); tone(PIN_BUZZER, 3000, 200); }
  else if (tipo == 2) tone(PIN_BUZZER, 500, 400);
  else if (tipo == 5) tone(PIN_BUZZER, 2000, 50);
  else tone(PIN_BUZZER, 1000, 300);
}