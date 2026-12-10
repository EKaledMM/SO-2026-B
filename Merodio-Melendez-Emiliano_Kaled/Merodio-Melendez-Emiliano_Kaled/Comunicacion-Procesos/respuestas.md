# ¿Cómo se comunican los procesos?

Dos procesos (P1 y P2) comparten un contador guardado en `contador.txt`. Cada uno, en un ciclo infinito, lee el número (R), le suma 1 y lo escribe (W).

## Resultados medidos (2 segundos de ejecución cada uno)

| Versión | Escrituras totales | Valor final en el archivo | Lecturas repetidas |
|---|---|---|---|
| `contador_sin_lock.py` | 197,800 | 136,557 | 52,238 |
| `contador_con_lock.py` | 384 | 384 | 0 |

Sin bloqueo se perdieron unos 61,000 incrementos. Con bloqueo el valor del archivo coincide exactamente con el número de escrituras.

## Preguntas de reflexión

**1. ¿Qué pasa con el valor impreso?**
Cada proceso tiene su propia copia de la variable `n`, porque `fork()` duplica el espacio de memoria: lo que cambia uno no lo ve el otro. Lo único que comparten es el archivo. Por el cambio de contexto, el planificador puede quitarle el procesador a P1 justo después de leer y antes de escribir; entonces P2 lee el mismo número. Por eso se imprimen valores repetidos (`P1 R=10` y `P2 R=10`) y la secuencia no es continua ni alternada.

**2. ¿Qué pasa con el valor en el archivo?**
Hay una condición de carrera: la operación leer, incrementar y escribir no es atómica. Si los dos leen 10, los dos escriben 11, y un incremento se pierde. Incluso puede retroceder: un proceso que leyó un valor viejo escribe encima de uno más nuevo. Además, si se escribe sin regresar al inicio, el archivo acumula números pegados en lugar de tener uno solo, y un proceso puede leerlo vacío en el instante en que el otro lo truncó.

**3. ¿Cómo se resuelve el problema de tener un solo valor en el archivo?**
Dos partes:
- **Un solo valor:** escribir siempre desde el inicio y borrar lo sobrante (`seek(0)`, `write()`, `truncate()`), en lugar de agregar al final.
- **Que no se pierdan incrementos:** convertir leer, incrementar y escribir en una **sección crítica** protegida con exclusión mutua, por ejemplo un `Lock` compartido de `multiprocessing` (o `fcntl.flock` sobre el archivo, o un semáforo). Así solo un proceso a la vez entra a la sección crítica.

## Conclusión
Los procesos no comparten memoria, así que se comunican por un recurso externo, en este caso un archivo. Sin sincronización, el cambio de contexto intercala sus lecturas y escrituras y se pierden datos. Con un bloqueo, el contador avanza de uno en uno sin pérdidas, aunque los procesos no necesariamente se turnen en orden: eso lo sigue decidiendo el planificador del sistema operativo.
