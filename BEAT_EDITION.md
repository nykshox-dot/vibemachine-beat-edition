# VIBEMACHINE BEAT EDITION 1.5.5 para M-VAVE FM-1

La batería de VIBEMACHINE convertida en firmware para el FM-1, con la interfaz en inglés. *Vibecoded by Naik.* Mantiene el mismo motor de síntesis (8 partes, 25 sonidos por parte y 25 kits) y el secuenciador con acento, roll, swing y largo de 1 a 64 pasos. Además trae:

- RANDOM con 11 estilos (nuevos: AMEN, GABBER y DRILL).
- 4 kits nuevos solo para el FM-1: GABBER, BREAKS, IDM DRILL y SHOUT (voces cortas HEY, HO, YO, WOO).
- Efectos tocables con las teclas negras en PATTERNS y SONG.
- Modo SONG.
- Página PERFORM.
- 11 efectos en las teclas negras, a elegir entre 29 tipos de 4 parámetros cada uno.
- Soporte para el APC mini.
- Sincronía MIDI robusta.

Parte de FM1 Open V14, el firmware abierto oficial de M-VAVE. El instrumento DX7 de fábrica sigue enlazado pero queda en silencio. Su banco de 128 voces se cambió por una sola voz INIT, y eso liberó unos 10 KB de flash y 16 KB de RAM para BEAT EDITION.

## Novedades 1.5.5

- **Se instala encima de cualquier otro firmware.** El instalador web (`CREAR_INSTALADOR.bat`) reconoce si el FM-1 tiene el original V15 u otro firmware de la comunidad y lo reemplaza directamente, sin activar el "force flash". Solo pide confirmar. El otro firmware tiene que aceptar actualizaciones por USB-MIDI, como todos los del hub.
- **Identidad propia para The Firmware Hub: FM-1_8962451.**

## Novedades 1.5.4

- **Skin por defecto: MONO DARK (negro con blanco).** Se aplica la primera vez que se enciende; si ya tenías una skin guardada, la mantiene (se cambia en SETTINGS → THEME).
- **El Bluetooth se maneja con las perillas**: en CONNECT, BLUETOOTH enciende/apaga, MODE elige VISIBLE o SEARCH (y busca solo), DEVICE elige el equipo y LINK conecta o desconecta. Una línea en pantalla dice siempre el paso siguiente. Ver "Bluetooth con las perillas".

## Novedades 1.5.3

- **Bluetooth: se acabaron los BPM gigantes.** El Bluetooth entrega el clock a ráfagas (varios pulsos juntos), y el tempo se calculaba con los primeros 2 o 3 pulsos, que llegaban casi al mismo tiempo: de ahí salían lecturas como 5000 BPM. Ahora el tempo se mide sobre uno o dos tiempos completos, solo acepta valores entre 20 y 400 BPM, y los cambios reales de tempo se siguen al tiro.
- **El clock de salida ya no se corta**: si el Bluetooth se llenaba un instante, el firmware original mandaba un STOP al otro equipo y botaba los pulsos siguientes. Ahora el clock y el Start/Stop esperan su turno y salen todos, en orden.
- **Clock más parejo**: mientras se dibuja la pantalla, el MIDI se sigue enviando (antes podía esperar hasta 12 ms).

## Novedades 1.5.2

- **MIDI arreglado (USB y Bluetooth)**: el firmware original mandaba su propio clock a su propio tempo, mezclado con el de VIBEMACHINE, y por eso el otro equipo no se sincronizaba. Ahora sale un solo clock, el de VIBEMACHINE.
- Si llega un clock externo, VIBEMACHINE deja de mandar el suyo y solo reenvía el de afuera (CLOCK THRU). El reenvío nunca vuelve al puerto de donde vino, así que dos equipos conectados no se devuelven el clock entre ellos.
- **PORTS** en SETTINGS: ALL (por defecto, manda por USB, Bluetooth y DIN), USB o BLE.
- **Nombre Bluetooth: VM-B1**. Así lo ven Ableton, el celular u otro FM-1. Ver "Bluetooth con las perillas".

## Novedades 1.5

- **11 efectos, solo en las teclas negras**, y eliges qué efecto va en cada una. En la página FX las **blancas cambian de pattern**.
- **Sonido en 16 bits**: los 25 kits vuelven a sus valores de 16 bits y la memoria de audio de los efectos de tiempo (stutter, slicer, reverse, scatter…) pasa de 8 a 16 bits: más limpio, sin el ruido de antes. A cambio, esa memoria dura 0,37 s en vez de 0,74 s.
- Los bancos guardados con versiones anteriores se siguen leyendo; de sus 27 efectos se conservan los de las teclas negras.

