"""Read the data values out of Fig. 3 of arXiv 2512.01899 (version 2), the paper's Split-MNIST
results. The arXiv HTML page serves the figure as a vector file, `mnist.svg`. Its paths are
in PDF points with y upwards, so a value is (y - y_at_tick_0) / (y_at_tick_1 - y_at_tick_0).

The figure file itself is the paper's and is not kept in this repository. To repeat this:
download `https://arxiv.org/html/2512.01899v2/mnist.svg` and run (from any folder)

  python -I extract_fig3.py path/to/mnist.svg fig3_values.json

Used on 2026-12-08. The output is `fig3_values.json` next to this file.
"""
import json
import re
import sys

NUM = r"-?\d*\.?\d+"
PANELS = ["class-IL, no buffer: lines", "class-IL, no buffer: final bars", "class-IL, with buffer: lines", "class-IL, with buffer: final bars",
          "domain-IL, no buffer: lines", "domain-IL, no buffer: final bars", "domain-IL, with buffer: lines", "domain-IL, with buffer: final bars",
          "task-IL, no buffer: lines", "task-IL, no buffer: final bars", "task-IL, with buffer: lines", "task-IL, with buffer: final bars"]
TOP = {"#0c5da5": "SGD", "#00b945": "EWC", "#ff9500": "LwF", "#845b97": "ICN", "#ff2c00": "PGD w/ LID", "#808080": "error bar"}
BOTTOM = {"#474747": "A-GEM", "#9e9e9e": "ZERO buf.", "#0c5da5": "SMALL buf.", "#00b945": "MEDIUM buf.", "#ff9500": "LARGE buf.",
          "#808080": "error bar"}


def points(d):
    """Absolute M/L/H/V/C path -> list of (x, y)."""
    out, x, y = [], None, None
    for cmd, args in re.findall(r"([MLHVZC])([^MLHVZC]*)", d):
        a = [float(v) for v in re.findall(NUM, args)]
        if cmd in "ML":
            for i in range(0, len(a), 2):
                x, y = a[i], a[i + 1]
                out.append((x, y))
        elif cmd == "H":
            for v in a:
                x = v
                out.append((x, y))
        elif cmd == "V":
            for v in a:
                y = v
                out.append((x, y))
        elif cmd == "C":
            for i in range(0, len(a), 6):
                x, y = a[i + 4], a[i + 5]
                out.append((x, y))
    return out


def main(svg_path, out_path):
    s = open(svg_path, encoding="utf-8", errors="replace").read()
    body = s[s.find("</defs>"):]
    paths = re.findall(r"<path([^>]*)/>", body)

    # the 12 plot areas: white rectangles (the two legends are wider and are dropped)
    axes = []
    for p in paths:
        if 'fill="#ffffff"' in p and "stroke=" not in p:
            P = points(re.search(r' d="([^"]*)"', p).group(1))
            xs, ys = [q[0] for q in P], [q[1] for q in P]
            if max(xs) - min(xs) < 150:
                axes.append((min(xs), max(xs), min(ys), max(ys)))
    assert len(axes) == 12, len(axes)

    def which(P):
        for i, a in enumerate(axes):
            if all(a[0] - 0.5 <= x <= a[1] + 0.5 and a[2] - 0.5 <= y <= a[3] + 0.5 for x, y in P):
                return i
        return None

    # y ticks: black strokes of length 3 that start at the left edge of a plot area
    ticks = {}
    for p in paths:
        if 'stroke="#000000"' not in p:
            continue
        P = points(re.search(r' d="([^"]*)"', p).group(1))
        if len(P) == 2 and abs(P[0][1] - P[1][1]) < 1e-6 and abs(abs(P[0][0] - P[1][0]) - 3) < 0.01:
            for i, a in enumerate(axes):
                if abs(P[0][0] - a[0]) < 0.01 and a[2] - 0.01 <= P[0][1] <= a[3] + 0.01:
                    ticks.setdefault(i, set()).add(round(P[0][1], 4))
    assert all(len(ticks[i]) == 5 for i in range(12)), "expected ticks at 0, .25, .5, .75, 1"

    def val(i, y):
        t = sorted(ticks[i])
        return round((y - t[0]) / (t[-1] - t[0]), 3)

    out = {name: [] for name in PANELS}
    for p in paths:
        d = re.search(r' d="([^"]*)"', p).group(1)
        stroke = re.search(r'stroke="(#[0-9a-f]{6})"', p)
        fill = re.search(r'fill="(#[0-9a-f]{6})"', p)
        if stroke and stroke.group(1) not in ("#000000", "#cccccc") and 'fill="none"' in p:
            P = points(d)
            i = which(P)
            if i is None:
                continue
            legend = (TOP if i % 4 < 2 else BOTTOM).get(stroke.group(1), stroke.group(1))
            if len(P) == 5 and legend != "error bar":  # a curve over tasks 1 to 5
                kind = "certificate (dashed)" if "stroke-dasharray" in p else "accuracy (solid)"
                out[PANELS[i]].append({"series": legend, "kind": kind, "after_tasks_1_to_5": [val(i, y) for _, y in P]})
            elif legend == "error bar" and len(P) == 2 and abs(P[0][0] - P[1][0]) < 1e-6:
                out[PANELS[i]].append({"series": "error bar", "x": round(P[0][0], 2), "low_high": sorted([val(i, P[0][1]), val(i, P[1][1])])})
        elif fill and fill.group(1) not in ("#ffffff", "#000000", "#808080"):
            r = re.fullmatch(rf"M({NUM}) ({NUM})H({NUM})V({NUM})H({NUM})Z", d.strip())
            if not r:
                continue
            x0, y0, x1, y1, _ = map(float, r.groups())
            i = which([(x0, y0), (x1, y1)])
            if i is None or i % 2 == 0:
                continue
            legend = (TOP if i % 4 < 2 else BOTTOM).get(fill.group(1), fill.group(1))
            out[PANELS[i]].append({"series": legend, "kind": "final bar", "x": round(min(x0, x1), 2), "value": val(i, max(y0, y1))})
    with open(out_path, "w") as f:
        json.dump({"source": "arXiv 2512.01899v2, Fig. 3 (mnist.svg), read 2026-12-08", "panels": out}, f, indent=1)
    for name in PANELS[:4]:
        print(name)
        for row in out[name]:
            print("   ", row)


if __name__ == "__main__":
    main(sys.argv[1], sys.argv[2])
