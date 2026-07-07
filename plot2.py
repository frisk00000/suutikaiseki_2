import csv
from pathlib import Path

import matplotlib.pyplot as plt

dir = Path(__file__).parent
n, err_T, err_L, err_S, err_R = [], [], [], [], []

with open(dir / "errors2.csv") as f:
    reader = csv.DictReader(f)
    for row in reader:
        n.append(int(row["n"]))
        err_T.append(float(row["err_T"]))
        err_L.append(float(row["err_L"]))
        err_S.append(float(row["err_S"]))
        err_R.append(float(row["err_R"]))

fig, ax = plt.subplots(figsize=(8, 6))
ax.set_yscale("symlog", linthresh=1e-15)
ax.plot(n, err_L, marker="s", markersize=8, linestyle="--", linewidth=2, alpha=0.7, label="Left Rule")
ax.plot(n, err_T, marker="o", markersize=6, linestyle="-", linewidth=1.5, label="Trapezoidal Rule")
ax.plot(n, err_S, marker="^", markersize=6, linestyle="-.", linewidth=1.5, label="Simpson's Rule")
ax.plot(n, err_R, marker="d", markersize=5, linestyle=":", linewidth=1.5, label="Romberg Method")

ax.set_title("f(x) = sin(pi/2*x)")
ax.set_xlabel("n  (N = 2^n)")
ax.set_ylabel("Relative Error")
ax.legend()
ax.grid(True, which="both", linestyle="--", alpha=0.5)

plt.tight_layout()
plt.savefig(dir / "errors2.png", dpi=150)
plt.show()
print("saved: errors2.png")
