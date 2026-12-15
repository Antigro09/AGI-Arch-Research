# Track B dev grid, encoder `task1`: 903 runs, 301 configurations

## Budget 384,125 bytes

Accuracy without audit (FAA on the dev validation split, mean of seeds):

| Method | fp32 | int8 | int4 | bit1 | buffer items (fp32 / int8 / int4 / bit1) |
|---|---|---|---|---|---|
| ncm | 19.93 | 19.91 | 19.67 | 19.71 | 0 / 0 / 0 / 0 |
| er | 11.68 | 18.04 | 20.67 | 19.91 | 187 / 740 / 1478 / 5814 |
| derpp | 10.61 | 13.86 | 14.81 | 12.24 | 156 / 416 / 578 / 812 |
| er_ace | 16.95 | 23.80 | 27.26 | 26.23 | 187 / 740 / 1478 / 5814 |

Best audited configurations by F1 (mean final floor over old tasks):

| Method | Quant | Share | Audit stored as | a per task | Buffer items | FAA | Old-task acc | F1 | Min floor | Floors above reference (final / any), 3 seeds |
|---|---|---|---|---|---|---|---|---|---|---|
| er_ace | bit1 | 0.50 | code | 295 | 2864 | 24.24 | 24.44 | 17.63 | 11.26 | 3 / 17 |
| er_ace | bit1 | 0.25 | code | 147 | 4344 | 25.64 | 26.07 | 16.74 | 8.87 | 0 / 0 |
| ncm | bit1 | 0.25 | code | 147 | 0 | 19.71 | 20.12 | 12.76 | 3.74 | 0 / 0 |
| er_ace | bit1 | 0.10 | code | 59 | 5224 | 26.04 | 26.77 | 11.90 | 4.02 | 0 / 1 |
| er_ace | int4 | 0.50 | code | 74 | 738 | 23.67 | 22.99 | 10.22 | 2.96 | 0 / 0 |
| ncm | bit1 | 0.10 | code | 59 | 0 | 19.71 | 20.12 | 9.40 | 1.01 | 0 / 0 |
| er_ace | int4 | 0.25 | code | 37 | 1108 | 25.27 | 25.31 | 8.58 | 2.75 | 0 / 0 |
| er | bit1 | 0.50 | code | 295 | 2864 | 18.34 | 12.86 | 8.17 | 1.71 | 3 / 11 |
| er | bit1 | 0.25 | code | 147 | 4344 | 19.09 | 13.65 | 6.94 | 1.22 | 0 / 2 |
| ncm | int4 | 0.25 | code | 37 | 0 | 19.67 | 19.93 | 6.71 | 0.89 | 0 / 0 |
| er_ace | int8 | 0.50 | code | 37 | 370 | 20.44 | 19.57 | 6.00 | 0.51 | 0 / 0 |
| er | bit1 | 0.10 | code | 59 | 5224 | 19.41 | 14.02 | 4.29 | 0.29 | 0 / 0 |

Storage lever, same method, quantiser and share: audit stored as codes against float32:

| Method | Quant | Share | a (code) | a (fp32) | F1 (code) | F1 (fp32) | Difference |
|---|---|---|---|---|---|---|---|
| ncm | int8 | 0.10 | 7 | 1 | 1.55 | 0.01 | +1.54 |
| ncm | int8 | 0.25 | 18 | 4 | 3.63 | 0.74 | +2.89 |
| ncm | int4 | 0.10 | 14 | 1 | 2.64 | 0.01 | +2.63 |
| ncm | int4 | 0.25 | 37 | 4 | 6.71 | 0.74 | +5.97 |
| ncm | bit1 | 0.10 | 59 | 1 | 9.40 | 0.01 | +9.39 |
| ncm | bit1 | 0.25 | 147 | 4 | 12.76 | 1.06 | +11.70 |
| er_ace | int8 | 0.10 | 7 | 1 | 1.57 | 0.02 | +1.55 |
| er_ace | int8 | 0.25 | 18 | 4 | 3.46 | 0.70 | +2.77 |
| er_ace | int8 | 0.50 | 37 | 9 | 6.00 | 0.77 | +5.23 |
| er_ace | int4 | 0.10 | 14 | 1 | 4.20 | 0.02 | +4.18 |
| er_ace | int4 | 0.25 | 37 | 4 | 8.58 | 1.07 | +7.51 |
| er_ace | int4 | 0.50 | 74 | 9 | 10.22 | 2.27 | +7.95 |
| er_ace | bit1 | 0.10 | 59 | 1 | 11.90 | 0.02 | +11.88 |
| er_ace | bit1 | 0.25 | 147 | 4 | 16.74 | 0.97 | +15.77 |
| er_ace | bit1 | 0.50 | 295 | 9 | 17.63 | 2.99 | +14.64 |

## Budget 1,536,500 bytes

Accuracy without audit (FAA on the dev validation split, mean of seeds):

