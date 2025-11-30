# Trabajo Practico: Analisis y Diseño de Algoritmos
Aplicacion para un sistema de Aeropuertos con servicios para viajeros y controladores.
--
## Introduccion:
Para brindar un servicio centralizado a viajeros frecuentes se desea crear un sistema que permita registrar todos los aeropuertos habilitados junto con las rutas aéreas que los conectan. Además se desea mantener un sistema de reservas por día, entre las distintas aerolíneas para los viajes registrados.

Utilizando este mismo sistema los controladores contratados por los organismos de seguridad podrán realizar las tareas asignadas.

## Servicios para viajeros:
### Servicio 1
Verificar si existe un vuelo directo (es decir, sin escalas) entre un aeropuerto de origen y uno de destino, para una aerolínea particular. De existir, se desea conocer los kilómetros que requiere el viaje y la cantidad de asientos que se encuentran disponibles (es decir, no están reservados).

### Servicio 2
Para un par de aeropuertos de origen y destino, obtener todos los vuelos disponibles (directos y con escalas) que se pueden tomar sin cambiar de aerolínea en las posibles escalas intermedias. Para cada vuelo indicar la aerolínea que se puede tomar, el número de escalas a realizar y la cantidad total de
kilómetros a recorrer. Considerar las posibles reservas para retornar sólo vuelos con asientos disponibles, como parte del listado.

## Servicios para organismos de seguridad
Un organismo de seguridad aérea desea supervisar el correcto funcionamiento de todos los
aeropuertos habilitados. Para esto, partiendo de un aeropuerto cualquiera debe visitar todos los
aeropuertos restantes y retornar al aeropuerto de origen.
Por una cuestión de costos, este recorrido debe realizarse visitando cada aeropuerto una única vez y
viajando la menor cantidad posible de kilómetros totales.
Nota: Entendiendo que estos controladores tienen prioridad en los vuelos, ni las reservas ni la
capacidad de los vuelos deben considerarse como restricciones en la búsqueda de la solución.
Antes de resolver este servicio se propone investigar entre las distintas técnicas algorítmicas las
posibles resoluciones que brindan a este problema. En el análisis considerar la factibilidad de
aplicación de la técnica a este contexto, las limitaciones que puedan existir así como también ventajas
y desventajas, y cualquier otra característica/comentario que considere apropiado.
A partir del análisis anterior se deberá elegir una de las alternativas (cualquiera de ellas) e
implementarla para que resuelva el problema planteado.
Servicio 3
Presentar el circuito (listado de aeropuertos) que debe realizar el controlador para visitar cada uno de
los aeropuertos, retornando al aeropuerto de origen. Presentar también la cantidad de kms del viaje
completo y la cantidad de aeropuertos visitados en dicho viaje.
