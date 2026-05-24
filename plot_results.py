import csv
from collections import defaultdict
from pathlib import Path
import matplotlib.pyplot as plt

ROOT = Path(__file__).resolve().parent
DEFAULT_COMPARISONS = ROOT / "cmake-build-debug" / "comparisons.csv"
DEFAULT_TIME = ROOT / "cmake-build-debug" / "time.csv"
OUT_DIR = ROOT / "plots"

DATA_TYPES = ("random", "reverse", "nearly")
DATA_TITLES = {
    "random": "случайные данные",
    "reverse": "обратный порядок",
    "nearly": "почти отсортированные",
}
ALGO_LABELS = {
    "quick_std": "QuickSort",
    "merge_std": "MergeSort",
    "quick_str": "String QuickSort",
    "merge_str": "String MergeSort",
    "radix": "MSB Radix",
    "radix_quick": "MSB Radix и QuickSort",
}
ALGO_ORDER = (
    "quick_std",
    "merge_std",
    "quick_str",
    "merge_str",
    "radix",
    "radix_quick",
)

def read_csv(path: Path):
    table = defaultdict(list)
    with path.open(newline="", encoding="utf-8") as f:
        reader = csv.DictReader(f)
        for row in reader:
            algo = row["algorithm"]
            dtype = row["data_type"]
            size = int(row["size"])
            value = float(row[reader.fieldnames[-1]])
            table[(algo, dtype)].append((size, value))
    for key in table:
        table[key].sort(key=lambda x: x[0])
    return table

def plot_metric(data, data_type, ylabel, title, out_path):
    plt.figure(figsize=(10, 6))
    for algo in ALGO_ORDER:
        points = data.get((algo, data_type))
        if not points:
            continue
        xs = [p[0] for p in points]
        ys = [p[1] for p in points]
        plt.plot(xs, ys, marker="o", markersize=3, linewidth=1.5, label=ALGO_LABELS.get(algo, algo))
    plt.xlabel("Размер массива n")
    plt.ylabel(ylabel)
    plt.title(title)
    plt.grid(True, alpha=0.3)
    plt.legend(loc="best", fontsize=8)
    plt.tight_layout()
    out_path.parent.mkdir(parents=True, exist_ok=True)
    plt.savefig(out_path, dpi=150)
    plt.close()

def main():
    comparisons = read_csv(DEFAULT_COMPARISONS)
    times = read_csv(DEFAULT_TIME)
    for dtype in DATA_TYPES:
        title_suffix = DATA_TITLES[dtype]
        plot_metric(times, dtype, "Время, мс", f"Время сортировки — {title_suffix}", OUT_DIR / f"time_{dtype}.png")
        plot_metric(comparisons, dtype, "Число посимвольных сравнений", f"Посимвольные сравнения — {title_suffix}", OUT_DIR / f"comparisons_{dtype}.png")

if __name__ == "__main__":
    main()