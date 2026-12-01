<p align="center">
  <img src="media/banner.png" alt="Puerta automática inteligente: ESP32, Bluetooth, sensor ultrasónico y piñón-cremallera" width="100%">
</p>

<p align="center">
  <img src="https://img.shields.io/badge/ESP32-5C0A1E?style=for-the-badge&logo=espressif&logoColor=white" alt="ESP32">
  <img src="https://img.shields.io/badge/Arduino_IDE-7A1429?style=for-the-badge&logo=arduino&logoColor=white" alt="Arduino IDE">
  <img src="https://img.shields.io/badge/Android-8A1C32?style=for-the-badge&logo=android&logoColor=white" alt="Android">
  <img src="https://img.shields.io/badge/Autodesk_Inventor-7A1429?style=for-the-badge&logo=autodesk&logoColor=white" alt="Autodesk Inventor">
  <img src="https://img.shields.io/badge/Wokwi-5C0A1E?style=for-the-badge" alt="Wokwi">
</p>

<p align="center">
  Prototipo a escala de una <b>puerta corrediza automática</b> para personas con movilidad reducida en las manos.<br>
  Se abre con un <b>código de un solo uso</b> que llega al celular por Bluetooth, espera a que la persona cruce<br>
  y se cierra sola.
</p>

<p align="center">
  <sub>Introducción a la Mecatrónica · ESPOL · PAO 2 2025-2026 · realizado en 3er semestre de Ingeniería Mecatrónica</sub>
</p>

<br>

<p align="center">
  <img src="media/demo_boton_salida.gif" width="420" alt="La puerta se abre con el botón de salida, espera el paso y se cierra">
  &nbsp;
  <img src="media/demo_codigo_app.gif" width="400" alt="Apertura con código ingresado en el teclado">
</p>

<img src="media/divisor.png" width="100%" alt="">

## El problema

Una persona adulta mayor que tuvo un accidente cerebrovascular (ACV) quedó con **hemiparesia y pérdida de motricidad fina en las manos**. Girar una llave o un pomo le resulta doloroso o imposible. Por eso depende de otra persona para entrar o salir de su casa, y eso también es un riesgo en una emergencia.

**Objetivo:** una puerta que se abra sin fuerza ni precisión con las manos, que sea segura y que se cierre sola cuando la persona ya pasó.

Antes de diseñar comparamos puertas corredizas, batientes y telescópicas, y sensores infrarrojos, de microondas, capacitivos, ultrasónicos y de presión. Elegimos la **puerta corrediza con piñón-cremallera** porque no necesita espacio para abrir hacia adentro, y el **sensor ultrasónico** porque funciona bien a corta distancia.

<br>

<img src="media/caracteristicas.png" width="100%" alt="Código de un solo uso, cierre seguro, sonidos accesibles y botón de salida">

<img src="media/divisor.png" width="100%" alt="">

## Cómo funciona

```mermaid
%%{init: {'theme':'base','themeVariables':{'primaryColor':'#5C0A1E','primaryTextColor':'#FBF1F3','primaryBorderColor':'#8A1C32','lineColor':'#8A1C32','secondaryColor':'#7A1429','tertiaryColor':'#F3DCE1','fontFamily':'Inter, Segoe UI, Arial'}}}%%
flowchart TD
    A["Pantalla en espera"] --> B{"Entrada"}
    B -->|"La app envía GET_CODE"| C["El ESP32 genera un código de 4 dígitos y lo envía a la app"]
    C --> D["El usuario escribe el código en el teclado y confirma"]
    D --> E{"Código correcto"}
    E -->|"No"| F["Tono de error y el código se anula"]
    F --> A
    E -->|"Sí"| G["LED verde y tono de acceso"]
    B -->|"Botón de salida"| H["LED azul"]
    G --> I["El motor abre la puerta"]
    H --> I
    I --> J["El ultrasónico detecta el paso a menos de 6 cm"]
    J --> K["Espera 3 s y cierra con tono de cierre"]
    K --> A
```

<img src="media/divisor.png" width="100%" alt="">

## Hardware

<table>
<tr>
<td width="55%" valign="top">

| Componente | Uso |
|---|---|
| ESP32 (ELEGOO) | Control y Bluetooth |
| Motor BO + piñón y cremallera | Mueve la puerta |
| Driver L293D | Sentido de giro del motor |
| Ultrasónico HC-SR04 | Detecta el paso |
| Teclado matricial 4×4 | Ingreso del código |
| LCD 16×2 con I2C | Mensajes al usuario |
| Buzzer, LEDs y botón | Señales y salida |
| Fuente para protoboard | Alimentación del motor |

</td>
<td width="45%" valign="top">

<img src="media/prototipo.jpg" alt="Prototipo armado sobre maqueta de cartón" width="100%">

</td>
</tr>
</table>

Tablas de conexión pin por pin: **[docs/conexiones.md](docs/conexiones.md)**

<img src="media/divisor.png" width="100%" alt="">

## App Android: Acceso Inteligente

<table>
<tr>
<td width="120" valign="top"><img src="media/app_icono.png" width="96" alt="Ícono de la app Acceso Inteligente"></td>
<td valign="top">

App hecha en Android Studio que se conecta por Bluetooth al ESP32 (`ESP32-PUERTA`), pide un código nuevo y lo muestra en pantalla.

**Desarrollada por Nallely Jazmin Ibarra Flores.**

1. Descarga **[Acceso-Inteligente.apk](app/Acceso-Inteligente.apk)** en un celular Android y permite la instalación de fuentes desconocidas.
2. En Ajustes > Bluetooth, empareja el celular con `ESP32-PUERTA`.
3. Abre la app y pide el código.

