#!/usr/bin/env python3
"""Sensitivity variant of m1_bound.cpp: every generated group is readable.

The only change is the probability that a first arrival carries a usable pair of
child signs: .88 (internally contradictory groups give no likelihood, the legal
rule) becomes 1 (a policy that parses the raw packet can recover both true child
signs by position). With that change the solved class is every causal policy on
the raw input stream, so the value is a lower bound for any policy at all.
The policy simulator is not valid for this variant and must not be used with it.

usage: build_universal_variant.py m1_bound.cpp NEW_OUTPUT.cpp
"""
import hashlib, os, sys
src, dst = sys.argv[1:3]
text = open(src).read()
old = "P_NOW=.75*.70,P_D1=.1125/.475,P_D2=.1125/.3625,VALID=.88;"
new = "P_NOW=.75*.70,P_D1=.1125/.475,P_D2=.1125/.3625,VALID=1.0;"
assert text.count(old) == 1
assert not os.path.exists(dst), "refuse to overwrite"
open(dst, "w").write(text.replace(old, new))
print("source", hashlib.sha256(text.encode()).hexdigest())
print("variant", hashlib.sha256(text.replace(old, new).encode()).hexdigest())
