import csv
import matplotlib.pyplot as plt
from collections import defaultdict
from pathlib import Path

dir = Path(__file__).parent
data = defaultdict(lambda: {"n": [], "err_T": [], "err_L": []})

with open(dir / "errors.csv") as f:
    reader = csv.DictReader(f)
    for row in reader:
        func = row["func"]
        data[func]["n"].append(int(row["n"]))
        data[func]["err_T"].append(float(row["err_T"]))
        data[func]["err_L"].append(float(row["err_L"]))

funcs = list(data.keys())
fig, axes = plt.subplots(2, 2, figsize=(12, 10))

for i, func in enumerate(funcs):
    ax = axes[i // 2][i % 2]
    d = data[func]
    ax.set_yscale("symlog", linthresh=1e-15)
    # Left Rule drawn first (thicker/dashed) so an exactly-overlapping
    # Trapezoidal Rule line drawn on top is never fully hidden behind it.
    ax.plot(d["n"], d["err_L"], marker="s", markersize=9, linestyle="--",
            linewidth=2.5, alpha=0.7, label="Left Rule")
    ax.plot(d["n"], d["err_T"], marker="o", markersize=5, linestyle="-",
            linewidth=1.5, label="Trapezoidal Rule")
    ax.set_title(f"f(x) = {func}")
    ax.set_xlabel("n  (N = 2^n)")
    ax.set_ylabel("Relative Error")
    ax.legend()
    ax.grid(True, which="both", linestyle="--", alpha=0.5)

plt.tight_layout()
plt.savefig(dir / "errors.png", dpi=150)
plt.show()
print("saved: errors.png")
