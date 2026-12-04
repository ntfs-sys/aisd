from pathlib import Path
import csv
import matplotlib.pyplot as plt


def load_csv(csv_path: Path):
    data = {}
    with csv_path.open("r", encoding="utf-8", newline="") as f:
        reader = csv.DictReader(f)
        for row in reader:
            alg = row["algorithm"]
            case = row["case"]
            n = int(row["n"])
            cmp_val = float(row["avg_comparisons"])
            cpy_val = float(row["avg_copies"])
            data.setdefault((case, alg), []).append((n, cmp_val, cpy_val))

    for key in data:
        data[key].sort(key=lambda item: item[0])
    return data


def plot_metric(data, metric_idx: int, metric_name: str, out_dir: Path):
    cases = ["random", "sorted", "reversed"]
    algorithms = ["bubble", "shaker", "quick"]
    labels = {
        "bubble": "Bubble Sort (LinkedList)",
        "shaker": "Cocktail Shaker Sort",
        "quick": "Quick Sort (Hoare)",
    }

    for case in cases:
        fig, ax = plt.subplots(figsize=(9, 5.5))
        for alg in algorithms:
            points = data.get((case, alg), [])
            if not points:
                continue
            xs = [p[0] for p in points]
            ys = [p[metric_idx] for p in points]
            ax.plot(xs, ys, marker="o", linewidth=2, label=labels[alg])

        ax.set_title(f"{metric_name} vs Array Size (case: {case})")
        ax.set_xlabel("Array size (n)")
        ax.set_ylabel(metric_name)
        ax.grid(True, linestyle="--", alpha=0.5)
        ax.legend()
        fig.tight_layout()

        filename = f"{metric_name.lower().replace(' ', '_')}_{case}.png"
        fig.savefig(out_dir / filename, dpi=200)
        plt.close(fig)


def main():
    csv_path = Path("results.csv")
    out_dir = Path("plots")
    out_dir.mkdir(parents=True, exist_ok=True)

    data = load_csv(csv_path)
    plot_metric(data, 1, "Comparisons", out_dir)
    plot_metric(data, 2, "Copies", out_dir)
    print(f"Saved plots to {out_dir.resolve()}")


if __name__ == "__main__":
    main()