## Novedades 1.4

- **Efectos editables a fondo**: cada efecto tiene 4 parámetros (antes 2) más WET, y hay 8 tipos nuevos: CHORUS, AUTO PAN, PUMP, TAPE, WAH, SQUASH, PITCH y FORMANT. Ver la sección FX.
- **Skin PINK** (SETTINGS → SKIN).
- **VIBECODED BY NAIK** en el arranque y en SETTINGS.
- Código limpio: se sacaron funciones sin uso y las tablas de proyectos de fábrica del firmware original, que ya no se usaban (unos 5 KB menos).
- Para que el firmware quepa en el FM-1 se quitaron tres partes del firmware original que VIBEMACHINE no usa: los proyectos de fábrica, el banco de samples y las librerías de voces DX7. Además se quitaron los proyectos del sintetizador original (guardar, cargar, importar y exportar). Por eso el workbench web ya no puede cargar samples, bancos DX7 ni proyectos en el equipo; la actualización de firmware sigue funcionando igual.

## Novedades 1.3

- **Arranque**: logo VIBEMACHINE BEAT EDITION y "VIBECODED BY NAIK" con glitch animado (separación RGB, cortes y bloques de ruido). Cualquier tecla lo salta.
- **Sin efectos visuales en los FX**: la pantalla ya no se distorsiona al tocar un efecto. Solo se iluminan las teclas y la tira de FX.
- **Kits nuevos** (todos sintetizados, sin samples):
  - **GABBER**: bombo distorsionado de gabber, hoover, crash.
  - **BREAKS**: kit de breakbeat afinado para el estilo AMEN (bombo seco, caja con cuerpo, ghost notes, ride).
  - **IDM DRILL**: bombo click, caja metálica, hats tick, tom FM, campana, al estilo IDM de los 90.
  - **SHOUT**: los sonidos 3, 6, 7 y 8 son voces cortas **HEY**, **HO**, **YO** y **WOO** hechas con un nuevo oscilador **VOX** (formantes). Los otros son de 909.
- **Estilos nuevos en RANDOM**:
  - **AMEN**: patrón de break clásico de 4 compases con variaciones y re-cortes.
  - **GABBER**: bombo en negras con hats rápidos y rolls al final.
  - **DRILL**: base IDM con ráfagas de fusas y fills tartamudeados.
- **FX nuevos tipo slicer**:
  - **SLICER** (reemplaza a SHUFFLE): corta en 1/8, 1/16 o 1/32 sincronizado con el tempo y toca trozos anteriores al azar, a veces al revés. K1 = tamaño del corte, K2 = probabilidad.
  - **MANGLE**: en cada corte elige al azar entre repetir, invertir, medio tiempo, micro-stutter o silencio.
  - El historial de los FX pasó a durar 0,74 s (en la 1.5 vuelve a 0,37 s, ahora en 16 bits).
- **Teclas negras = FX en PATTERNS y SONG** (ver abajo). Los bancos pasan a la perilla ALGORITHM.

## Barra superior (siempre visible)

De izquierda a derecha:
- **Carita acid**: rebota con el ritmo y crece con el volumen. **Se pone lentes cuando REC está activo.**
- **Patrón actual**, o `S01…` en modo SONG.
- **Página y kit.**
- **Estado de sincronía MIDI**:
  - `INT/MSTR`: reloj interno, manda clock.
  - `SYNC USB/BLE/DIN`: sigue un clock externo, con un punto que late en cada negra.
  - `WAIT CLOCK`: armado, esperando el primer pulso.
- **BPM** y **play/stop**.
- **Batería**: con un rayo cuando hay USB conectado. Ver la nota de calibración más abajo.

## Teclado

| Teclas | Función |
|---|---|
| Blancas | Pasos de la parte elegida. **1.ª pulsación: golpe. 2.ª: roll (redoble). 3.ª: borrar** |
| OCT− + blanca | Acento |
| OCT+ + blanca | Roll directo |
| OCT− / OCT+ solos | Página de pasos (los dos juntos: página 1) |
| Negras F#3…A#4 | KICK SNARE CLAP HAT C HAT O TOM PERC RIDE: elegir la parte y escucharla |
| REC + negras | Grabación en vivo |
| C#5 / D#5 / F#5 | Deshacer / mutar / copiar (SEL+F#5: pegar) |

## Botones y páginas

