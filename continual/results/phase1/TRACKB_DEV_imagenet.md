# Track B dev grid, encoder `imagenet`: 903 runs, 301 configurations

## Budget 384,125 bytes

Accuracy without audit (FAA on the dev validation split, mean of seeds):

| Method | fp32 | int8 | int4 | bit1 | buffer items (fp32 / int8 / int4 / bit1) |
|---|---|---|---|---|---|
| ncm | 53.64 | 53.78 | 53.58 | 48.56 | 0 / 0 / 0 / 0 |
| er | 28.41 | 43.35 | 49.13 | 49.79 | 187 / 740 / 1478 / 5814 |
| derpp | 32.74 | 39.76 | 41.91 | 36.51 | 156 / 416 / 578 / 812 |
| er_ace | 50.30 | 55.21 | 57.13 | 55.95 | 187 / 740 / 1478 / 5814 |

Best audited configurations by F1 (mean final floor over old tasks):

| Method | Quant | Share | Audit stored as | a per task | Buffer items | FAA | Old-task acc | F1 | Min floor | Floors above reference (final / any), 3 seeds |
|---|---|---|---|---|---|---|---|---|---|---|
| er_ace | bit1 | 0.50 | code | 295 | 2864 | 53.61 | 53.70 | 44.87 | 37.82 | 1 / 10 |
| er_ace | bit1 | 0.25 | code | 147 | 4344 | 55.75 | 56.05 | 43.20 | 36.52 | 0 / 0 |
| er_ace | int4 | 0.50 | code | 74 | 738 | 55.48 | 54.02 | 37.46 | 27.58 | 0 / 0 |
| ncm | bit1 | 0.25 | code | 147 | 0 | 48.56 | 48.64 | 35.84 | 29.13 | 0 / 0 |
| er_ace | bit1 | 0.10 | code | 59 | 5224 | 55.76 | 56.12 | 35.38 | 22.47 | 0 / 0 |
| er | bit1 | 0.50 | code | 295 | 2864 | 46.70 | 42.25 | 33.16 | 25.08 | 1 / 9 |
| er | bit1 | 0.25 | code | 147 | 4344 | 48.56 | 44.35 | 32.61 | 26.07 | 0 / 1 |
| ncm | int4 | 0.25 | code | 37 | 0 | 53.58 | 53.58 | 29.97 | 21.18 | 0 / 0 |
| er_ace | int4 | 0.25 | code | 37 | 1108 | 56.41 | 55.65 | 29.95 | 18.40 | 0 / 2 |
| er_ace | int8 | 0.50 | code | 37 | 370 | 53.28 | 51.97 | 29.11 | 18.40 | 0 / 0 |
| ncm | bit1 | 0.10 | code | 59 | 0 | 48.56 | 48.64 | 28.82 | 19.21 | 0 / 0 |
| er | bit1 | 0.10 | code | 59 | 5224 | 49.41 | 45.34 | 25.24 | 14.56 | 0 / 0 |

Storage lever, same method, quantiser and share: audit stored as codes against float32:

| Method | Quant | Share | a (code) | a (fp32) | F1 (code) | F1 (fp32) | Difference |
|---|---|---|---|---|---|---|---|
| ncm | int8 | 0.10 | 7 | 1 | 10.57 | 0.06 | +10.51 |
| ncm | int8 | 0.25 | 18 | 4 | 20.32 | 4.14 | +16.18 |
| ncm | int4 | 0.10 | 14 | 1 | 16.82 | 0.07 | +16.75 |
| ncm | int4 | 0.25 | 37 | 4 | 29.97 | 4.18 | +25.79 |
| ncm | bit1 | 0.10 | 59 | 1 | 28.82 | 0.05 | +28.77 |
| ncm | bit1 | 0.25 | 147 | 4 | 35.84 | 2.81 | +33.03 |
| er_ace | int8 | 0.10 | 7 | 1 | 9.15 | 0.06 | +9.09 |
| er_ace | int8 | 0.25 | 18 | 4 | 22.01 | 4.28 | +17.73 |
| er_ace | int8 | 0.50 | 37 | 9 | 29.11 | 11.70 | +17.42 |
| er_ace | int4 | 0.10 | 14 | 1 | 18.87 | 0.06 | +18.81 |
| er_ace | int4 | 0.25 | 37 | 4 | 29.95 | 4.51 | +25.44 |
| er_ace | int4 | 0.50 | 74 | 9 | 37.46 | 11.87 | +25.59 |
| er_ace | bit1 | 0.10 | 59 | 1 | 35.38 | 0.05 | +35.33 |
| er_ace | bit1 | 0.25 | 147 | 4 | 43.20 | 5.33 | +37.87 |
| er_ace | bit1 | 0.50 | 295 | 9 | 44.87 | 13.08 | +31.79 |

## Budget 1,536,500 bytes

Accuracy without audit (FAA on the dev validation split, mean of seeds):

