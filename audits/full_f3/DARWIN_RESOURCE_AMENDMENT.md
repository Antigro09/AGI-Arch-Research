# F3 resource measurement on Darwin

Frozen 2026-12-05 07:31 UTC, before public learner rehearsal, held-out generation or any F3 outcome. The original protocol digest is a336e7519a3cea2e05fa148684fc28208de05262771b722ed97245642900ed1a.

A public runtime-only capability probe called Python 3.9.6 resource.setrlimit with RLIMIT_AS and 256 MiB as both soft and hard limits. Darwin returned ValueError("current limit exceeds maximum limit"). Soft-only variants and 128, 512 and 1024 MiB variants also failed. A direct call to libc setrlimit for resource 5 returned EINVAL (22). Setting RLIMIT_CPU to five seconds succeeded. No mechanism or model took part.

Use a five-second per-process wall deadline, a five-second RLIMIT_CPU and a 256 MiB **measured peak-resident-memory** acceptance limit for every arm. On Darwin obtain each process's high-water RSS with wait4 and retain the raw byte count. Reject a completed process if its peak exceeds 268435456 bytes. This check happens when the process exits. The audit makes no preventive virtual-address-space enforcement claim. Startup, legal interaction and scoring turnaround are included in the wall deadline. Preserve the original protocol and include this amendment in the source lock.
