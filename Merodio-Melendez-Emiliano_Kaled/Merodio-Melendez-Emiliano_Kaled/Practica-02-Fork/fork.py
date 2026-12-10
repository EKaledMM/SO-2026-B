import os
import sys

# En Python, si fork() falla lanza OSError en lugar de regresar -1
try:
    pid = os.fork()
except OSError as e:
    print(f"Error de creacion: {e}")
    sys.exit(1)

if pid == 0:  # Hijo
    print(f"[HIJO]  PID={os.getpid()}  PPID={os.getppid()}")
else:         # Padre: fork() le regresa el PID del hijo
    print(f"[PADRE] PID={os.getpid()}  hijo={pid}")
    os.wait()
