# Рисует график по файлу timings.csv (его создаёт ./lab --compare).
# Запуск: python3 plot.py
import matplotlib.pyplot as plt

sizes = []
bubble = []
heap = []

file = open("timings.csv")
file.readline()                      # первая строка - названия столбцов, пропускаем
for line in file:
    parts = line.split(",")          # делим строку по запятым
    sizes.append(int(parts[0]))
    bubble.append(float(parts[1]))
    heap.append(float(parts[2]))
file.close()

plt.plot(sizes, bubble, "o-", label="Пузырьковая")
plt.plot(sizes, heap, "s-", label="Пирамидальная")
plt.title("Сортировка дека: среднее из пяти запусков")
plt.xlabel("Количество чисел")
plt.ylabel("Среднее время, мс")
plt.grid(True)
plt.legend()
plt.savefig("graph.png")
