# Práctica 1 de *Inteligencia Artificial*, curso 2023/2024


Implementación de un **agente reactivo** en un mundo 2D tipo juego, cuyo objetivo es **explorar y reconstruir** el terreno del mapa con la mayor precisión posible.  
El agente percibe el entorno mediante un **campo de visión** (sensores de terreno y agentes) y toma decisiones con un conjunto de **reglas reactivas**, apoyándose en **memoria interna** para consolidar conocimiento y adaptarse a escenarios con sensores incompletos.

---

## Objetivo

- **Descubrir el máximo porcentaje del mapa** y volcar el conocimiento en `mapaResultado`.
- Mantener un comportamiento eficaz incluso cuando:
  - no hay sensores de posición/orientación,
  - aparecen obstáculos móviles (aldeanos) y peligros (lobos),
  - parte del sensor de terreno llega “estropeado”.

---

## Mundo y elementos principales

El entorno es una cuadrícula (hasta 100x100) con terrenos y casillas especiales:

- **Terreno**: Bosque (`B`), Agua (`A`), Suelo pedregoso (`S`), Arenoso (`T`)
- **Obstáculos**: Muros (`M`) → intransitables
- **Peligro**: Precipicio (`P`) → reinicio del agente
- **Casillas especiales**:
  - `G` Posicionamiento → activa **posF/posC/sentido** reales
  - `K` Bikini → reduce coste en agua
  - `D` Zapatillas → reduce coste en bosque
  - `X` Recarga → recupera batería

Agentes móviles:
- `a` Aldeanos → bloquean paso (colisión)
- `l` Lobos → colisión peligrosa (reinicio)

---

## Sensores y percepción

El agente recibe:
- `terreno[16]`: lo que ve en el entorno cercano (incluye su casilla y “frente” en varias profundidades)
- `agentes[16]`: presencia de aldeanos/lobos
- `colision`, `reset`
- `bateria`, `tiempo`, `nivel`
- `posF`, `posC`, `sentido` *(según nivel pueden fallar)*

---

## Acciones disponibles

- `actWALK` → avanza 1 casilla
- `actRUN` → avanza 2 casillas (requiere intermedia y final transitables)
- `actTURN_SR` → giro 45º derecha
- `actTURN_L` → giro 90º izquierda
- `actIDLE` → no hace nada

El coste en batería depende de:
- la acción,
- el terreno donde se inicia,
- si se tiene bikini/zapatillas.

---

## Estrategia del agente (visión general)

El comportamiento se basa en reglas reactivas y memoria:

### 1) Actualización de conocimiento
- A partir de `terreno[]` y `agentes[]` se actualiza `mapaResultado`.
- Se marcan casillas observadas y se evita “pisar” intransitables.

### 2) Exploración dirigida
- Prioriza zonas desconocidas cercanas (frontera de exploración).
- Ajusta el movimiento para reducir giros innecesarios y evitar bucles.

### 3) Gestión de riesgo
- Evita trayectorias con probabilidad alta de colisión.
- En presencia de lobos: estrategia conservadora (reorientación / rodeo).

### 4) Reposicionamiento con `G`
- Cuando los sensores de posición/orientación fallan, se buscan casillas `G`
  para **recalibrar** la localización y corregir el mapa interno.

---

## Niveles de dificultad

- **Nivel 0**: sensores completos (posición y orientación fiables)
- **Nivel 1**: sin posición ni orientación (se parte con orientación norte)
- **Nivel 2**: igual que nivel 1 + aldeanos y lobos
- **Nivel 3**: orientación inicial desconocida (solo N/S/E/O) + sensor de terreno incompleto en algunas posiciones

---

## Archivos relevantes

El proyecto se centra en modificar únicamente:

- `Comportamiento_Jugador/jugador.hpp`
- `Comportamiento_Jugador/jugador.cpp`

El método clave es:

- `Action think(Sensores sensores);`

Ahí se implementa la lógica reactiva y el mantenimiento del estado interno.

---

## Ejecución

### Modo gráfico
```bash
./practica1


