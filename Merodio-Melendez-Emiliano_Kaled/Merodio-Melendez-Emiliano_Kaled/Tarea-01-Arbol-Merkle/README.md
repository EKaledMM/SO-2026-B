# Tarea 1: Árbol de Merkle

`merkle.sh` calcula el hash raíz de un directorio con SHA-256.

- **Hojas:** cada archivo, `sha256(contenido)`.
- **Nodos internos:** cada directorio, `sha256` de la lista ordenada `tipo nombre hash` de sus hijos.
- Si se modifica, agrega, borra o renombra cualquier archivo, cambia el hash de su directorio y de todos los directorios hasta la raíz. Así se detecta un cambio comparando solo la raíz y luego bajando por la rama cuyo hash cambió.

```bash
./merkle.sh ~/Documentos        # solo la raíz
./merkle.sh ~/Documentos -v     # árbol con el hash (16 primeros caracteres) de cada nodo
```
