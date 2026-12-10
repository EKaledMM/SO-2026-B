# Dos procesos comparten un contador guardado en un archivo, SIN sincronización.
# Cada uno: lee el número (R), le suma 1 y lo escribe (W).
# Ejecuta unos segundos y detén con Ctrl + C.
from multiprocessing import Process
import time

ARCHIVO = "contador.txt"

def contador(i):
    n = 0  # variable local: cada proceso tiene su propia copia
    while True:
        with open(ARCHIVO, "r+") as f:
            texto = f.read().strip()
            if not texto:          # el otro proceso truncó el archivo y aún no escribe
                continue
            n = int(texto)
            print(f"P{i} R={n}", flush=True)
            n += 1
            f.seek(0)              # escribir desde el inicio...
            f.write(str(n))
            f.truncate()           # ...y borrar lo sobrante: queda un solo valor
            print(f"P{i} W={n}", flush=True)

if __name__ == "__main__":
    with open(ARCHIVO, "w") as f:
        f.write("0")
    procesos = [Process(target=contador, args=(i,)) for i in (1, 2)]
    for p in procesos:
        p.start()
    try:
        for p in procesos:
            p.join()
    except KeyboardInterrupt:
        for p in procesos:
            p.terminate()
        with open(ARCHIVO) as f:
            print("\nValor final en el archivo:", f.read())
