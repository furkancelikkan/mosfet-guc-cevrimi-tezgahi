# Design Summary (v0.1)

English summary of the [full design report](../D3_Tasarim_Raporu_v0.1.md) (Turkish, 22 December 2026). All figures are calculated or simulated. No measurements exist yet.

## Main decisions

- **Sample: IRF520N.** It is the only candidate that heats itself by about 80 K within a 10 A supply limit. Low-resistance parts used in UAV motor controllers rise by only 4–8 K at 10 A.
- **Forced-air heatsink.** A bare TO-220 needs roughly 2 minutes for an 80 K cycle; with a heatsink it takes 6 s. The heatsink must dissipate about 23 W continuously, which calls for about 0.43 K/W.
- **Two legs.** One sample heats while the other cools, so the supply is never left open-circuit and its output capacitor does not discharge into a sample.
- **Separate cut-off switch.** Current can be interrupted even if a sample fails short.

## Part comparison

Heatsink at 35 °C, 3 s + 3 s cycle, maximum datasheet values:

| Part | RDS(on) max | RthJC max | Swing at 10 A | Current for 80 K |
|---|---|---|---|---|
| IRF520N | 200 mΩ | 3.1 K/W | thermal runaway | 7.9 A |
| IRF540N | 44 mΩ | 1.15 K/W | 8 K | 25 A |
| AUIRFZ44N | 17.5 mΩ | 1.5 K/W | 4 K | 36 A |

The IRF540N values come from a secondary source and still need checking against the datasheet. A 5 % current error moves the swing from 80 K to 97 K, so the current is set per sample and then held constant.

## Peak sample current

ngspice, assuming a 1000 µF supply output capacitor and an approximate MOSFET model:

| Configuration | Peak current |
|---|---|
| One leg, 12 V limit | 55 A |
| One leg, 6 V limit | 31 A |
| Two legs, 50 µs overlap | 12 A |

The pulsed-current limit of the IRF520N is 38 A.

![Simulated current pulse (labels in Turkish)](../sekil/S2_akim_darbesi.png)

## Measurement

The ageing indicator is the cold RDS(on), read 0.3 ms after a leg takes over the current. The error budget for its drift on the IRF520N, based on assumed inputs:

| Source | Contribution |
|---|---|
| Temperature, ±1 K | 0.70 % |
| Current channel | 0.37 % |
| Contact resistance, 0.5 mΩ | 0.25 % |
| Voltage channel, 1 mV | 0.06 % |
| Shunt and ADC | 0.1 % |
| **Total** | **±0.8 %** |

Without Kelvin connections at the leads the total grows to ±2.6 %.

## Firmware

A hardware-independent C core covers temperature compensation, filtering, two thresholds (+10 % warning, +20 % end of life), leg sequencing and six latched fault types. Its 71 checks pass on a PC.

Run on per-minute summaries of the NASA IRF520N data, the indicator warned on all 14 samples with a recorded failure and on neither of the 2 without one. The warning came 2–110 minutes **after** the failure time in that data, whose limit corresponds to about 8 % drift. The method detects degradation; it does not predict it. Two healthy samples are too few to estimate a false-alarm rate.

## Limits and open questions

- No visible ageing is expected from 20,000 cycles at 80 K. Visible ageing needs a separate test with the case above 200 °C, which requires written approval and extra safety measures.
- The output capacitance and current-mode response of the laboratory supply are unknown.
- The gate driver, amplifier, shunt and cut-off switch are not selected.
- The heat capacity of the die is an assumed value (0.01 J/K).

Sources are listed in the full report.