| Botón | Página |
|---|---|
| HOME | **VIBE**: la onda del sonido. HOME otra vez abre **DRUM**, la grilla de edición |
| EDIT | **SOUND**: los 16 parámetros de síntesis |
| ENV | **MIXER**: nivel, paneo, mute y solo |
| LFO | **KITS**: los 25 kits |
| FX | **FX**: 11 efectos en las negras; las blancas cambian de pattern |
| ARP | **RANDOM**. Dentro de RANDOM, ARP genera y SEL+ARP muta |
| SEQ | **PATTERNS**. SEQ otra vez abre **SONG**. SEL+SEQ activa o desactiva el modo canción |
| GLO | **SETTINGS**. GLO otra vez abre **CONNECT** |
| **SEL (tocarlo solo)** | **PERFORM**: herramientas de directo. Tocarlo otra vez vuelve atrás |
| SAVE | Guardar el banco (SEL+SAVE guarda los ajustes) |
| PLAY / REC | Play/stop (SEL+PLAY: desde el paso 1) / grabar (SEL+REC: tap tempo) |

## FX: 11 efectos en las teclas negras, 29 tipos, 4 parámetros cada uno

Las **11 teclas negras** son los 11 efectos. **Tú eliges qué efecto va en cada negra**, entre 29 tipos.

En la página **FX**:
- **Negra (mantener)**: el efecto suena. **SEL+negra**: queda fijo (latch). Al tocar una negra, ese efecto queda elegido para editarlo.
- **Blancas 1–16**: cambian de pattern (si está sonando, cambia al final del compás), igual que en PATTERNS.
- **ALGORITHM**: el tipo de efecto de la negra elegida. Al cambiarlo se cargan valores de partida pensados para ese tipo.
- **K1–K4**: los 4 parámetros del efecto (A–D). Con SEL+perilla el ajuste es fino.
- **OCT− / OCT+**: segunda página de perillas: WET (mezcla), TYPE, LATCH y RESET (vuelve a los valores de partida).
- **SELECT**: recorre las 11 negras sin hacerlas sonar.
- En PATTERNS y SONG las negras tocan los mismos 11 efectos.
- Por MIDI: CC 20–30 mantienen los efectos 1–11, CC 102–112 los fijan, y CC1/74/71/72 mueven los parámetros A–D del efecto que suena.

Por defecto, de izquierda a derecha: FILTER, SLICER, MANGLE, STUTTER, ROLL, DELAY, REVERB, PUMP, DIST, TAPE STOP y WAH.

| Efecto | A | B | C | D |
|---|---|---|---|---|
| DIST | drive | tono | tipo (soft, hard, fold, bite) | nivel |
| DELAY | tiempo (1/16 … 1/2) | feedback | tono de las repeticiones | modo (mono, wide, ping pong) |
| REVERB | tamaño | damp | ancho estéreo | corte de graves |
| CRUSH | bits | frecuencia | drive | suavizado |
| SHUTTER | ritmo | apertura | suavizado | profundidad |
| PHASER | velocidad | feedback | profundidad | centro |
| GATE | patrón (P1–P8) | suavizado | profundidad | largo |
| FILTER | barrido (lowpass ↔ hipass) | resonancia | drive | wobble a 1/8 |
| STUTTER | largo | decay | afinación (±12) | gate |
| RING | frecuencia | profundidad | forma (seno → cuadrada) | deriva |
| FLANGER | velocidad | profundidad | manual | estéreo |
| TAPE STOP | tiempo | curva | wobble | oscurecer |
| REVERSE | largo | decay | tono | swell |
| SCATTER | grano | probabilidad de reversa | rango | probabilidad de cambio de afinación |
| ROLL | inicio | aceleración | tono | largo mínimo |
| FREEZE | tamaño | tono | deriva | nivel |
| OCT DOWN | ventana | seco | tono | drive |
| SLICER | corte (1/8, 1/16, 1/32) | caos | probabilidad de reversa | rango |
| BITFLIP | bits | cantidad | velocidad | modo (xor, zero, set) |
| COMB | afinación | feedback | damp | apertura estéreo |
| MANGLE | corte | caos | silencios | stutter |
| **CHORUS** | velocidad | profundidad | voces (1–3) | ancho |
| **AUTO PAN** | ritmo (1 compás … 1/32) | profundidad | forma | fase |
| **PUMP** | ritmo (1/2 … 1/16) | profundidad | release | attack |
| **TAPE** | wow | flutter | saturación | tono |
| **WAH** | frecuencia | resonancia | recorrido | modo (LFO 1/4, 1/8, 1/16, envolvente) |
| **SQUASH** | cantidad | ratio | attack | release |
| **PITCH** | intervalo (−12 … +12) | seco | ventana | detune (±50 cents) |
| **FORMANT** | vocal (A-E-I-O-U) | movimiento (sincronizado) | resonancia | drive |