</td>
</tr>
</table>

<img src="media/divisor.png" width="100%" alt="">

## Diseño mecánico

Modelamos en Autodesk Inventor el espacio de la casa con medidas reales, el marco, la puerta, el motor y la transmisión piñón-cremallera, y animamos la apertura en el ensamblaje.

<p align="center">
  <img src="media/animacion_cad.gif" width="520" alt="Animación del ensamblaje en Inventor: la puerta se desliza">
</p>

| Archivo | Contenido |
|---|---|
| [`ensable24.iam`](cad/inventor/ensable24.iam) | Ensamblaje completo |
| [`EspacioCasa.ipt`](cad/inventor/EspacioCasa.ipt) | Espacio de la sala con medidas reales |
| [`Puerta.ipt`](cad/inventor/Puerta.ipt) · [`PuertaMaqueta.ipt`](cad/inventor/PuertaMaqueta.ipt) | Puerta real y puerta de la maqueta |
| [`Marco.ipt`](cad/inventor/Marco.ipt) | Marco |
| [`cremallera22.ipt`](cad/inventor/cremallera22.ipt) · [`piñon22.ipt`](cad/inventor/piñon22.ipt) | Transmisión piñón-cremallera |
| [`motor.ipt`](cad/inventor/motor.ipt) · [`Pieza4.ipt`](cad/inventor/Pieza4.ipt) | Motor y soporte |
| [`Marco.stl`](cad/stl/Marco.stl) · [`Puerta.stl`](cad/stl/Puerta.stl) | Piezas exportadas para impresión 3D |

<img src="media/divisor.png" width="100%" alt="">

## De la simulación al prototipo

| Etapa | Qué se hizo | Archivo |
|---|---|---|
| 1. Simulación | Lógica probada en Wokwi con un LED en lugar del motor y un botón en lugar del sensor (Wokwi no tiene motor DC) | [simulacion-wokwi](simulacion-wokwi/README.md) |
| 2. Prueba Bluetooth | Comprobar que la app recibe el código del ESP32 | [prueba_bluetooth.ino](codigo/prueba_bluetooth/prueba_bluetooth.ino) |
| 3. Prototipo físico | Motor BO con L293D, ultrasónico, LCD y maqueta de cartón | [puerta_automatica.ino](codigo/puerta_automatica/puerta_automatica.ino) |

<img src="media/divisor.png" width="100%" alt="">

## Problemas que resolvimos

| Problema | Causa | Solución |
|---|---|---|
| La LCD no mostraba nada | Faltaba el adaptador I2C y no sabíamos la dirección | Escáner I2C, dirección `0x27`, y reset del ESP32 |
| La fuente de la protoboard echó humo | Conectada con la polaridad invertida | Revisar polaridad antes de energizar |
| El cable USB de la fuente se calentaba y la LCD no encendía | Alimentación por cargador USB inadecuada | Adaptador de pared de 9–12 V y GND común |
| El ultrasónico marcaba siempre 0 cm | VCC conectado a GND por error | Revisar cable por cable con el multímetro |
| No aparecía el puerto COM | Faltaba el driver USB CP210x | Instalar el driver en una PC propia (la de la universidad no daba permisos) |
| El motor giraba al lado equivocado o demasiado | Sentido y tiempo fijos | Invertir HIGH/LOW y ajustar el tiempo a 0.7 s |

<img src="media/divisor.png" width="100%" alt="">

## Cómo usar el código

1. Instala **Arduino IDE** y el paquete de placas **ESP32** (Espressif).
2. Instala las librerías **LiquidCrystal I2C** (Frank de Brabander) y **Keypad** (Mark Stanley).
3. Abre [`puerta_automatica.ino`](codigo/puerta_automatica/puerta_automatica.ino), elige la placa **ESP32 Dev Module** y el puerto COM, y súbelo.
4. Instala la [app](app/Acceso-Inteligente.apk), empareja el celular con `ESP32-PUERTA` y pide el código.

<details>
<summary><b>Estructura del repositorio</b></summary>

```
├── app/                      APK de la app Android
├── codigo/
│   ├── puerta_automatica/    código final del prototipo físico
│   └── prueba_bluetooth/     prueba de comunicación con la app
├── simulacion-wokwi/         versión simulada (sketch + diagrama)
├── cad/
│   ├── inventor/             piezas y ensamblaje (.ipt / .iam)
│   └── stl/                  piezas para impresión 3D
├── docs/conexiones.md        tablas de conexión
└── media/                    fotos, animaciones y videos
```

</details>

<img src="media/divisor.png" width="100%" alt="">

## Lo que aprendí

- Programar un **ESP32**: Bluetooth, I2C, teclado matricial y sensores.
- Controlar un **motor DC con puente H** (L293D) y manejar una fuente externa sin dañar componentes.
- **Diagnosticar fallas de hardware** con multímetro, escáner I2C y monitor serie.
- **Modelar y animar ensamblajes** en Autodesk Inventor.
- **Diseñar para un usuario real**: entrevista, mapa de empatía y requisitos de accesibilidad.

<img src="media/divisor.png" width="100%" alt="">

<p align="center">
  <b>Nardia Brito</b><br>
  <sub>Estudiante de Ingeniería Mecatrónica · ESPOL</sub><br>
  <sub>Proyecto en equipo (Grupo 4) · App por Nallely Jazmin Ibarra Flores</sub>
</p>

<p align="center">
  <sub>Videos completos:
  <a href="media/demo_boton_salida.mp4">botón de salida</a> ·
  <a href="media/demo_codigo_app.mp4">apertura con código</a> ·
  <a href="media/animacion_cad.mp4">animación en Inventor</a></sub>
</p>
