# Análisis Laboratorio 2
## Fabricio Padilla Madrigal C35837
## Wilson Chavarría Miranda C22114

Al correr el programa con la herramienta Helgrind podemos notar los siguientes errores.

![alt text](imagenes/image.png)

Esto lo que nos muestra es que el programa tiene diferentes condiciones de carrera sobre la variable compartida contador_global, ya que mientras un hilo lee la variable otro esta escribiendo sobre ella, o dos o más hilos leen el mismo valor de la variable por lo que afecta el resultado final.

## busy_waiting 
Al crear la versión de busy_waiting sin modificar el número de iteraciones estos fueron los resultados

![alt text](imagenes/image2.png)

Luego al incrementar el número de iteraciones a 10000000 este fue el resultado.

![alt text](imagenes/image3.png)

Podemos notar que el tiempo que creció desproporcionadamente en la versión de busy_waiting es el de user, esto debido a que como user mide el tiempo en el que la CPU ha estado ejecutando activamente instruccuiones del código y en el codigó de busy_waiting cuando un hilo entra dentro del while los otros hilos no se detienen sino que se quedan ejecutando while (candado_casero == 1) { }, por lo que el CPU sigue trabajando sin producir nada útil.

Por lo que aunque solo se esté modificando un contador lo que sucede internamente es que mientras un hilo incrementa los demas siguen corriendo y consumiendo CPU.

Al correr la versión de busy_waiting con Valgrind podemos ver que la condición de carrera sobre contador_global no se solucionó y aparte se ce una condición de carrera sobre candado_casero.

Esto ocurre porque la implementación del candado no es atómica: la verificación while(candado_casero == 1){} y la asignación candado_casero = 1 son dos pasos separados.
Dos hilos pueden observar simultáneamente el valor 0 y ambos entrar a la sección crítica, provocando acceso concurrente al contador global.

## solucion_mutex

![alt text](imagenes/image4.png)

Al hacer las modificaciones para proteger la operacion insegura con mutex, se vio que el valor final siempre es el correcto, con helgrind no se muestra ningún error.

![alt text](imagenes/image5.png)

Aquí podemos ver como se comparan los tiempos de busy_waiting y solucion_mutex y aunque parezca que busy_waiting es más rápida no realiza la tarea correctamente.

Con Mutex cuando un hilo intenta entrar al candado y el mutex está ocupado el sistema operativo lo bloquea por lo que deja de consumir recursos en la CPU. Mientras que con busy_waiting sigue corriendo mientras está atrapado en el while y esta ejecución consume recursos de la CPU por lo que lo vuelve más lento.

## Función Reentrante

La función calcular_cuadrado_local es una función reentrante ya que cada hilo trabaja con datos propios e independientes de los demás hilos, cada uno toma su propio id y empieza a calcular las multiplicaciones en su propia memoria local, sin depender de variables globales o estáticas, por eso es que no necesita estar dentro del mutex. Si dentro de esta función se modificara una variable global estática ya no sería reentrante ya que varios hilos podrían estar modificando dicho contador al mismo tiempo generando condiciones de carrera, como se puede ver en la siguiente imagen.

![alt text](imagenes/image7.png)

![alt text](imagenes/image6.png)