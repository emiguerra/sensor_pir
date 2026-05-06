# Sensor de movimiento con sonidos aleatorios

Cuando alguien se acerca, un sensor lo detecta y un parlante reproduce un sonido al azar entre 10 archivos de audio. Si vuelve a haber movimiento mientras suena algo, cambia a otro sonido distinto.

---

## Componentes necesarios

- **Arduino Uno R3** (1)
- **Cable USB tipo B** (para conectar el Arduino al computador)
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

| Pin del PIR | Va al Arduino |
|---|---|
| VCC | 5V |
| GND | GND |
| OUT | Pin 12 |

### DFPlayer Mini

| Pin del DFPlayer | Va al Arduino |
|---|---|
| VCC | 5V |
| GND | GND |
| RX | Pin 2 |
| TX | Pin 3 |
| SPK_1 | Cable de un polo del parlante |
| SPK_2 | Cable del otro polo del parlante |

> **Nota sobre la resistencia de 1kΩ:** el DFPlayer trabaja a 3.3V y el Arduino envía señales a 5V. Una resistencia de 1kΩ entre el pin 2 del Arduino y el pin RX del DFPlayer protege al módulo. No es estrictamente necesaria para que funcione, pero alarga la vida útil.

---

## Preparar la tarjeta microSD

> Esta es la parte más delicada. Si te equivocas aquí, el sonido no va a funcionar. Léelo despacio.

1. **Formatea** la microSD en formato **FAT32**.
2. Ten listos tus 10 archivos de audio en formato **.mp3**.
3. Renómbralos así (los nombres deben ser **exactamente 4 dígitos** seguidos de `.mp3`):
   - `0001.mp3`
   - `0002.mp3`
   - `0003.mp3`
   - ... y así hasta `0010.mp3`

   No es `1.mp3` ni `01.mp3`. Tiene que ser `0001.mp3`.

4. **Copia los archivos UNO POR UNO, en orden**. Primero `0001.mp3`, espera que termine de copiarse, después `0002.mp3`, y así.

   El DFPlayer no usa el nombre del archivo para identificarlo: usa el **orden** en que se copiaron a la tarjeta. Si copias los 10 juntos, pueden quedar mezclados y los sonidos van a salir desordenados.

5. Inserta la tarjeta en la ranura del DFPlayer Mini.

---

## Instalar el Arduino IDE

El Arduino IDE es el programa donde vas a escribir y subir el código al Arduino.

1. Entra a [arduino.cc/software](https://www.arduino.cc/software).
2. Descarga la última versión del **Arduino IDE 2.x** para tu sistema operativo.
3. Instálala como cualquier programa.
4. Ábrela.

---

## Instalar la librería del DFPlayer

Una librería es código adicional que el Arduino necesita para saber cómo comunicarse con un módulo específico (en este caso, el DFPlayer).

1. En el Arduino IDE, ve al menú **Sketch → Include Library → Manage Libraries...**
   (O usa el ícono de los libros en la barra lateral izquierda.)
2. En el buscador escribe: `DFRobotDFPlayerMini`
3. Busca la que dice **"DFRobotDFPlayerMini" by DFRobot** y haz clic en **Install**.
4. Espera a que termine. Cierra la ventana cuando aparezca "Installed".

---

## Cargar el código en el Arduino

1. **Descarga el código** desde GitHub:
   - Haz clic en el botón verde **`Code`** arriba a la derecha del repositorio.
   - Elige **Download ZIP**.
   - Descomprime el ZIP en cualquier carpeta.

2. **Abre el archivo** `sensor_pir/sensor_pir.ino` con el Arduino IDE.

3. **Conecta el Arduino Uno** al computador con el cable USB.

4. En el Arduino IDE, configura la placa y el puerto:
   - **Tools → Board → Arduino AVR Boards → Arduino Uno**
   - **Tools → Port → (selecciona el puerto del Arduino)**

   El puerto del Arduino suele tener `usbmodem` o `usbserial` en el nombre. Si tienes dudas, desconecta el cable USB, mira qué puertos hay, conéctalo y observa cuál apareció nuevo.

5. Haz clic en el botón con la **flecha hacia la derecha** (arriba a la izquierda). Eso compila y sube el código.

6. Espera hasta que aparezca **"Done uploading"** en la barra de abajo.

---

## Probarlo

1. Después de subir el código, **espera 3 segundos**. El sensor PIR necesita ese tiempo para estabilizarse.

2. **Pasa la mano frente al sensor PIR**. Deberías escuchar uno de los 10 sonidos.

3. Si vuelves a pasar la mano mientras todavía suena, debería **cambiar a otro sonido distinto**.

### Ver qué está pasando por dentro

Para ver mensajes mientras funciona:

1. En el Arduino IDE, abre **Tools → Serial Monitor** (o el ícono de la lupa arriba a la derecha).
2. Configura la velocidad a **9600 baud** (abajo a la derecha).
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
- **Si pasas de nuevo** mientras está sonando algo, el Arduino corta lo que sonaba y reproduce un sonido nuevo.
- **Después de 5 segundos**, considera que el audio ya terminó.

---

## Si algo no funciona

### No suena nada

- ¿La microSD está bien insertada en el DFPlayer?
- ¿Los archivos están nombrados correctamente (`0001.mp3` a `0010.mp3`)?
- ¿Los archivos son MP3 reales? (No vale renombrar un `.wav` o `.m4a` poniéndole `.mp3`.)
- ¿El parlante está conectado a los pines SPK_1 y SPK_2 del DFPlayer?
- ¿El volumen es suficiente? Prueba subirlo cambiando `fxPlayer.volume(20)` a `fxPlayer.volume(30)` en el código (30 es el máximo) y vuelve a subir el código.

### El Arduino no aparece en el menú "Port"

- Prueba con otro cable USB. Hay cables que solo cargan, no transmiten datos.
- Prueba con otro puerto USB del computador.
- Cierra y abre el Arduino IDE.

### El sensor se dispara solo

- El PIR puede confundirse con cambios bruscos de temperatura (sol directo, calefactores, aire acondicionado).
- Espera unos 30 segundos después de encender — necesita tiempo extra para estabilizarse del todo.
- En el sensor hay dos perillas naranjas que regulan la sensibilidad y la duración del pulso. Prueba ajustarlas con un destornillador pequeño.

### Siempre suena el mismo sonido

- Verifica que copiaste los 10 archivos **uno por uno en orden** a la microSD. Si los copiaste todos juntos en una carpeta, el orden se mezcló.
- Reformatea la microSD y vuelve a copiar uno por uno.

### Aparece "Error DFPlayer" en el monitor serie

- Revisa las conexiones del DFPlayer (especialmente RX y TX, son fáciles de cruzar).
- Asegúrate de que la microSD esté insertada antes de encender el Arduino.
- Si sigues viendo el error pero suena igual, no pasa nada — es solo una advertencia.

---

> Notas técnicas sobre el desarrollo y comparativa con el código inicial: ver [DESARROLLO.md](DESARROLLO.md).
