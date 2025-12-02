import subprocess
import matplotlib.pyplot as plt
import re

exe = "./example5"          
n = 100000000             
value = 5                  
threads = [1, 2, 4, 8, 12]  

parallel_times = []
serial_time = None

for p in threads:
    print(f"Running with {p} threads...")
    result = subprocess.run(
        [exe, str(n), str(p), str(value)],
        capture_output=True,
        text=True
    )

    parallel_match = re.search(r"Parallel execution time:\s*([\d\.]+)", result.stdout)
    serial_match = re.search(r"Serial execution time:\s*([\d\.]+)", result.stdout)

    if parallel_match:
        parallel_times.append(float(parallel_match.group(1)))
    if serial_match and serial_time is None:
        serial_time = float(serial_match.group(1))

plt.figure(figsize=(8, 5))
plt.plot(threads, parallel_times, marker='o', label="Parallel runtime")
plt.axhline(y=serial_time, color='r', linestyle='--', label="Serial runtime")

plt.title("Parallel vs Serial Execution Time")
plt.xlabel("Number of Elements")
plt.ylabel("Runtime (seconds)")
plt.legend()
plt.grid(True)
plt.show()
