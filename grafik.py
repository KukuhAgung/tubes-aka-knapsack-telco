import csv
import os
import sys
from collections import defaultdict

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.ticker import FuncFormatter

COLORS = {"iteratif": "#257de0", "rekursif": "#f47230", "naif": "#00b894"}
LABELS = {
    "iteratif": "Iteratif (bottom-up)",
    "rekursif": "Rekursif (memoization)",
    "naif": "Rekursif tanpa memo",
}
MARKERS = {"iteratif": "o", "rekursif": "s", "naif": "^"}
TEXT = "#333333"
GRID = "#e6e6e6"


def load(path):
    data = defaultdict(lambda: defaultdict(list))
    with open(path, newline="") as f:
        for r in csv.DictReader(f):
            data[r["skenario"]][r["algoritma"]].append(
                {
                    "n": int(r["n"]),
                    "W": int(r["W"]),
                    "ms": float(r["rata_rata_ms"]),
                    "state": int(r["state_dikunjungi"]),
                }
            )
    return data


def style(ax, title, xlabel, ylabel):
    ax.set_title(title, loc="left", fontsize=12, color=TEXT, pad=12)
    ax.set_xlabel(xlabel, color=TEXT)
    ax.set_ylabel(ylabel, color=TEXT)
    ax.grid(True, color=GRID, linewidth=0.8)
    ax.set_axisbelow(True)
    for side in ("top", "right"):
        ax.spines[side].set_visible(False)
    for side in ("left", "bottom"):
        ax.spines[side].set_color("#bbbbbb")
    ax.tick_params(colors=TEXT)
    ax.legend(frameon=False)


def plot_lines(ax, series, xkey, ykey, algos):
    for algo in algos:
        pts = sorted(series.get(algo, []), key=lambda p: p[xkey])
        if not pts:
            continue
        ax.plot(
            [p[xkey] for p in pts],
            [p[ykey] for p in pts],
            color=COLORS[algo],
            marker=MARKERS[algo],
            markersize=5,
            linewidth=2,
            label=LABELS[algo],
        )


def save(fig, outdir, name):
    fig.tight_layout()
    path = os.path.join(outdir, name)
    fig.savefig(path, dpi=160)
    plt.close(fig)
    print("  dibuat:", path)


def main():
    src = sys.argv[1] if len(sys.argv) > 1 else "hasil_benchmark.csv"
    if not os.path.exists(src):
        sys.exit(f"File {src} tidak ditemukan. Jalankan menu 4 di program C++ terlebih dahulu.")
    data = load(src)
    outdir = "grafik"
    os.makedirs(outdir, exist_ok=True)
    both = ["iteratif", "rekursif"]
    thousands = FuncFormatter(lambda x, _: f"{int(x):,}".replace(",", "."))

    def W_of(s):
        return data[s]["iteratif"][0]["W"]

    def n_of(s):
        return data[s]["iteratif"][0]["n"]

    if "A_variasi_n" in data:
        fig, ax = plt.subplots(figsize=(8, 4.8))
        plot_lines(ax, data["A_variasi_n"], "n", "ms", both)
        style(ax, f"A. Running time terhadap jumlah pelanggan n (W = {W_of('A_variasi_n')})",
              "Jumlah pelanggan (n)", "Rata-rata running time (ms)")
        ax.xaxis.set_major_formatter(thousands)
        save(fig, outdir, "A_variasi_n.png")

    if "B_variasi_W" in data:
        fig, ax = plt.subplots(figsize=(8, 4.8))
        plot_lines(ax, data["B_variasi_W"], "W", "ms", both)
        style(ax, f"B. Running time terhadap anggaran W (n = {n_of('B_variasi_W')})",
              "Anggaran W (USD)", "Rata-rata running time (ms)")
        ax.xaxis.set_major_formatter(thousands)
        save(fig, outdir, "B_variasi_W.png")

    for key, title in [("C_best_case", "C. Best case: semua weight > W"),
                       ("D_worst_case", "D. Worst case: weight acak 1-5")]:
        if key in data:
            fig, ax = plt.subplots(figsize=(8, 4.8))
            plot_lines(ax, data[key], "n", "ms", both)
            style(ax, f"{title} (W = {W_of(key)})",
                  "Jumlah pelanggan (n)", "Rata-rata running time (ms)")
            ax.xaxis.set_major_formatter(thousands)
            save(fig, outdir, f"{key}.png")

    # Jumlah subproblem yang dihitung versi rekursif: best vs data asli vs worst.
    if all(k in data for k in ("A_variasi_n", "C_best_case", "D_worst_case")):
        fig, ax = plt.subplots(figsize=(8, 4.8))
        rows = [("iteratif", "A_variasi_n", "Iteratif (selalu n x (W+1))", COLORS["iteratif"], "o"),
                ("rekursif", "D_worst_case", "Rekursif - worst case", COLORS["rekursif"], "s"),
                ("rekursif", "A_variasi_n", "Rekursif - data asli", "#00b894", "D"),
                ("rekursif", "C_best_case", "Rekursif - best case", "#8a63d2", "^")]
        for algo, sc, label, color, mk in rows:
            pts = sorted(data[sc][algo], key=lambda p: p["n"])
            ax.plot([p["n"] for p in pts], [p["state"] for p in pts], color=color,
                    marker=mk, markersize=5, linewidth=2, label=label)
        style(ax, "Jumlah subproblem yang dihitung (W = 1000)",
              "Jumlah pelanggan (n)", "Subproblem dihitung")
        ax.xaxis.set_major_formatter(thousands)
        ax.yaxis.set_major_formatter(thousands)
        save(fig, outdir, "state_dikunjungi.png")

    if "E_tanpa_memo" in data:
        fig, ax = plt.subplots(figsize=(8, 4.8))
        plot_lines(ax, data["E_tanpa_memo"], "n", "ms", ["naif", "rekursif", "iteratif"])
        ax.set_yscale("log")
        style(ax, f"E. Tanpa memo O(2^n) vs DP O(n*W) (W = {W_of('E_tanpa_memo')}, skala log)",
              "Jumlah pelanggan (n)", "Rata-rata running time (ms, log)")
        save(fig, outdir, "E_tanpa_memo.png")


if __name__ == "__main__":
    main()
