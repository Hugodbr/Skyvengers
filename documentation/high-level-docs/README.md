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

#### Tipo `tasy::view<Components...>`

Es una vista de entidades que tienen los componentes especificados en `Components...`. Se puede iterar sobre esta vista para obtener cada una de las entidades que cumplen la condición.

Al iterar sobre la vista se devuelve un iterador por el cual se puede acceder a cada uno de los componentes de la entidad siendo iterada y a su identificador de entidad.

El acceso a los componentes en el iterador y al identificador de entidad se realiza en tiempo constante `O(1)`.

Como ejemplo, si se tiene una vista [`tasy::view<position&, const velocity>`](#tipo-tasyviewcomponents) se puede iterar sobre esta para obtener cada una de las entidades que tienen ambos componentes `position` y `velocity` y acceder a los datos de estos componentes para cada entidad.

Ejemplo de iteración sobre una vista:

```c++
auto view = engine.iter<position&, const velocity>();
for (const auto &it : view) {
    position &pos = it.get<position>();
    const velocity vel = it.get<velocity>();

    pos += vel * delta_time;
}
```

El iterador devuelto por la vista se puede deconstruir para acceder a cada uno de los componentes de la entidad siendo iterada y a su identificador de entidad:

```c++
auto view = engine.iter<position&, const velocity>();
for (const auto &[entity, pos, vel] : view) {
    (void)entity;
    pos += vel * delta_time;
}
```

Los iteradores devueltos por la vista tienen métodos `tasy::view::iterator::get<Component>` para acceder a cada uno de los componentes de la entidad siendo iterada. Y método `tasy::view::iterator::entity` para acceder al identificador de entidad de la entidad siendo iterada.

Debe considerarse bien el diseño de una *query* para obtener una vista del motor, pues la llamada a tasy::view::iterator::entity incurre en una indirección adicional durante la iteración. Además que si se necesita conocer el identificador de entidad para ejecutar lógica condicional basado en el estado o los componentes de la entidad, es posible que se pueda evitar esta necesidad con un diseño diferente de la *query*.

Una mejora en el diseño de *queries* sería, por ejemplo cambiar este diseño:

```c++
auto shared_view = engine.iter<const alive>();
for (const auto &[entity, alive] : shared_view) {
    // Half of our alive entities are wounded, half are not. This logic makes it harder for the cpu branch predictor to reliably predic which code-path will be taken. This hurts performance.
    if (engine.has<wounded>(entity)) {
        // ...
    } else {
        // ...
    }
}
```

Por este diseño:

```c++
auto wounded_view = engine.iter<const alive, const wounded>();
for (const auto &[entity, alive, wounded] : wounded_view) {
    // ...
}
auto healthy_view = engine.iter<const alive, const healthy>();
for (const auto &[entity, alive, healthy] : healthy_view) {
    // ...
}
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

#### Función `tasy::engine::allocate_component`

```c++
tasy::component tasy::engine::allocate_component(void);
```

<!-- TODO: similar to [`tasy::engine::allocate_entity`](#función-tasyengineallocate_entity) -->

#### Función `tasy::engine::free_component`

```c++
void tasy::engine::free_component(const tasy::component component);
```

<!-- TODO: similar to [`tasy::engine::free_entity`](#función-tasyenginefree_entity) -->

#### Función `tasy::engine::register_component<Component>`

```c++
template <typename Component>
tasy::component tasy::engine::register_component(const tasy::component component);
```

<!-- TODO: similar to [`tasy::engine::deregister_entity`](#función-tasyenginederegister_entity) -->

#### Función `tasy::engine::deregister_component<Component>`

```c++
template <typename Component>
void tasy::engine::deregister_component(const tasy::component component);
```

<!-- TODO: similar to [`tasy::engine::deregister_entity`](#función-tasyenginederegister_entity) -->

#### Función `tasy::engine::iter<Components...>`

```c++
template <typename... Components>
auto tasy::engine::iter(tasy::component component...) -> tasy::view<Components...>;
```

Devuelve una vista [`tasy::view<Components...>`](#tipo-tasyviewcomponents) de entidades que tienen los componentes especificados en `Components...`.

Los componentes solicitados en `Components...` son proporcionados con los mismos calificadores de tipo que se especifican en la llamada a esta función.

Por ejemplo, si se llama a esta función con `position&` el componente `position` en la vista devuelta tendrá el mismo calificador de tipo `&` y se podrá modificar. Si se llama a esta función con `const velocity` o `const velocity&` el componente `velocity` en la vista devuelta tendrá el mismo calificador de tipo `const` y no se podrá modificar. Si se llama a esta función con `health_points`, sin calificadores, se hace una copia local que es modificable pero no se refleja en el motor.

##### Contrato `tasy::engine::iter<Components...>`

Es ilegal solicitar componentes que no han sido registrados previamente con [`tasy::engine::register_component<Component>`](#función-tasyengineregister_componentcomponent).

Una violación a esta condición del contrato aborta la aplicación con motivo de error.

Los identificadores de componente pasados como argumentos a esta función deben coincidir con los tipos de componentes solicitados en `Components...` respectivamente. Esto es, deben ser los mismos identificadores que se registraron asociados al tipo `Component` en la llamada a [`tasy::engine::register_component<Component>`](#función-tasyengineregister_componentcomponent).

No es posible verificar el cumplimiento de esta condición del contrato sin incurrir en una perdida de rendimiento en memoria para almacenar *RTTI* (Run-Time Type Information). Una violación a esta condición del contrato conlleva comportamiento no definido como reinterpretar el tipo de componente sobre el que se está iterando.

#### Función `tasy::engine::iter_leading<Component, Components...>`

```c++
template <typename LeaderComponent, typename... Components>
auto tasy::engine::iter_leading(tasy::component component...) -> tasy::view<LeaderComponent, Components...>;
```

Devuelve una vista [`tasy::view<LeaderComponent, Components...>`](#tipo-tasyviewcomponents) de entidades que tienen los componentes especificados en `LeaderComponent, Components...`.

Esta función es similar a [`tasy::engine::iter<Components...>`](#función-tasyengineitercomponents) pero con la diferencia de que el componente `LeaderComponent` es el componente líder de la vista devuelta. Esto implica que la iteración sobre esta vista se optimiza para iterar sobre el componente líder, lo que puede mejorar el rendimiento en algunos casos.

Concretamente, se garantiza que el acceso a sucesivos componentes del tipo `LeaderComponent` durante la iteración sobre la vista devuelta por esta función es acceso secuencial a memoria.
