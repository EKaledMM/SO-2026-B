# Práctica 2: llamada al sistema fork()

El mismo programa padre/hijo en tres lenguajes. Los tres usan la misma llamada al sistema `fork()` del kernel; cambia solo cómo la expone cada lenguaje.

```bash
gcc fork.c -o fork_c && ./fork_c
g++ fork.cpp -o fork_cpp && ./fork_cpp
python3 fork.py
```

| | C | C++ | Python |
|---|---|---|---|
| Llamada | `fork()` | `fork()` (misma de `unistd.h`) | `os.fork()` |
| Error | regresa `-1` | regresa `-1` | lanza `OSError` |
| Esperar al hijo | `wait(NULL)` | `wait(nullptr)` | `os.wait()` |