| Method | fp32 | int8 | int4 | bit1 | buffer items (fp32 / int8 / int4 / bit1) |
|---|---|---|---|---|---|
| ncm | 53.64 | 53.78 | 53.58 | 48.56 | 0 / 0 / 0 / 0 |
| er | 43.64 | 54.13 | 56.80 | 52.22 | 749 / 2987 / 5962 / 23543 |
| derpp | 42.76 | 49.71 | 51.08 | 45.03 | 627 / 1678 / 2332 / 3291 |
| er_ace | 55.32 | 59.96 | 62.02 | 59.48 | 749 / 2987 / 5962 / 23543 |

Best audited configurations by F1 (mean final floor over old tasks):

| Method | Quant | Share | Audit stored as | a per task | Buffer items | FAA | Old-task acc | F1 | Min floor | Floors above reference (final / any), 3 seeds |
|---|---|---|---|---|---|---|---|---|---|---|
| er_ace | bit1 | 0.50 | code | 450 | 19043 | 58.56 | 59.50 | 52.08 | 42.73 | 0 / 0 |
| er_ace | bit1 | 0.25 | code | 450 | 19043 | 58.56 | 59.50 | 52.08 | 42.73 | 0 / 0 |
| er_ace | int4 | 0.50 | code | 298 | 2982 | 60.08 | 60.03 | 51.42 | 44.97 | 1 / 8 |
| er_ace | bit1 | 0.10 | code | 236 | 21183 | 59.13 | 60.01 | 50.48 | 42.11 | 1 / 2 |
| er_ace | int4 | 0.25 | code | 149 | 4472 | 61.21 | 61.53 | 48.43 | 40.05 | 0 / 0 |
| ncm | int4 | 0.75 | code | 448 | 0 | 53.58 | 53.58 | 46.11 | 41.11 | 5 / 45 |
| er_ace | int8 | 0.50 | code | 149 | 1497 | 57.96 | 57.33 | 45.23 | 35.54 | 1 / 1 |
| ncm | int4 | 0.50 | code | 298 | 0 | 53.58 | 53.58 | 44.92 | 39.04 | 0 / 11 |
| ncm | int8 | 0.75 | code | 224 | 0 | 53.78 | 53.80 | 44.23 | 39.34 | 0 / 3 |
| er_ace | int4 | 0.10 | code | 59 | 5372 | 61.92 | 62.27 | 42.46 | 32.74 | 0 / 1 |
| ncm | int8 | 0.50 | code | 149 | 0 | 53.78 | 53.80 | 41.78 | 35.54 | 0 / 0 |
| ncm | int4 | 0.25 | code | 149 | 0 | 53.58 | 53.58 | 41.66 | 35.55 | 0 / 0 |

Storage lever, same method, quantiser and share: audit stored as codes against float32:

| Method | Quant | Share | a (code) | a (fp32) | F1 (code) | F1 (fp32) | Difference |
|---|---|---|---|---|---|---|---|
| ncm | int8 | 0.10 | 29 | 7 | 26.78 | 10.57 | +16.21 |
| ncm | int8 | 0.25 | 74 | 18 | 36.08 | 20.32 | +15.76 |
| ncm | int8 | 0.50 | 149 | 37 | 41.78 | 29.76 | +12.02 |
| ncm | int4 | 0.10 | 59 | 7 | 34.97 | 10.82 | +24.15 |
| ncm | int4 | 0.25 | 149 | 18 | 41.66 | 20.51 | +21.14 |
| ncm | int4 | 0.50 | 298 | 37 | 44.92 | 29.97 | +14.95 |
| ncm | bit1 | 0.10 | 236 | 7 | 39.06 | 6.27 | +32.79 |
| ncm | bit1 | 0.25 | 450 | 18 | 41.27 | 15.26 | +26.02 |
| ncm | bit1 | 0.50 | 450 | 37 | 41.27 | 23.38 | +17.89 |
| er_ace | int8 | 0.10 | 29 | 7 | 31.92 | 12.63 | +19.29 |
| er_ace | int8 | 0.25 | 74 | 18 | 41.02 | 25.35 | +15.66 |
| er_ace | int8 | 0.50 | 149 | 37 | 45.23 | 34.30 | +10.93 |
| er_ace | int4 | 0.10 | 59 | 7 | 42.46 | 12.06 | +30.39 |
| er_ace | int4 | 0.25 | 149 | 18 | 48.43 | 24.71 | +23.72 |
| er_ace | int4 | 0.50 | 298 | 37 | 51.42 | 37.33 | +14.08 |
| er_ace | bit1 | 0.10 | 236 | 7 | 50.48 | 11.64 | +38.84 |
| er_ace | bit1 | 0.25 | 450 | 18 | 52.08 | 25.54 | +26.54 |
| er_ace | bit1 | 0.50 | 450 | 37 | 52.08 | 32.60 | +19.48 |

## Budget 6,146,000 bytes

Accuracy without audit (FAA on the dev validation split, mean of seeds):

