import matplotlib.pyplot as plt

n = [1000, 5000, 10000, 20000, 30000, 50000, 75000]
t_bubble = [0.002000, 0.057000, 0.222000, 0.987000, 2.254000, 7.346000, 16.544000]
t_heap = [0.000000, 0.001000, 0.002000, 0.005000, 0.007000, 0.012000, 0.021000]

plt.figure(figsize=(8, 5))
plt.plot(n, t_bubble, marker="o", label="Пузырьковая сортировка (дек)")
plt.plot(n, t_heap, marker="s", label="Пирамидальная сортировка (массив)")

plt.title("Сравнение времени работы сортировок")
plt.xlabel("Размер входных данных (N)")
plt.ylabel("Время (сек)")
plt.grid(True)
plt.legend()
plt.tight_layout()
plt.savefig("graph.png", dpi=150)
plt.show()