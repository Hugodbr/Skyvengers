# ECSTasy: Documentación de API top-level

## Tipo `tasy::engine`

### Ejemplos

<!-- TODO -->

### Tipos relacionados

#### Tipo `tasy::entity`

[`tasy::entity`](#tipo-tasyentity) es el identificador de una entidad en el motor. Dependiendo del estado del motor podría hacer referencia a una entidad válida (existente) o a una entidad no válida (no existente).

Se garantiza que el tipo [`tasy::entity`](#tipo-tasyentity) es un tipo de datos trivial. Se puede copiar, mover, comparar sin ningún "overhead". Se puede pensar en el tipo como un número entero. Su implementación podría ser:

```c++
using entity = std::uint64_t;
```

<!-- TODO: stability -->

### Inicialización y deinicialización

<!-- TODO -->

### Entidades

<!-- TODO -->

### Componentes

<!-- TODO -->

#### Componentes built-in

<!-- TODO -->

### Recursos

<!-- TODO -->

### Funciones

#### Función `tasy::engine::allocate_entity`

```c++
tasy::entity tasy::engine::allocate_entity(void);
```

Reserva una nueva entidad en el motor y devuelve su identificador.

Tras obtener la entidad garantiza que ninguna llamada sucesiva a [`tasy::engine::allocate_entity`](#función-tasyengineallocate_entity) devolverá el mismo identificador de entidad, a menos que se haya liberado explícitamente la entidad previamente reservada con [`tasy::engine::free_entity`](#función-tasyenginefree_entity).

Solo se aloca el identificador de entidad. No se reserva ningún tipo de memoria adicional para componentes que esta pueda tener. Por lo que esta llamada tiene un coste amortizado `O(1*)`.

Nótese que la entidad solo ha sido reservada para que no pueda ser obtenida por otra llamada a [`tasy::engine::allocate_entity`](#función-tasyengineallocate_entity). El identificador devuleto todavía no es válido en el motor para trabajar con componentes o referirse a este. Debe llamarse a [`tasy::engine::register_entity`](#función-tasyengineregister_entity) con el identificador obtenido para que la entidad pase a estar "viva" en el motor y pueda ser referenciada para trabajar con componentes.

#### Función `tasy::engine::free_entity`

```c++
void tasy::engine::free_entity(const tasy::entity entity);
```

Libera una entidad previamente reservada con [`tasy::engine::allocate_entity`](#función-tasyengineallocate_entity).

Implica que tras liberar la entidad el mismo identificador de entidad podría volver a ser reservado y devuelto al usuario nuevamente con [`tasy::engine::allocate_entity`](#función-tasyengineallocate_entity).

##### Contrato `tasy::engine::free_entity`

Es ilegal liberar una entidad que no ha sido previamente reservada con [`tasy::engine::allocate_entity`](#función-tasyengineallocate_entity). Es ilegal liberar una entidad que ya ha sido liberada previamente.

Es ilegal liberar una entidad que no ha sido de-registrada con [`tasy::engine::deregister_entity`](#función-tasyenginederegister_entity).

Una violación del contrato aborta la aplicación con motivo de error.

#### Función `tasy::engine::register_entity`

```c++
void tasy::engine::register_entity(const tasy::entity entity);
```

Registra una entidad previamente reservada con [`tasy::engine::allocate_entity`](#función-tasyengineallocate_entity) para que esta pase a estar "viva" en el motor y pueda ser referenciada para trabajar con componentes.

Si se intenta llamar a cualquier función del motor que pida una [`tasy::entity`](#tipo-tasyentity) con un identificador de entidad que no ha sido registrado previamente con [`tasy::engine::register_entity`](#función-tasyengineregister_entity) la aplicación abortará con motivo de error.

Se puede llamar con un identificador de entidad **no obtenido mediante [`tasy::engine::allocate_entity`](#función-tasyengineallocate_entity)** de forma segura. Este es el mecanismo que habilita *random-registration* para **registrar por ejemplo entidades obtenidas de fuentes externas al motor** (ej: un fichero de escena).

Al registrar una entidad puede que se reserve preventivamente memoria para componentes adicionales. Así que, aunque el coste es `O(1*)` amortizado. La reserva de espacio para componentes es de un tamaño más considerable que el coste de reservar el identificador de entidad.

#### Función `tasy::engine::deregister_entity`

```c++
void tasy::engine::deregister_entity(const tasy::entity entity);
```

De-registra una entidad previamente registrada con [`tasy::engine::register_entity`](#función-tasyengineregister_entity) para que esta deje de estar "viva" en el motor y no pueda ser referenciada para trabajar con componentes.

Efectivamente, "mata" a la entidad y "elimina" todos los componentes asociados
que tuviera.

Es similar a un "destroy". Por ejemplo, se llamaría a esta función para "despawnear" proyectiles que han impactado, enemigos que han muerto, etc. Y finalmente al salir de un nivel se destruirían con esta llamada a todas las entidades que se han creado para ese nivel.

Nótese que el identificador de entidad sigue estando reservado hasta que se llame a [`tasy::engine::free_entity`](#función-tasyenginefree_entity) con el mismo identificador. Es importante si se quiere desprender de la entidad permanentemente, liberar el identificador de entidad posteriormente para que pueda ser reutilizado por otras entidades futuras. **No hacerlo podría provocar una fuga de memoria a largo plazo**. No obstante, este mecanismo podría ser usado para **implementar una *pool* de entidades**, donde se reservan un número fijo de entidades al inicio y, aunque "mueran" se van reusando a lo largo de la ejecución del programa sin necesidad de liberar el identificador de entidad.

##### Contrato `tasy::engine::deregister_entity`

Es ilegal de-registrar una entidad que no ha sido previamente registrada con [`tasy::engine::register_entity`](#función-tasyengineregister_entity). Es ilegal de-registrar una entidad que ya ha sido de-registrada previamente.

Una violación del contrato aborta la aplicación con motivo de error.
