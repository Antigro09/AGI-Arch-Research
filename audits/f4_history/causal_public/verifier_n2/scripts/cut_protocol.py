import hashlib, sys
data = open(sys.argv[1], 'rb').read()
exp = {b"## Amendment 1": "d6bf5ccfcb850c7aacfd8177fef702ac9e66f1bffb48a86388745bd4632438b1",
       b"## Amendment 2": "38041616c238c24cf069cfc3f00ffc6199f43c8629bd5b5589f46bf160ae43b6"}
print("whole file bytes", len(data), hashlib.sha256(data).hexdigest())
print("CR bytes in file:", data.count(b"\r"), " ends with newline:", data.endswith(b"\n"))
for marker, want in exp.items():
    n = data.count(b"\n" + marker)
    i = data.index(b"\n" + marker) + 1   # offset of the first byte of the heading line
    print(marker.decode(), "occurrences at line start:", n, "heading offset:", i)
    cuts = {
        "A: bytes [0, heading)  (keeps the blank line before the heading)": data[:i],
        "B: A minus the one trailing newline (text ends with a single newline after the last sentence)": data[:i-1],
        "C: A with all trailing newlines stripped (no final newline)": data[:i].rstrip(b"\n"),
        "D: C plus two newlines": data[:i].rstrip(b"\n") + b"\n\n",
    }
    for k, v in cuts.items():
        h = hashlib.sha256(v).hexdigest()
        print("  %-95s len %6d %s %s" % (k, len(v), h, "MATCH" if h == want else "no"))
    print("  expected", want)
