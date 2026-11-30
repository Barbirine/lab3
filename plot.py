# Строит graph.png по файлу timings.csv (его создаёт ./lab --compare).
# Запуск: python3 plot.py   (нужна библиотека matplotlib)
import csv
import matplotlib.pyplot as plt

sizes, bubble, heap = [], [], []
with open("timings.csv") as f:
    for row in csv.DictReader(f):
        sizes.append(int(row["size"]))
        bubble.append(float(row["bubble_ms"]))
        heap.append(float(row["heap_ms"]))

plt.figure(figsize=(10, 6))
plt.plot(sizes, bubble, "o-", label="Пузырьковая")
plt.plot(sizes, heap, "s-", label="Пирамидальная")
plt.title("Сортировка дека на двусвязном списке\nСреднее пяти запусков для каждого размера")
plt.xlabel("Количество чисел")
plt.ylabel("Среднее время, мс")
plt.grid(True, alpha=0.3)
plt.legend()
plt.savefig("graph.png", dpi=150)