| Method | fp32 | int8 | int4 | bit1 | buffer items (fp32 / int8 / int4 / bit1) |
|---|---|---|---|---|---|
| ncm | 19.93 | 19.91 | 19.67 | 19.71 | 0 / 0 / 0 / 0 |
| er | 18.21 | 22.06 | 22.69 | 20.64 | 749 / 2987 / 5962 / 23543 |
| derpp | 15.30 | 18.80 | 18.43 | 15.90 | 627 / 1678 / 2332 / 3291 |
| er_ace | 23.76 | 30.71 | 32.41 | 28.76 | 749 / 2987 / 5962 / 23543 |

Best audited configurations by F1 (mean final floor over old tasks):

| Method | Quant | Share | Audit stored as | a per task | Buffer items | FAA | Old-task acc | F1 | Min floor | Floors above reference (final / any), 3 seeds |
|---|---|---|---|---|---|---|---|---|---|---|
| er_ace | int4 | 0.50 | code | 298 | 2982 | 30.79 | 31.60 | 24.11 | 15.58 | 1 / 7 |
| er_ace | bit1 | 0.50 | code | 450 | 19043 | 28.02 | 28.87 | 22.60 | 14.44 | 0 / 0 |
| er_ace | bit1 | 0.25 | code | 450 | 19043 | 28.02 | 28.87 | 22.60 | 14.44 | 0 / 0 |
| er_ace | int4 | 0.25 | code | 149 | 4472 | 31.61 | 32.44 | 21.77 | 11.45 | 0 / 4 |
| er_ace | bit1 | 0.10 | code | 236 | 21183 | 28.07 | 28.85 | 20.63 | 12.33 | 2 / 6 |
| er_ace | int4 | 0.10 | code | 59 | 5372 | 32.46 | 33.40 | 17.86 | 7.62 | 1 / 5 |
| er_ace | int8 | 0.50 | code | 149 | 1497 | 27.38 | 27.60 | 17.37 | 9.74 | 0 / 2 |
| er_ace | int8 | 0.25 | code | 74 | 2247 | 29.70 | 30.18 | 16.48 | 8.90 | 0 / 1 |
| ncm | bit1 | 0.75 | code | 450 | 0 | 19.71 | 20.12 | 15.09 | 4.55 | 0 / 0 |
| ncm | bit1 | 0.50 | code | 450 | 0 | 19.71 | 20.12 | 15.09 | 4.55 | 0 / 0 |
| ncm | bit1 | 0.25 | code | 450 | 0 | 19.71 | 20.12 | 15.09 | 4.55 | 0 / 0 |
| ncm | int4 | 0.75 | code | 448 | 0 | 19.67 | 19.93 | 14.78 | 5.72 | 16 / 88 |

Storage lever, same method, quantiser and share: audit stored as codes against float32:

| Method | Quant | Share | a (code) | a (fp32) | F1 (code) | F1 (fp32) | Difference |
|---|---|---|---|---|---|---|---|
| ncm | int8 | 0.10 | 29 | 7 | 6.12 | 1.55 | +4.57 |
| ncm | int8 | 0.25 | 74 | 18 | 9.62 | 3.63 | +5.99 |
| ncm | int8 | 0.50 | 149 | 37 | 12.23 | 6.74 | +5.49 |
| ncm | int4 | 0.10 | 59 | 7 | 8.59 | 1.47 | +7.13 |
| ncm | int4 | 0.25 | 149 | 18 | 12.16 | 3.72 | +8.43 |
| ncm | int4 | 0.50 | 298 | 37 | 13.97 | 6.71 | +7.26 |
| ncm | bit1 | 0.10 | 236 | 7 | 13.67 | 2.13 | +11.55 |
| ncm | bit1 | 0.25 | 450 | 18 | 15.09 | 4.03 | +11.06 |
| ncm | bit1 | 0.50 | 450 | 37 | 15.09 | 7.52 | +7.57 |
| er_ace | int8 | 0.10 | 29 | 7 | 11.64 | 3.21 | +8.43 |
| er_ace | int8 | 0.25 | 74 | 18 | 16.48 | 7.55 | +8.93 |
| er_ace | int8 | 0.50 | 149 | 37 | 17.37 | 10.54 | +6.82 |
| er_ace | int4 | 0.10 | 59 | 7 | 17.86 | 2.52 | +15.34 |
| er_ace | int4 | 0.25 | 149 | 18 | 21.77 | 8.55 | +13.21 |
| er_ace | int4 | 0.50 | 298 | 37 | 24.11 | 13.30 | +10.82 |
| er_ace | bit1 | 0.10 | 236 | 7 | 20.63 | 2.25 | +18.38 |
| er_ace | bit1 | 0.25 | 450 | 18 | 22.60 | 5.86 | +16.74 |
| er_ace | bit1 | 0.50 | 450 | 37 | 22.60 | 10.41 | +12.18 |

## Budget 6,146,000 bytes

Accuracy without audit (FAA on the dev validation split, mean of seeds):

