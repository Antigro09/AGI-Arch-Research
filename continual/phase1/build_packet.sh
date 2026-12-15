#!/bin/zsh
# Refresh the tables in PAPER_PACKET_PHASE1.md from the result files and append the Phase 0 packet.
cd "$(dirname "$0")/../.." || exit 1
source .venv-continual/bin/activate
R=continual/results/phase1
python continual/phase1/packet_tables.py $R > /tmp/_tables.md || exit 1
python - "$R" <<'P'
import sys, re
R = sys.argv[1]; p = R + "/PAPER_PACKET_PHASE1.md"; s = open(p).read()
t = open("/tmp/_tables.md").read().replace("\n## ", "\n### ").replace("## ", "### ", 1)
s = re.sub(r"<!--TABLES-BEGIN-->.*<!--TABLES-END-->", lambda m: "<!--TABLES-BEGIN-->\n" + t + "<!--TABLES-END-->", s, flags=re.S)
head = s.split("# PART II. Phase 0 (MNIST), reproduced in full")[0]
p0 = open("continual/results/phase0/PAPER_PACKET.md").read()
import subprocess
pa = subprocess.check_output(["git", "show", "origin/claude/project-thread-pda8mt:continual/phase1/PRIOR_ART_TABLE.md"], text=True)
open(p, "w").write(head + "# PART II. Phase 0 (MNIST), reproduced in full\n\n" + p0.replace("\n## ", "\n### ").replace("# Phase 0: paper packet", "## Phase 0: paper packet", 1)
                   + "\n---\n\n# PART III. Prior-art comparison, reproduced in full\n\n" + pa.replace("\n### ", "\n#### ").replace("\n## ", "\n### ").replace("# Prior-art comparison", "## Prior-art comparison", 1)
                   + "\n---\n\n# PART IV. Phase 2: Tiny ImageNet, and CIFAR-100 without ImageNet\n\n" + open("continual/results/phase2/PAPER_PACKET_PHASE2.md").read().replace("\n### ", "\n#### ").replace("\n## ", "\n### ").replace("# Phase 2 results packet", "## Phase 2 results packet", 1))
P
wc -c $R/PAPER_PACKET_PHASE1.md