| Method | fp32 | int8 | int4 | bit1 | buffer items (fp32 / int8 / int4 / bit1) |
|---|---|---|---|---|---|
| ncm | 53.64 | 53.78 | 53.58 | 48.56 | 0 / 0 / 0 / 0 |
| er | 54.13 | 58.60 | 59.35 | 52.81 | 2999 / 11972 / 23898 / 94459 |
| derpp | 51.59 | 54.88 | 55.69 | 48.45 | 2509 / 6727 / 9348 / 13203 |
| er_ace | 59.81 | 63.61 | 64.66 | 59.81 | 2999 / 11972 / 23898 / 94459 |

Best audited configurations by F1 (mean final floor over old tasks):

| Method | Quant | Share | Audit stored as | a per task | Buffer items | FAA | Old-task acc | F1 | Min floor | Floors above reference (final / any), 3 seeds |
|---|---|---|---|---|---|---|---|---|---|---|
| er_ace | int4 | 0.25 | code | 450 | 19398 | 64.27 | 64.70 | 57.40 | 51.54 | 0 / 0 |
| er_ace | int4 | 0.50 | code | 450 | 19398 | 64.27 | 64.70 | 57.40 | 51.54 | 0 / 0 |
| er_ace | int8 | 0.50 | code | 450 | 7472 | 62.94 | 63.36 | 56.02 | 50.71 | 0 / 0 |
| er_ace | int4 | 0.10 | code | 239 | 21508 | 64.07 | 64.69 | 55.45 | 46.90 | 1 / 5 |
| er_ace | int8 | 0.25 | code | 299 | 8982 | 62.95 | 63.32 | 54.89 | 49.60 | 0 / 2 |
| er_ace | bit1 | 0.10 | code | 450 | 89959 | 60.03 | 60.97 | 53.58 | 44.12 | 0 / 0 |
| er_ace | bit1 | 0.25 | code | 450 | 89959 | 60.03 | 60.97 | 53.58 | 44.12 | 0 / 0 |
| er_ace | bit1 | 0.50 | code | 450 | 89959 | 60.03 | 60.97 | 53.58 | 44.12 | 0 / 0 |
| er_ace | int4 | 0.50 | fp32 | 149 | 12019 | 63.54 | 64.13 | 51.07 | 42.22 | 0 / 1 |
| er_ace | int8 | 0.10 | code | 119 | 10782 | 63.32 | 63.96 | 50.50 | 38.43 | 1 / 3 |
| er_ace | int8 | 0.50 | fp32 | 149 | 6021 | 61.70 | 62.13 | 49.57 | 41.36 | 0 / 0 |
| er | int4 | 0.50 | code | 450 | 19398 | 58.96 | 55.60 | 48.20 | 39.54 | 0 / 0 |

Storage lever, same method, quantiser and share: audit stored as codes against float32:

| Method | Quant | Share | a (code) | a (fp32) | F1 (code) | F1 (fp32) | Difference |
|---|---|---|---|---|---|---|---|
| ncm | int8 | 0.10 | 119 | 29 | 40.08 | 26.78 | +13.30 |
| ncm | int8 | 0.25 | 299 | 74 | 45.19 | 36.08 | +9.12 |
| ncm | int8 | 0.50 | 450 | 149 | 46.37 | 41.78 | +4.59 |
| ncm | int4 | 0.10 | 239 | 29 | 44.39 | 26.71 | +17.68 |
| ncm | int4 | 0.25 | 450 | 74 | 46.15 | 36.40 | +9.75 |
| ncm | int4 | 0.50 | 450 | 149 | 46.15 | 41.66 | +4.50 |
| ncm | bit1 | 0.10 | 450 | 29 | 41.27 | 20.26 | +21.01 |
| ncm | bit1 | 0.25 | 450 | 74 | 41.27 | 30.53 | +10.74 |
| ncm | bit1 | 0.50 | 450 | 149 | 41.27 | 35.97 | +5.30 |
| er_ace | int8 | 0.10 | 119 | 29 | 50.50 | 36.86 | +13.64 |
| er_ace | int8 | 0.25 | 299 | 74 | 54.89 | 45.89 | +9.00 |
| er_ace | int8 | 0.50 | 450 | 149 | 56.02 | 49.57 | +6.45 |
| er_ace | int4 | 0.10 | 239 | 29 | 55.45 | 35.91 | +19.54 |
| er_ace | int4 | 0.25 | 450 | 74 | 57.40 | 46.98 | +10.43 |
| er_ace | int4 | 0.50 | 450 | 149 | 57.40 | 51.07 | +6.33 |
| er_ace | bit1 | 0.10 | 450 | 29 | 53.58 | 30.38 | +23.20 |
| er_ace | bit1 | 0.25 | 450 | 74 | 53.58 | 41.90 | +11.68 |
| er_ace | bit1 | 0.50 | 450 | 149 | 53.58 | 48.04 | +5.54 |

