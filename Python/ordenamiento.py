import time
import random
import sys

sys.setrecursionlimit(10000)

# ── Bubble Sort ──────────────────────────────────────────────────────────────
def bubble_sort(arr):
    arr, comps = arr[:], 0
    n = len(arr)
    for i in range(n - 1):
        for j in range(n - i - 1):
            comps += 1
            if arr[j] > arr[j + 1]:
                arr[j], arr[j + 1] = arr[j + 1], arr[j]
    return comps

# ── Insertion Sort ───────────────────────────────────────────────────────────
def insertion_sort(arr):
    arr, comps = arr[:], 0
    for i in range(1, len(arr)):
        key, j = arr[i], i - 1
        while j >= 0 and arr[j] > key:
            comps += 1
            arr[j + 1] = arr[j]
            j -= 1
        arr[j + 1] = key
        if j >= 0:
            comps += 1  # comparacion que rompio el while
    return comps

# ── Merge Sort ───────────────────────────────────────────────────────────────
def merge_sort(arr):
    arr = arr[:]
    comps = [0]

    def _merge(a, l, m, r):
        L, R = a[l:m+1], a[m+1:r+1]
        i = j = 0; k = l
        while i < len(L) and j < len(R):
            comps[0] += 1
            if L[i] <= R[j]:
                a[k] = L[i]; i += 1
            else:
                a[k] = R[j]; j += 1
            k += 1
        while i < len(L): a[k] = L[i]; i += 1; k += 1
        while j < len(R):  a[k] = R[j]; j += 1; k += 1

    def _sort(a, l, r):
        if l < r:
            m = (l + r) // 2
            _sort(a, l, m); _sort(a, m+1, r); _merge(a, l, m, r)

    _sort(arr, 0, len(arr) - 1)
    return comps[0]

# ── Quick Sort ───────────────────────────────────────────────────────────────
def quick_sort(arr):
    arr = arr[:]
    comps = [0]

    def _part(a, low, high):
        pivot, i = a[high], low - 1
        for j in range(low, high):
            comps[0] += 1
            if a[j] <= pivot:
                i += 1; a[i], a[j] = a[j], a[i]
        a[i+1], a[high] = a[high], a[i+1]
        return i + 1

    def _sort(a, low, high):
        if low < high:
            pi = _part(a, low, high)
            _sort(a, low, pi - 1); _sort(a, pi + 1, high)

    _sort(arr, 0, len(arr) - 1)
    return comps[0]

# ── Medicion ─────────────────────────────────────────────────────────────────
def medir(nombre, tipo, datos, func):
    t0    = time.perf_counter()
    comps = func(datos)
    ms    = (time.perf_counter() - t0) * 1000
    print(f"{nombre} | {tipo} | Tiempo: {ms:.4f} ms | Comparaciones: {comps}")

# ── Datos ────────────────────────────────────────────────────────────────────
N = 1000
ordenado  = list(range(1, N + 1))
inverso   = list(range(N, 0, -1))
aleatorio = ordenado[:]
random.seed(42)
random.shuffle(aleatorio)

# ── Ejecucion ─────────────────────────────────────────────────────────────────
for tipo, datos in [("Aleatoria", aleatorio),
                    ("Ordenada",  ordenado),
                    ("Inversa",   inverso)]:
    medir("Bubble Sort",    tipo, datos, bubble_sort)
    medir("Insertion Sort", tipo, datos, insertion_sort)
    medir("Merge Sort",     tipo, datos, merge_sort)
    medir("Quick Sort",     tipo, datos, quick_sort)
    print("---")