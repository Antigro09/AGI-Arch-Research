"""Fresh instances of the frozen task, with a disjoint physical room skin."""
from dataclasses import replace
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
ORIGINAL = HERE.parent / "full_f4" / "d2"
sys.path.insert(0, str(ORIGINAL))
import world

START = 100
COUNT = 100
PILOT_START = 300
BASELINES = ("joint", "single", "passive", "independent", "always")
EXTRA = "unshielded"
ARMS = ("native", *BASELINES, EXTRA, "original", "ungrouped", "no_source", "oracle_symbols", "perfect")
PRIMARY = tuple((m, s) for m in ("familiar", "changed") for s in ("fresh", "stale"))
STRESS = (("familiar", "unregistered"), ("familiar", "alias"), ("familiar", "anchor"),
          ("double", "fresh"), ("double", "joint"))

def make_layout(family, index, key):
    layout = world.make_layout("test", family, index, key)
    # A visibly different wall/floor skin; signal colours and contact mechanics are shared.
    return replace(layout, palette=layout.palette + (16 if index >= PILOT_START else 8))

def conditions(index):
    return PRIMARY + (STRESS if index >= PILOT_START or index < START + 20 else ())

