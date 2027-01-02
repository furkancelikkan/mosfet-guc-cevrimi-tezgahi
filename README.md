# MOSFET Power Cycling Bench

A two-leg test bench that heats and cools IRF520N samples with their own conduction loss and tracks ageing through the drift of on-resistance, RDS(on).

**Status: preliminary design (v0.1).** All figures come from calculation or simulation. The board has not been built, nothing has been measured, and the firmware has not run on a target board.

![Section view of the bench](3b/08_kesit.png)

| Quantity | Target |
|---|---|
| Current | 8–10 A, alternating between two legs |
| Junction temperature swing | about 80 K |
| Cycle | 3 s heating, 3 s cooling |
| Uncertainty of RDS(on) drift | ±0.8 % (error budget) |

## Contents

- [`docs/design-summary.md`](docs/design-summary.md): design decisions, results and open questions
- [`D3_Tasarim_Raporu_v0.1.md`](D3_Tasarim_Raporu_v0.1.md): full design report, in Turkish
- `analiz/`: thermal model and error budget (Python, needs numpy and scipy)
- `benzetim/`: single-leg and two-leg power circuit (ngspice)
- `firmware/`: health indicator and state machine (C11), unit-tested on a PC
- `3b/`: enclosure and layout (STEP, 3MF)

Folder names and code comments are in Turkish.

## Run

    cd firmware && make
    cd analiz && python3 isil_model.py

## Data source

The NASA Ames MOSFET Thermal Overstress data set is not included. The per-minute summaries used to try out the firmware came from a third party's unlicensed repository, so those files and the plot made from them are left out.
