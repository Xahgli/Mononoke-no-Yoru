---
title: "Guia de como usar el motor ECS"
---

# ¿Que es un motor ECS? 
Es una arquitectura muy frecuentemente usada en videojuegos por su alta optimicacion y escalabilidad, basada en dividir el proyecto en entidades, componentes y sistemas.
- Entidades: como el jugador, enemigos, objetos, particulas... practicamente todos los elementos de un juego.
- Componentes: Lo que componen a las entidades, basicamente son sus atributos, por ejemplo en vez de guardar en la entidad 6 floats para sus posiciones y velocidades, creamos un componente de fisicas con estos datos y se lo damos a la entidad.
- Sistemas: Basicamente son los que realizan acciones, iteran sobre todas las entidades que cumplan su firma y realizan acciones con uno o varios de sus componentes. Además de interactuar con el motor de juego

## ¿Como funciona el nuestro?
Nuestro motor ECS tiene varios aspectos clave. El entity manager es el que se encarga de manejar todo lo que tiene que ver con entidades, además de almacenar un componentstorage, es un objeto que almacena un std::tuple que contine un Slotmap de cada componente que le hayamos pasado por template al EM.

¿Que significa todo eso? 

Si vamos al archivo [game/types.hpp](1) encontramos varios includes (de los cmps y sistemas) ademas de la declaracion vacia de los tags. Abajo vemos como se usan 2 MP::TypeList<> para almacenar los tipos de nuestros componentes y tags. Luego se los pasamos por template a EterGE::Entity<CMP,TAGS>, luego en el main podemos hacer EntityManager EM; y crear uno con todos los componentes y tags.

## Como añadir y crear nuestros propios componentes
En la ruta game/cmps estan todos los archivos referentes a los componentes, simplmente creas [nombre_de_tu_componente.hpp] y dentro defines tu struct nombre_cmp {}; y dentro pones lo que tenga que tener tu componente.

Luego vas a [game/types.hpp](1) incluyes tu componente y lo añades al MP::TypeList de CMPS.

## Crear entidades y añadirles componentes

Para crear entidades es muy sencillo, en el main, una vez tenemos nuestro EntityManager EM. Solo debemos hacer EM.createEntity(). Esto ademas de crearla nos devolvera una referencia Entity& a la entidad que acabamos de crear.

Para añadir componentes necesitamos tener la referencia a la entidad. Para añadir, por ejemplo el componente CPhysics a una entidad hacemos:
    auto& e = EM.createEntity();
        EM.addComponent< CPhysics >(e, CPhysics{Parametros de inicializacion});

Asi con todos los componentes que queramos darle
*Nota: Si tratas de agregar el mismo componente mas de una vez saltará una excepción*

Para los tags es igual, pero cambiando el <> por el tag, usando addTag() y evidentemente sin pasar ningun valor de inicialización.

## Crear tus propios sistemas
Como ya hemos dicho los sistemas iteran sobre todas las entidades y realizan cosas sobre sus componentes u otras cosas.

Igual que los componentes, crea tu sistema.hpp en la ruta game/sys luego crea dentro tu struct Sistema {};

La cosa es que en un sistema quieres poder recorrer solo ciertas entidades, las que tengan determinados componentes e incluso tags. Para ello existe la firma de la entidad, dos MP::TypeList donde almacenas los componentes y tags que tienen que tener las entidades sobre las que quieres iterar.

MIra el ejemplo de userInputSystem. 

Creas tu funcion update pasando como parametro una referencia al EntityManager
Dentro declaras la firma
    using SYSCMPS = MP::TypeList< CPhysics >;
    using SYSTAGS = MP::TypeList< TPlayer >;
Luego para definir la funcion que se ejecutara sobre cada entidad haces
EM.foreach< SYSCMPs, SYSTAGs> ([&] (Entity& e, CPhysics& p) {
    //Tu funcion
})
Si pides mas componentes los tienes que añadir en los (), luego creas un sistema en el main y llamas al update donde veas.