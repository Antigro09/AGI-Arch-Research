
## SUMMARY.md

| arm | M | seeds | ACC | BWT | max forgetting | bytes | notes |
|---|---|---|---|---|---|---|---|

Price of certification (er minus cbr ACC, paired by seed; positive = certification costs accuracy):


## permuted

| arm | M | seeds | ACC | BWT | max forgetting | bytes | notes |
|---|---|---|---|---|---|---|---|
| cbr | 200 | 5 | 0.7215 ± 0.1198 | -0.0059 ± 0.0805 | 0.0921 ± 0.0418 | 157000 | audit/task=10, replay=100, mean floor=-0.067, reject rate=0.84, min cert margin=+0.504, violations=0 |
| cbr | 500 | 5 | 0.6614 ± 0.1298 | +0.0062 ± 0.0423 | 0.0298 ± 0.0153 | 392500 | audit/task=25, replay=250, mean floor=0.154, reject rate=0.87, min cert margin=+0.412, violations=0 |
| cbr | 2000 | 5 | 0.8705 ± 0.0457 | +0.0448 ± 0.0713 | 0.0297 ± 0.0073 | 1570000 | audit/task=100, replay=1000, mean floor=0.572, reject rate=0.75, min cert margin=+0.211, violations=0 |
| cumulative | 0 | 5 | 0.9606 ± 0.0009 | +0.0114 ± 0.0032 | 0.0055 ± 0.0020 | 423900000 |  |
| er | 200 | 5 | 0.8585 ± 0.0069 | -0.1184 ± 0.0072 | 0.2326 ± 0.0603 | 157000 |  |
| er | 500 | 5 | 0.9085 ± 0.0073 | -0.0631 ± 0.0083 | 0.1238 ± 0.0317 | 392500 |  |
| er | 2000 | 5 | 0.9420 ± 0.0022 | -0.0267 ± 0.0020 | 0.0595 ± 0.0059 | 1570000 |  |
| ewc | 0 | 5 | 0.9000 ± 0.0186 | -0.0573 ± 0.0193 | 0.1336 ± 0.0611 | 3827280 |  |
| finetune | 0 | 5 | 0.6283 ± 0.0341 | -0.3811 ± 0.0382 | 0.7927 ± 0.0250 | 0 |  |
| joint | 0 | 5 | 0.9691 ± 0.0014 | +nan ± nan | nan ± nan | -1 |  |
| lwf | 0 | 5 | 0.7368 ± 0.0387 | -0.2386 ± 0.0335 | 0.5288 ± 0.0748 | 1913640 |  |
| si | 0 | 5 | 0.9255 ± 0.0078 | -0.0430 ± 0.0092 | 0.1443 ± 0.0211 | 7654560 |  |

Price of certification (er minus cbr ACC, paired by seed; positive = certification costs accuracy):

- M=200: +0.1370 ± 0.1141 over 5 seeds
- M=500: +0.2471 ± 0.1362 over 5 seeds
- M=2000: +0.0715 ± 0.0441 over 5 seeds

## split

| arm | M | seeds | ACC | BWT | max forgetting | bytes | notes |
|---|---|---|---|---|---|---|---|
| cbr | 200 | 5 | 0.4757 ± 0.1809 | +0.0234 ± 0.0815 | 0.0345 ± 0.0296 | 157000 | audit/task=20, replay=100, mean floor=-0.108, reject rate=0.88, min cert margin=+0.481, violations=0 |
| cbr | 500 | 5 | 0.6177 ± 0.1547 | +0.0372 ± 0.0580 | 0.0423 ± 0.0143 | 392500 | audit/task=50, replay=250, mean floor=0.230, reject rate=0.80, min cert margin=+0.240, violations=0 |
| cbr | 2000 | 5 | 0.6347 ± 0.2216 | +0.0657 ± 0.1020 | 0.0272 ± 0.0262 | 1570000 | audit/task=200, replay=1000, mean floor=0.403, reject rate=0.79, min cert margin=+0.158, violations=0 |
| cumulative | 0 | 5 | 0.9493 ± 0.0027 | -0.0169 ± 0.0050 | 0.0266 ± 0.0120 | 42390785 |  |
| er | 200 | 5 | 0.7902 ± 0.0165 | -0.2453 ± 0.0203 | 0.4220 ± 0.0642 | 157000 |  |
| er | 500 | 5 | 0.8601 ± 0.0140 | -0.1540 ± 0.0206 | 0.2328 ± 0.0348 | 392500 |  |
| er | 2000 | 5 | 0.9129 ± 0.0085 | -0.0851 ± 0.0089 | 0.1334 ± 0.0235 | 1570000 |  |
| ewc | 0 | 5 | 0.2027 ± 0.0142 | -0.9843 ± 0.0168 | 0.9991 ± 0.0006 | 3827280 |  |
| finetune | 0 | 5 | 0.1959 ± 0.0007 | -0.9921 ± 0.0018 | 0.9986 ± 0.0012 | 0 |  |
| joint | 0 | 5 | 0.9686 ± 0.0043 | +nan ± nan | nan ± nan | -1 |  |
| lwf | 0 | 5 | 0.1947 ± 0.0015 | -0.9899 ± 0.0017 | 0.9986 ± 0.0012 | 1913640 |  |
| si | 0 | 5 | 0.1957 ± 0.0004 | -0.9924 ± 0.0019 | 0.9986 ± 0.0012 | 7654560 |  |

Price of certification (er minus cbr ACC, paired by seed; positive = certification costs accuracy):

- M=200: +0.3144 ± 0.1857 over 5 seeds
- M=500: +0.2423 ± 0.1571 over 5 seeds
- M=2000: +0.2782 ± 0.2254 over 5 seeds
