# Notas de desarrollo

Comparativa entre el código inicial y la versión final, con explicación de cada cambio. Pensado como referencia técnica, no como guía de uso.

---

## 1. Errores de sintaxis (corregidos antes de iterar)

| Error | Línea original | Por qué fallaba |
|---|---|---|
| Falta de `;` | `pirState = HIGH` (sin `;`) | El compilador exige terminador de sentencia en C/C++ |
| Typo `dalay(5000)` | `dalay(5000)` | `dalay` no existe; la función es `delay()` |
| Falta llave `}` final | `loop()` sin cierre | Bloque de función sin terminar = error de sintaxis |

---

## 2. Bug crítico: `delay(5000)` bloqueante

**Código original:**
```cpp
if(pirState == LOW) {
  pirState = HIGH;
  fxPlayer.play(1);
  delay(5000);     // ← bloquea el loop por 5 segundos
}
```

**Problema:** `delay()` congela todo el Arduino. Durante esos 5 segundos:

- No se lee el sensor PIR
- No se puede detectar nueva actividad
- No se puede interrumpir el audio
- El estado queda "congelado"

**Solución (versión final):** uso de `millis()` para temporización **no bloqueante**.

```cpp
unsigned long playStartTime = 0;
const unsigned long soundDuration = 5000;

if (isPlaying && (now - playStartTime >= soundDuration)) {
  isPlaying = false;
  Serial.println("Audio terminado");
}
```

El loop sigue corriendo, leyendo el PIR y reaccionando a nuevos eventos en paralelo.

---

## 3. Bug: `pinMode()` redundante en pines de SoftwareSerial

**Código original:**
```cpp
pinMode(rxPin, INPUT);   // pin 3
pinMode(txPin, OUTPUT);  // pin 2
```

**Problema:** la librería `SoftwareSerial` configura sus pines internamente cuando se llama a `.begin()`. Setearlos a mano es redundante y puede interferir con el funcionamiento de la comunicación.

**Solución (versión final):** se elimina el `pinMode` de los pines de Tx/Rx. `SoftwareSerial fxSerial(3, 2)` + `fxSerial.begin(9600)` se encarga de todo.

---

## 4. Limitación funcional: siempre suena el mismo track

**Código original:**
```cpp
fxPlayer.play(1);  // siempre track 1
```

**Solución (versión final):** selección aleatoria entre 10 tracks.

```cpp
randomSeed(analogRead(0));   // semilla de aleatoriedad
int track = random(1, 11);   // entero entre 1 y 10
fxPlayer.play(track);
```

**Detalle importante:** sin `randomSeed()`, `random()` devuelve la misma secuencia en cada arranque del Arduino. Leer un pin analógico no conectado (`analogRead(0)`) genera ruido eléctrico que sirve como semilla impredecible.

---

## 5. Limitación funcional: no se podía interrumpir un audio en curso

**Código original:** debido al `delay(5000)`, durante la reproducción el Arduino estaba congelado y no podía recibir eventos.

**Solución (versión final):** flag `isPlaying` + lógica de interrupción.

```cpp
if (isPlaying) {
  Serial.print("Movimiento durante audio -> cambiando a track ");
  fxPlayer.stop();
  delay(100);
  fxPlayer.play(track);
}
```

---

## 6. Bug sutil: detección por flanco bloquea re-trigger durante movimiento sostenido

**Código original:** dispara solo cuando `pirState == LOW && motionStatus == HIGH` (flanco de subida). Si el PIR queda en HIGH (lo normal en HC-SR501 modo *repeat*), nuevas detecciones **no generan flanco** y nunca cambia el track.

**Solución (versión final):** condición compuesta — flanco de subida **o** retrigger con cooldown durante reproducción.

```cpp
bool risingEdge = (motionStatus == HIGH && pirState == LOW);
bool retrigger  = (motionStatus == HIGH && isPlaying && (now - lastTriggerTime >= retriggerCooldown));

if (risingEdge || retrigger) { ... }
```

Esto permite que los tracks se interrumpan incluso si el PIR no llegó a bajar a LOW.

---

## 7. Ajuste para simulación en Wokwi

**Código original:**
```cpp
if (!fxPlayer.begin(fxSerial)) {
  Serial.println(F("Error al iniciar DFPlayer..."));
}
```

**Problema en Wokwi:** el componente `wokwi-dfplayer-mini` no responde al handshake de inicialización (envío de comandos de ACK + reset). Por eso `begin()` siempre devuelve `false` en simulación, aunque las llamadas a `play()` sí funcionen.

**Solución (versión final):** llamar a `begin()` con flags que omiten ACK y reset.

```cpp
fxPlayer.begin(fxSerial, false, false);
```

Compatible tanto con simulación como con hardware real.

---

## 8. Mejora de diseño: estado del PIR localizado

- **Original:** `motionStatus` declarado como variable global.
- **Final:** `motionStatus` es local dentro de `loop()`. No tiene sentido que persista entre iteraciones — minimizar el alcance reduce bugs.

---

## Resumen de cambios

| Categoría | Original | Final |
|---|---|---|
| Sintaxis | 3 errores (`;`, `dalay`, `}`) | OK |
| Temporización | `delay(5000)` bloqueante | `millis()` no bloqueante |
| Configuración pines | `pinMode` redundante p/ Tx/Rx | Solo `pinMode` p/ PIR |
| Variedad de audio | Track fijo (1) | `random(1, 11)` con seed |
| Interrumpir audio | Imposible | Implementado |
| Re-trigger durante movimiento sostenido | No funciona | Implementado con cooldown |
| Compatibilidad Wokwi | `begin()` falla | `begin(stream, false, false)` |
