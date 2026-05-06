# Sensor de movimiento con sonidos aleatorios

Cuando alguien se acerca, un sensor lo detecta y un parlante reproduce un sonido al azar entre 10 archivos de audio. Si vuelve a haber movimiento mientras suena algo, cambia a otro sonido distinto.

---

## Componentes necesarios

- **Arduino Uno R3** (1)
- **Cable USB tipo B** (para conectar el Arduino a la computadora)
- **Sensor PIR HC-SR501** (1) — el sensor de movimiento
- **Módulo DFPlayer Mini** (1) — el reproductor de audio
- **Tarjeta microSD** (capacidad hasta 32 GB)
- **Parlante** de 8Ω, 0.5W a 3W (1)
- **Protoboard** (1) — opcional pero recomendada
- **Cables jumper** (al menos 8)
- **Resistencia de 1kΩ** (opcional, recomendada — ver nota más abajo)

---

## Cómo conectar las piezas

### Sensor PIR

| Patita del PIR | Va al Arduino |
|---|---|
| VCC | 5V |
| GND | GND |
| OUT | Pin 12 |

### DFPlayer Mini

| Patita del DFPlayer | Va al Arduino |
|---|---|
| VCC | 5V |
| GND | GND |
| RX | Pin 2 |
| TX | Pin 3 |
| SPK_1 | Cable de un polo del parlante |
| SPK_2 | Cable del otro polo del parlante |

> **Nota sobre la resistencia de 1kΩ:** el DFPlayer trabaja a 3.3V y el Arduino envía señales a 5V. Una resistencia de 1kΩ entre el pin 2 del Arduino y el pin RX del DFPlayer protege al módulo. No es estrictamente necesario para que funcione, pero alarga la vida útil.

---

## Preparar la tarjeta microSD

> Esta es la parte más delicada. Si te equivocás acá, el sonido no va a funcionar. Leelo despacio.

1. **Formateá** la microSD en formato **FAT32**.
2. Tené listos tus 10 archivos de audio en formato **.mp3**.
3. Renombralos así (los nombres tienen que ser **exactamente 4 dígitos** seguidos de `.mp3`):
   - `0001.mp3`
   - `0002.mp3`
   - `0003.mp3`
   - ... y así hasta `0010.mp3`

   No es `1.mp3` ni `01.mp3`. Tiene que ser `0001.mp3`.

4. **Copiá los archivos UNO POR UNO, en orden**. Primero `0001.mp3`, esperá que termine de copiarse, después `0002.mp3`, y así.

   El DFPlayer no usa el nombre del archivo para identificarlo: usa el **orden** en que se copiaron a la tarjeta. Si copiás los 10 juntos, pueden quedar mezclados y los sonidos van a salir desordenados.

5. Insertá la tarjeta en la ranura del DFPlayer Mini.

---

## Instalar el Arduino IDE

El Arduino IDE es el programa donde vas a escribir/cargar código y subirlo al Arduino.

