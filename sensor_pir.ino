// =====================================================================
//  SENSOR DE MOVIMIENTO CON REPRODUCCION DE SONIDOS ALEATORIOS
// =====================================================================
//  Funcionamiento general:
//    1. El sensor PIR detecta movimiento.
//    2. El Arduino elige un sonido al azar (entre 10 posibles).
//    3. El modulo DFPlayer Mini reproduce ese sonido desde la microSD.
//    4. Si hay nuevo movimiento mientras suena, corta el audio actual
//       y reproduce otro distinto.
// =====================================================================


// ---------- LIBRERIAS ----------
// Las librerias son codigo ya hecho que nos ahorra escribir todo desde cero.
#include <SoftwareSerial.h>          // permite "hablar" con el DFPlayer usando pines normales
#include <DFRobotDFPlayerMini.h>     // controla el modulo de sonido DFPlayer Mini


// ---------- CONFIGURACION DE PINES ----------
int pirPin = 12;   // pin donde esta conectada la salida (OUT) del sensor PIR

// Creamos un canal de comunicacion serial por software:
//   - el Arduino RECIBE datos por el pin 3 (RX)
//   - el Arduino ENVIA datos por el pin 2 (TX)
// Es como un "telefono" entre el Arduino y el DFPlayer.
SoftwareSerial fxSerial(3, 2);

// Creamos el "objeto" que representa al reproductor.
// A traves de el le vamos a dar ordenes: play, stop, volume, etc.
DFRobotDFPlayerMini fxPlayer;


// ---------- VARIABLES DE ESTADO ----------
// Estas variables guardan informacion que el programa necesita recordar
// entre una vuelta del loop y la siguiente.

int pirState = LOW;                  // ultimo estado del sensor (LOW = quieto, HIGH = detectando)
bool isPlaying = false;              // hay un audio sonando en este momento?
unsigned long playStartTime = 0;     // momento (en ms) en que arranco el audio actual
unsigned long lastTriggerTime = 0;   // momento del ultimo cambio de track


// ---------- VALORES FIJOS (CONSTANTES) ----------
// "const" significa que no van a cambiar durante la ejecucion.
const unsigned long soundDuration = 5000;       // duracion estimada del audio mas largo (5 segundos)
const unsigned long retriggerCooldown = 500;    // tiempo minimo entre cambios de track (0.5 segundos)


// =====================================================================
//  SETUP: se ejecuta UNA SOLA VEZ al encender el Arduino.
// =====================================================================
void setup() {
  // Le decimos al Arduino que el pin del PIR es de ENTRADA (vamos a leer de el).
  pinMode(pirPin, INPUT);

  // Abrimos la comunicacion con la computadora a 9600 baudios (velocidad estandar).
  // Esto sirve para mostrar mensajes en el Monitor Serie mientras se ejecuta el programa.
  Serial.begin(9600);

  // Abrimos la comunicacion con el DFPlayer (tambien a 9600 baudios).
  fxSerial.begin(9600);

  // Inicializamos el reproductor.
  // Los dos "false" significan: no esperamos confirmacion ni reset del modulo.
  // Esto hace el codigo mas tolerante a fallos y compatible con simuladores.
  fxPlayer.begin(fxSerial, false, false);
  Serial.println("DFPlayer iniciado");

  // Volumen inicial: del 0 al 30. 20 es un nivel medio-alto.
  fxPlayer.volume(20);

  // El sensor PIR necesita unos 3 segundos para "calentarse" y estabilizar su lectura.
  // Durante este tiempo el Arduino no hace nada.
  delay(3000);

  // Inicializamos el generador de numeros aleatorios usando el ruido electrico
  // del pin analogico A0 (que esta sin conectar). Esto da numeros mas impredecibles.
  randomSeed(analogRead(0));
}


// =====================================================================
//  LOOP: se ejecuta CONTINUAMENTE, una y otra vez, mientras este encendido.
// =====================================================================
void loop() {
  // 1) Leemos el estado actual del sensor.
  //    HIGH = detectando movimiento, LOW = quieto.
  int motionStatus = digitalRead(pirPin);

  // 2) Guardamos el tiempo actual (milisegundos desde que arranco el Arduino).
  unsigned long now = millis();

  // ---------- PASO A: chequeamos si el audio "termino" ----------
  // Si esta sonando algo y ya pasaron los segundos estimados, lo damos por terminado.
  if (isPlaying && (now - playStartTime >= soundDuration)) {
    isPlaying = false;
    Serial.println("Audio terminado");
  }

  // ---------- PASO B: decidimos si hay que disparar un nuevo sonido ----------
  // Disparamos un nuevo track en dos casos:
  //   (a) "risingEdge": el sensor pasa de quieto a activo. Es un movimiento NUEVO.
  //   (b) "retrigger": el sensor sigue activo, hay un audio sonando, y ya paso
  //       el tiempo minimo (cooldown) desde el ultimo cambio. Esto evita
  //       que cambie el track decenas de veces por segundo.
  bool risingEdge = (motionStatus == HIGH && pirState == LOW);
  bool retrigger  = (motionStatus == HIGH && isPlaying && (now - lastTriggerTime >= retriggerCooldown));

  if (risingEdge || retrigger) {
    pirState = HIGH;

    // Elegimos un numero aleatorio entre 1 y 10 (random(1, 11) NO incluye el 11).
    // Ese numero corresponde al archivo MP3 que se va a reproducir.
    int track = random(1, 11);

    // Si ya hay un audio sonando, primero lo cortamos antes de poner el nuevo.
    if (isPlaying) {
      Serial.print("Movimiento durante audio -> cambiando a track ");
      fxPlayer.stop();   // corta el audio actual
      delay(100);        // pequena pausa para que el modulo procese el comando
      fxPlayer.play(track);
    } else {
      Serial.print("Movimiento detectado -> reproduciendo track ");
      fxPlayer.play(track);
    }

    // Mostramos por consola que track se eligio.
    Serial.println(track);

    // Actualizamos las variables de estado.
    isPlaying = true;
    playStartTime = now;
    lastTriggerTime = now;
  }

  // ---------- PASO C: chequeamos si el movimiento termino ----------
  // Si el sensor volvio a LOW y antes estaba en HIGH, lo registramos.
  if (motionStatus == LOW && pirState == HIGH) {
    pirState = LOW;
    Serial.println("Movimiento termino");
  }
}
