# Misma idea que contador_sin_lock.py, pero la sección crítica
# (leer -> incrementar -> escribir) se protege con un Lock compartido.
# Así ningún incremento se pierde: el valor del archivo es igual al
# número total de escrituras hechas por los dos procesos.
from multiprocessing import Process, Lock, Value
import time

ARCHIVO = "contador.txt"

def contador(i, lock, escrituras):
    while True:
        with lock:                         # entra uno a la vez
            with open(ARCHIVO, "r+") as f:
                n = int(f.read().strip())
                print(f"P{i} R={n}", flush=True)
                n += 1
                f.seek(0)
                f.write(str(n))
                f.truncate()
                print(f"P{i} W={n}", flush=True)
            escrituras.value += 1
        time.sleep(0.01)                   # fuera de la sección crítica

if __name__ == "__main__":
    with open(ARCHIVO, "w") as f:
        f.write("0")
    lock = Lock()
    escrituras = Value("i", 0)
    procesos = [Process(target=contador, args=(i, lock, escrituras)) for i in (1, 2)]
    for p in procesos:
        p.start()
    try:
        for p in procesos:
            p.join()
    except KeyboardInterrupt:
        for p in procesos:
            p.terminate()
        with open(ARCHIVO) as f:
            print(f"\nValor en el archivo: {f.read()}  escrituras totales: {escrituras.value}")