1. Entrá a [arduino.cc/software](https://www.arduino.cc/software).
2. Descargá la última versión del **Arduino IDE 2.x** para tu sistema operativo.
3. Instalala como cualquier programa.
4. Abrila.

---

## Instalar la librería del DFPlayer

Una librería es código adicional que el Arduino necesita para saber cómo hablar con un módulo específico (en este caso, el DFPlayer).

1. En el Arduino IDE, andá al menú **Sketch → Include Library → Manage Libraries...**
   (O usá el icono de los libros en la barra lateral izquierda.)
2. En el buscador escribí: `DFRobotDFPlayerMini`
3. Buscá la que dice **"DFRobotDFPlayerMini" by DFRobot** y hacé clic en **Install**.
4. Esperá a que termine. Cierra la ventana cuando aparezca "Installed".

---

## Cargar el código en el Arduino

1. **Bajá el código** desde GitHub:
   - Hacé clic en el botón verde **`Code`** arriba a la derecha del repositorio.
   - Elegí **Download ZIP**.
   - Descomprimí el ZIP en cualquier carpeta.

2. **Abrí el archivo** `sensor_pir/sensor_pir.ino` con el Arduino IDE.

3. **Conectá el Arduino Uno** a la computadora con el cable USB.

4. En el Arduino IDE, configurá la placa y el puerto:
   - **Tools → Board → Arduino AVR Boards → Arduino Uno**
   - **Tools → Port → (seleccioná el puerto del Arduino)**

   El puerto del Arduino suele tener `usbmodem` o `usbserial` en el nombre. Si tenés dudas, desconectá el cable USB, mirá qué puertos hay, conectalo y mirá cuál apareció nuevo.

5. Hacé clic en el botón con la **flecha hacia la derecha** (arriba a la izquierda). Eso compila y sube el código.

6. Esperá hasta que aparezca **"Done uploading"** en la barra de abajo.

---

## Probarlo

1. Después de subir el código, **esperá 3 segundos**. El sensor PIR necesita ese tiempo para estabilizarse.

2. **Pasá la mano frente al sensor PIR**. Tendrías que escuchar uno de los 10 sonidos.

3. Si volvés a pasar la mano mientras todavía suena, debería **cambiar a otro sonido distinto**.

### Ver qué está pasando por dentro

Para ver mensajes mientras funciona:

1. En el Arduino IDE, abrí **Tools → Serial Monitor** (o el icono de la lupa arriba a la derecha).
2. Configurá la velocidad a **9600 baud** (abajo a la derecha).
3. Vas a ver mensajes como:
   - `DFPlayer iniciado`
   - `Movimiento detectado -> reproduciendo track 7`
   - `Audio terminado`
   - `Movimiento termino`

---

## Cómo funciona (explicación rápida)

- **El sensor PIR** detecta cambios de calor en su zona de visión. Por eso reacciona a personas o animales que se mueven.
- **Cuando detecta movimiento**, le manda una señal al Arduino.
- **El Arduino** elige un número del 1 al 10 al azar y le pide al DFPlayer que reproduzca ese archivo.
- **El DFPlayer** lee el archivo desde la microSD y lo manda al parlante.
- **Si pasás de nuevo** mientras está sonando algo, el Arduino corta lo que sonaba y reproduce un sonido nuevo.
- **Después de 5 segundos**, considera que el audio ya terminó.

---

## Si algo no funciona

### No suena nada

- ¿La microSD está bien insertada en el DFPlayer?
- ¿Los archivos están nombrados correctamente (`0001.mp3` a `0010.mp3`)?
- ¿Los archivos son MP3 reales? (No vale renombrar un `.wav` o `.m4a` poniéndole `.mp3`.)
- ¿El parlante está conectado a las patitas SPK_1 y SPK_2 del DFPlayer?
- ¿El volumen es suficiente? Probá subirlo cambiando `fxPlayer.volume(20)` a `fxPlayer.volume(30)` en el código (30 es el máximo) y volvé a subir el código.

### El Arduino no aparece en el menú "Port"

- Probá con otro cable USB. Hay cables que solo cargan, no transmiten datos.
- Probá con otro puerto USB de la computadora.
- Cerrá y abrí el Arduino IDE.

### El sensor se dispara solo

- El PIR puede confundirse con cambios bruscos de temperatura (sol directo, calefactores, aire acondicionado).
- Esperá unos 30 segundos después de encender — necesita tiempo extra para estabilizarse del todo.
- En el sensor hay dos perillitas naranjas que regulan la sensibilidad y la duración del pulso. Probá ajustarlas con un destornillador chico.

### Siempre suena el mismo sonido

- Verificá que copiaste los 10 archivos **uno por uno en orden** a la microSD. Si los copiaste todos juntos en una carpeta, el orden se mezcló.
- Reformateá la microSD y volvé a copiar uno por uno.

### Aparece "Error DFPlayer" en el monitor serie

- Revisá las conexiones del DFPlayer (especialmente RX y TX, son fáciles de cruzar).
- Asegurate de que la microSD esté insertada antes de encender el Arduino.
- Si seguis viendo el error pero suena igual, no pasa nada — es solo una advertencia.

---

> Notas técnicas sobre el desarrollo y comparativa con el código inicial: ver [DESARROLLO.md](DESARROLLO.md).
