# Pilot C — rejected on public development, no holdout

F4 OPEN; F5 gated. The executed delayed-feedback network calibration experiment used the already-declared PUBLIC_PROTOCOL_C. The matched graph-aware beam was stronger than the candidate in every realized family. Independent replay checked 46,080 decisions, 1,920 episodes, 6,030 attempts, 1,469 erasures, 12,060 charged units, and 46,080 posterior terminal risks; 15,360 transfer decisions checked. The independent graph bound enumerated 65,767,872 subsets on 192 layouts.

| Family | Beam realized | Candidate realized | Benefit | Simultaneous lower |
|---|---:|---:|---:|---:|
| persistent | .27890625 | .3026041667 | -.0236979167 | -.0672331549 |
| transfer | .3588541667 | .38359375 | -.0247395833 | -.0571130858 |
| switch | .3786458333 | .3930989583 | -.014453125 | -.0497774536 |

8/24 public family/control comparisons passed all three margins. No pass against beam. The exact stationary Bayesian dynamic program was independently reconstructed with integer arithmetic on all 128 stationary layouts. Beam erasure tree expected scores were independently reconstructed over 76,984 nodes in 384 policy trees. Maximum attainable expected advantage over beam on these particular stationary layouts, even with unlimited computational planning under the disclosed model, is:
- persistent: .2992589314778646 - .2688799540201823 = .03037897745768231
- transfer: .3711161295572917 - .3346173604329427 = .03649876912434896

Both below +.05. This is an expectation bound on the declared stationary model and public layout sample; not a pointwise realized-sample bound or claim about all future task distributions. No exact switch value is asserted. No independent reoptimization of approximate beam search. Beam had 1800 proposal evaluations per decision and candidate 1200; equality not yet qualified. Nuisance reports contain no law information, so this is not a learned multimodal perception test. Full code and raw public evidence were generated in the scratch execution environment, not yet transferred to GitHub (container network unavailable). The checkpoint and reproduction files are retained locally. SHA-256 of the primary source: 81e70130fcaf108a0c68f337ca84b6a95fbd4cc66a542d1e87d2e6a6119f377b; independent replay source d1a458100a0fb33074035c55a3c6054f3e3bcbcfb33230efa894bc7e66690c80; summary 2d3d86c9b828f28e58c9d0c0176410f566db38e5ec89b04596fe8051c6056a34. Retire C as a CG2 candidate; preserve negative evidence. No historical lock, threshold, or holdout altered.