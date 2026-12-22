import matplotlib.pyplot as plt

# Данные из твоих замеров
threads = [1, 2, 4, 8, 12]
times = [0.281, 0.152, 0.126, 0.104, 0.074]

# Считаем ускорение (Speedup = время на 1 потоке / время на N потоках)
baseline = times[0]
speedups = [baseline / t for t in times]

plt.figure(figsize=(8, 5))
plt.plot(threads, speedups, marker='o', label='Фактическое ускорение', color='blue', linewidth=2)
plt.plot(threads, threads, linestyle='--', label='Идеальное ускорение', color='gray')

plt.title('Ускорение генерации Mandelbrot от количества потоков')
plt.xlabel('Количество потоков')
plt.ylabel('Ускорение (разы)')
plt.xticks(threads)
plt.grid(True, ls="--")
plt.legend()
plt.savefig('mandelbrot_speedup.png', dpi=300, bbox_inches='tight')
plt.show()
print("График сохранен как mandelbrot_speedup.png")