Los tipos en negrita son nuevos. PUMP hace el efecto sidechain al tempo, SQUASH es un compresor con ganancia automática, PITCH transpone o engrosa con detune y FORMANT convierte cualquier sonido en una vocal que se mueve.

Los FX no alteran la pantalla.

### FX en las teclas negras (PATTERNS y SONG)

En las páginas PATTERNS y SONG las 11 teclas negras tocan los efectos de sus propios slots (los mismos que en la página FX). Mantener = momentáneo, SEL+negra = latch. Abajo aparece una tira con el nombre corto de cada efecto, que se ilumina cuando suena. Para cambiar qué efecto va en cada negra, elígelo en la página FX con ALGORITHM.

## PATTERNS

- **Blancas**: elegir patrón (si está sonando, entra al final del compás). Mantener una y tocar otra: copiar.
- **SEL+blanca**: borrar ese patrón.
- **ALGORITHM**: cambiar de banco A–F.
- **Negras**: FX (ver arriba).
- Perillas: K1 largo, K2 swing, K3 BPM, K4 BPM fino. PRESETS elige el próximo patrón desde cualquier página.

## PERFORM (tocar SEL solo)

- **Blancas 1–8 (mantener)**: HALF (medio tiempo), ROLL ALL (todos los golpes en roll), REVERSE, REPEAT (congela el paso), RANDOM (pasos al azar), BUILD (redoble que crece), DROP (sin bombo ni tom) y BREAK (solo hats y percusión).
- **Blancas 9–16**: saltar al instante a los patrones 1–8.
- **Negras**: mute en vivo (SEL+negra: solo).
- **Perillas**: K1 swing, K2 BPM, K3 volumen, K4 kit.

## SONG

Hasta 32 pasos de cadena (patrón × repeticiones), en modo LOOP o LINEAR (LINEAR se detiene al final).
- Una tecla blanca pone ese patrón en el cursor y avanza al paso siguiente.
- K1 patrón, K2 repeticiones (1–16), K3 insertar o borrar, K4 LOOP/LINEAR.
- ALGORITHM: tocar desde el cursor.
- SEL+SEQ activa el modo SONG desde cualquier página.

## Akai APC mini (mk1 y mk2)

Se activa en SETTINGS → APC MINI (MK1/MK2).

**Importante:** el APC mini es un aparato USB y el FM-1 no puede alimentarlo ni hacer de host USB. Su MIDI tiene que llegar al FM-1 a través de algo que lo reenvíe, y la respuesta de los LED vuelve por el mismo camino. Por ejemplo:
- un computador con Ableton o cualquier ruteador MIDI;
- la Retroid con VIBEMACHINE;
- el celular;
- una caja USB MIDI host.

Botones de escena (columna derecha, de arriba abajo):
1. **STEPS**: filas = partes (kick abajo), columnas = 8 pasos. Los botones de pista eligen la página de pasos; SHIFT + pad pone acento.
2. **PATTERNS**: las 2 filas de arriba son los patrones 1–16 (SHIFT: salto inmediato), la fila 3 son los bancos A–F y la de abajo sirve de pads.
3. **FX**: los 11 efectos en los pads de arriba (SHIFT: fijar).
4. **MUTE/PERFORM**: mutes, solos, saltos de patrón, modificadores PERFORM y pads de batería.

Escena 6: REC. Escena 7: STOP. Escena 8: PLAY/STOP. Faders 1–8: nivel de cada parte. Fader 9: volumen del drum.

## MIDI y sincronía

- **USB MIDI siempre activo.** **BT MIDI** puede estar en modo VISIBLE (otros equipos lo encuentran como **VM-B1**) o BUSCAR (el FM-1 se conecta a un controlador BLE MIDI). Se maneja con las perillas en CONNECT.
- **SYNC AUTO** (por defecto): sigue el clock que llegue por USB, BLE o DIN, y si no llega es el maestro. Si el clock se corta, sigue tocando al tempo que tenía.
- **SYNC EXTERNAL**: es esclavo y espera el primer pulso.
- El tempo externo se calcula promediando una negra completa y la fase se corrige suavemente. Con ±4 ms de jitter en el simulador, los pasos quedan a ±1,5 ms.
- **CLOCK OUT** manda clock, Start/Stop y Song Position. Mientras llega un clock externo no manda el suyo.
- **CLOCK THRU** reenvía el clock externo a los otros puertos (nunca al de origen).
- **Notas GM** de entrada y salida (canal 10 o el que elijas, u OMNI). **Program Change** cambia de patrón.

