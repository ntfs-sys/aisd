from pathlib import Path
import csv
import matplotlib.pyplot as plt


def load_csv(csv_path: Path):
    data = {}
    with csv_path.open("r", encoding="utf-8", newline="") as f:
        lines = [line for line in f if line.strip() and not line.startswith(("┌", "└"))]
        reader = csv.DictReader(lines)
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


def plot_all(data, out_dir: Path):
    cases = ["random", "sorted", "reversed"]
    metrics = [(1, "Comparisons"), (2, "Copies")]
    algorithms = ["bubble", "shaker", "quick"]

    labels = {
        "bubble": "Bubble Sort (LinkedList)",
        "shaker": "Cocktail Shaker Sort",
        "quick": "Quick Sort",
    }
    styles = {
        "bubble": {"marker": "o", "linestyle": "-", "linewidth": 2.2, "markersize": 4},
        "shaker": {"marker": "s", "linestyle": "--", "linewidth": 1.8, "markersize": 4},
        "quick": {"marker": "^", "linestyle": "-", "linewidth": 1.8, "markersize": 4},
    }

    fig, axes = plt.subplots(
        nrows=len(cases),
        ncols=len(metrics),
        figsize=(14, 13),
        sharex=True,
    )

    for row_idx, case in enumerate(cases):
        for col_idx, (metric_idx, metric_name) in enumerate(metrics):
            ax = axes[row_idx, col_idx]
            for alg in algorithms:
                points = data.get((case, alg), [])
                if not points:
                    continue
                xs = [p[0] for p in points]
                ys = [p[metric_idx] for p in points]
                ax.plot(xs, ys, label=labels[alg], **styles[alg])

            ax.set_yscale("symlog", linthresh=10)
            ax.set_title(f"{metric_name} — {case}")
            ax.set_ylabel(metric_name)
            ax.grid(True, which="both", linestyle="--", alpha=0.5)

            if row_idx == len(cases) - 1:
                ax.set_xlabel("Array size (n)")

    handles, legend_labels = axes[0, 0].get_legend_handles_labels()
    fig.legend(
        handles,
        legend_labels,
        loc="upper center",
        ncol=3,
        frameon=True,
        bbox_to_anchor=(0.5, 0.995),
    )

    fig.tight_layout(rect=(0, 0, 1, 0.965))
    out_path = out_dir / "all_plots.png"
    fig.savefig(out_path, dpi=200)
    plt.close(fig)
    print(f"Saved combined plot to {out_path.resolve()}")


def main():
    csv_path = Path("result.csv")
    out_dir = Path("plots")
    out_dir.mkdir(parents=True, exist_ok=True)

    data = load_csv(csv_path)
    plot_all(data, out_dir)


if __name__ == "__main__":
    main()