| Method | fp32 | int8 | int4 | bit1 | buffer items (fp32 / int8 / int4 / bit1) |
|---|---|---|---|---|---|
| ncm | 19.93 | 19.91 | 19.67 | 19.71 | 0 / 0 / 0 / 0 |
| er | 22.04 | 23.36 | 23.66 | 20.72 | 2999 / 11972 / 23898 / 94459 |
| derpp | 18.73 | 19.30 | 19.51 | 17.14 | 2509 / 6727 / 9348 / 13203 |
| er_ace | 30.21 | 34.43 | 34.47 | 29.04 | 2999 / 11972 / 23898 / 94459 |

Best audited configurations by F1 (mean final floor over old tasks):

| Method | Quant | Share | Audit stored as | a per task | Buffer items | FAA | Old-task acc | F1 | Min floor | Floors above reference (final / any), 3 seeds |
|---|---|---|---|---|---|---|---|---|---|---|
| er_ace | int4 | 0.25 | code | 450 | 19398 | 34.62 | 35.59 | 28.79 | 19.51 | 0 / 0 |
| er_ace | int4 | 0.50 | code | 450 | 19398 | 34.62 | 35.59 | 28.79 | 19.51 | 0 / 0 |
| er_ace | int8 | 0.50 | code | 450 | 7472 | 33.37 | 34.45 | 27.72 | 17.12 | 0 / 0 |
| er_ace | int8 | 0.25 | code | 299 | 8982 | 34.01 | 35.00 | 27.34 | 17.93 | 2 / 9 |
| er_ace | int4 | 0.10 | code | 239 | 21508 | 34.60 | 35.70 | 26.67 | 16.36 | 1 / 7 |
| er_ace | int4 | 0.50 | fp32 | 149 | 12019 | 33.93 | 34.91 | 24.65 | 13.92 | 1 / 3 |
| er_ace | int8 | 0.50 | fp32 | 149 | 6021 | 32.90 | 33.89 | 23.94 | 12.67 | 0 / 0 |
| er_ace | int8 | 0.10 | code | 119 | 10782 | 34.18 | 35.24 | 23.49 | 13.20 | 2 / 4 |
| er_ace | bit1 | 0.25 | code | 450 | 89959 | 28.93 | 29.81 | 23.46 | 15.02 | 0 / 0 |
| er_ace | bit1 | 0.50 | code | 450 | 89959 | 28.93 | 29.81 | 23.46 | 15.02 | 0 / 0 |
| er_ace | bit1 | 0.10 | code | 450 | 89959 | 28.93 | 29.81 | 23.46 | 15.02 | 0 / 0 |
| er_ace | int8 | 0.25 | fp32 | 74 | 9016 | 33.81 | 34.89 | 20.65 | 11.64 | 0 / 1 |

Storage lever, same method, quantiser and share: audit stored as codes against float32:

| Method | Quant | Share | a (code) | a (fp32) | F1 (code) | F1 (fp32) | Difference |
|---|---|---|---|---|---|---|---|
| ncm | int8 | 0.10 | 119 | 29 | 11.15 | 6.12 | +5.02 |
| ncm | int8 | 0.25 | 299 | 74 | 14.09 | 9.62 | +4.47 |
| ncm | int8 | 0.50 | 450 | 149 | 14.99 | 12.23 | +2.76 |
| ncm | int4 | 0.10 | 239 | 29 | 13.33 | 6.10 | +7.22 |
| ncm | int4 | 0.25 | 450 | 74 | 14.81 | 9.58 | +5.23 |
| ncm | int4 | 0.50 | 450 | 149 | 14.81 | 12.16 | +2.65 |
| ncm | bit1 | 0.10 | 450 | 29 | 15.09 | 6.37 | +8.72 |
| ncm | bit1 | 0.25 | 450 | 74 | 15.09 | 10.32 | +4.77 |
| ncm | bit1 | 0.50 | 450 | 149 | 15.09 | 12.78 | +2.31 |
| er_ace | int8 | 0.10 | 119 | 29 | 23.49 | 13.24 | +10.25 |
| er_ace | int8 | 0.25 | 299 | 74 | 27.34 | 20.65 | +6.69 |
| er_ace | int8 | 0.50 | 450 | 149 | 27.72 | 23.94 | +3.78 |
| er_ace | int4 | 0.10 | 239 | 29 | 26.67 | 13.64 | +13.03 |
| er_ace | int4 | 0.25 | 450 | 74 | 28.79 | 19.78 | +9.02 |
| er_ace | int4 | 0.50 | 450 | 149 | 28.79 | 24.65 | +4.14 |
| er_ace | bit1 | 0.10 | 450 | 29 | 23.46 | 9.44 | +14.02 |
| er_ace | bit1 | 0.25 | 450 | 74 | 23.46 | 15.44 | +8.02 |
| er_ace | bit1 | 0.50 | 450 | 149 | 23.46 | 20.00 | +3.46 |