**FX a distancia** (joystick por un puente MIDI, VIBEMACHINE o un controlador):

| Mensaje | Acción |
|---|---|
| Notas 60–70 o CC 20–30 | Mantener los efectos 1–11 |
| CC 102–112 | Fijar o soltar |
| CC 1 / 74 / 71 / 72 | Parámetros A, B, C y D de los efectos activos |
| CC 85 | Play/stop |

Un mando Bluetooth de juegos (HID) no puede emparejarse directo con el FM-1, porque su Bluetooth solo maneja MIDI. Tiene que pasar por un puente que lo convierta a MIDI.

## Bluetooth con las perillas (página CONNECT)

GLO dos veces abre CONNECT. Todo se maneja con las 4 perillas de abajo, y la pantalla siempre dice en una línea qué hacer después.

| Perilla | Qué hace |
|---|---|
| **BLUETOOTH** (K1) | Derecha: encender. Izquierda: apagar |
| **MODE** (K2) | Derecha: **SEARCH** (busca otros equipos, la búsqueda parte sola). Izquierda: **VISIBLE** (otros lo encuentran a él) |
| **DEVICE** (K3) | Elige un equipo de la lista (SELECT también sirve) |
| **LINK** (K4) | Derecha: **conectar** al equipo elegido. Izquierda: desconectar |
| ALGO | Derecha: buscar de nuevo. Izquierda: borrar emparejamientos guardados |

Cada giro hace una sola acción, aunque gires rápido. Las teclas ya no hacen nada en CONNECT.

**Conectar dos FM-1:**

1. Los dos encendidos. Uno queda en **VISIBLE** (es como arrancan).
2. En el otro: CONNECT y gira **MODE a la derecha** (SEARCH). Busca durante 15 s.
3. En la lista aparece **VM-B1** (BEAT) o **VM-W1** (WAVE). Elígelo con **DEVICE** y gira **LINK a la derecha**. Cuando arriba diga MIDI READY, están conectados.
4. El que va a mandar el tempo queda con **SYNC AUTO** y **CLOCK OUT** encendido; el otro con SYNC AUTO o EXTERNAL. Al darle PLAY al maestro, el otro arranca solo.

Si dos equipos están en SEARCH no se ven: uno tiene que estar en VISIBLE.

## Batería (calibración)

El SDK entrega la batería como un valor crudo del ADC, sin escala documentada. Para calcular el porcentaje supuse unos 512 para vacía (3,3 V) y 651 para llena (4,2 V). En CONNECT se ve `BATTERY ADC`: si me mandas ese número con la batería llena y casi vacía, ajusto el porcentaje.

## Memoria

- 6 bancos (A–F). Cada banco guarda 16 patrones, el kit, los 11 efectos y la canción.
- Los bancos de las versiones 1.0 a 1.3 se siguen leyendo (sus efectos reciben valores de partida para C y D). En los bancos guardados con la 1.2, los slots que tenían SHUFFLE pasan a ser SLICER. Los slots por defecto de las negras (SLICER, MANGLE…) solo aparecen en bancos nuevos o vacíos.
- Autoguardado con el equipo detenido. Copia doble con CRC.
- Usa los sectores de los proyectos 1–14 del firmware oficial. La WAVE EDITION usa la misma zona: cada una reconoce solo sus propios bancos, así que guardar en una borra los bancos de la otra.

## Compilar e instalar

1. Instala el toolchain JieLi 2.5.3. Para eso hay que instalar Code::Blocks primero, abrirlo y cerrarlo una vez.
2. Ejecuta `CREAR_INSTALADOR.bat`. Genera `VIBEMACHINE-BEAT-Instalador.html` (y `VIBEMACHINE-BEAT.fwsc`). Con `COMPILAR.bat` sale solo el `.fwsc`.
3. Abre el HTML en Chrome o Edge y ve a Device Update. Ahí usa Connect device, luego Enable force flash, y después Force flash.
4. Desde esa misma página se puede volver al firmware original V15.

Si la compilación dice "does not fit", mándame la línea `FM1: … bytes app image`. Esa línea dice cuánto ocupa el firmware y con ella recorto lo justo.
