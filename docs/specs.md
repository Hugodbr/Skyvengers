# SKYVENGERS

## Índice

1. [Entidades](#entidades)
2. [Componentes](#componentes)
3. [Sistemas](#sistemas)
4. [Eventos](#eventos)
5. [Resources](#resources)
6. [Estados](#estados)
7. [Transiciones](#transiciones)
8. [Manager](#manager)

## Entidades

| Elemento | Descripción | Contenidos | Base? |
| --- | --- | --- | --- |
| Ship | Cada uno de los objetos móviles del juego que correrán a lo largo del circuito, compitiendo por el primer lugar. | | Sí |
| Obstacles | Objetos estáticos que dificultarán el paso. | | Sí |
| MapSection | Cada una de las divisiones del mapa, delimitadas por paredes y unidas entre sí. | | Sí |
| Plane | El espacio sobre el que las naves podrán moverse. | | Sí |

## Componentes

| Elemento | Descripción | Contenidos | Base? |
| --- | --- | --- | --- |
| Transform | Almacena las coordenadas de la entidad, así como su rotación. | - Vector3 position <br>- Vector3 scale <br>- Quaternion orientation | Sí |
| Velocity | Almacena la velocidad lineal y angular de la entidad. | - Vector3 linearVelocity <br>- Vector3 angularVelocity | Sí |
| Acceleration | Almacena la aceleración lineal y angular de la entidad. | - Vector3 linearAcceleration <br>- Vector3 angularAcceleration | Sí |
| CollisionData | Almacena los datos de las colisiones que se hayan dado en esta iteración del bucle del juego. | - Vector3 collisionPosition <br>- 2 x Vector3 velocity <br>- 2 x Entity whoCollisioned | No |
| BoxCollider | Almacena un ortoedro sobre el que se registrarán colisiones con otros BoxColliders. | - BoundingBox Ogre | No |
| Lap | Almacena la información relevante a la vuelta actual, incluyendo el número de vueltas y la posición. | - int currentLap <br>- int totalLaps | Sí |
| Limits | Almacena la información relacionada con los límites de datos. Velocidades máximas, aceleraciones máximas | | Sí |

## Sistemas

| Elemento | Descripción | Contenidos | Base? |
| --- | --- | --- | --- |
| LapSystem | Maneja las distancias entre cada nave y los segmentos del mapa para definir el orden y detectar cuando se atraviesa la meta. | | No |
| AISystem | Maneja el comportamiento de las naves controladas por IA. | | No |
| MovementSystem | Maneja el movimiento de todas las naves, teniendo en cuenta su velocidad y aceleración. | | No |
| CollisionSystem | Maneja las colisiones entre distintas entidades. | | No |

## Eventos

| Elemento | Descripción | Contenidos | Base? |
| --- | --- | --- | --- |
| CollisionEvent | | | |
| VelocityReducionEvent | | | |

## Resources

| Elemento | Descripción | Contenidos | Base? |
| --- | --- | --- | --- |
| Table | La tabla de orden de los diferentes jugadores. | | Sí |
| Time | El tiempo de la carrera. | | Sí |
| Input | Input manejado por teclado y ratón. | | Sí |
| Level (Map) | Diferentes niveles definidos por Lua. | | Sí |

## Estados

| Elemento | Descripción | Contenidos | Base? |
| --- | --- | --- | --- |
| MainMenu | Muestra el menú de inicio, con el botón Start y Exit. | | No |
| Race | Muestra el bucle principal del juego, la carrera propiamente dicha. | | Sí |
| EndMenu | Muestra el scoreboard de las posiciones de la carrera. | | No |

## Transiciones

| Elemento | Descripción | Contenidos | Base? |
| --- | --- | --- | --- |
| LapTransition | Feedback al jugador. Muestra en qué vuelta está. | | No |

## Manager

| Elemento | Descripción | Contenidos | Base? |
| --- | --- | --- | --- |
| GameManager | | |  |
| AudioManager | | |  |
| UIManager | | |  |
