# TDS Sensor – Calibration, Formulas, and Validation

## Overview

The Total Dissolved Solids (TDS) sensor is used to estimate the ionic content of water by measuring electrical conductivity. Since the raw analog output varies across probes and environments, calibration is required to obtain meaningful and repeatable values.

This project uses a **single-point scale calibration** method suitable for a portable embedded system.

---

## Sensor & Test Setup

* Sensor supply voltage: **3.3 V**
* ADC resolution: **12-bit (0–4095)**
* Measurement temperature: **~25 °C**
* Probe stabilization time: **30 seconds**
* ADC readings averaged for noise reduction

---

## Measured Sensor Voltages

| Water Sample    | Measured Voltage (V) | Description                            |
| --------------- | -------------------- | -------------------------------------- |
| Distilled Water | 0.048 V              | Near-zero ionic content (sanity check) |
| Tap Water       | 0.206 V              | Moderate dissolved solids (reference)  |
| Salted Water    | 2.408 V              | High ionic concentration               |

---

## ADC to Voltage Conversion

Raw ADC values are converted to voltage using:

```
Voltage (V) = (ADC_raw × Vref) / ADC_max
```

Where:

* `ADC_raw` = raw ADC reading
* `Vref` = 3.3 V
* `ADC_max` = 4095

---

## Raw TDS Calculation Formula

The uncalibrated TDS value is computed using the empirical polynomial:

```
TDS_raw (ppm) =
(133.42 × V³) − (255.86 × V²) + (857.39 × V)
```

Where:

* `V` = sensor output voltage in volts
* `TDS_raw` = uncalibrated TDS value in ppm

---

## Calibration Method

### Reference Selection

* **Distilled water** is used only to verify near-zero sensor response.
* **Tap water** is used as the **single-point calibration reference**.
* Reference tap water TDS is assumed to be **300 ppm**, based on local water quality data.

---

## Calibration Factor (k-factor)

The calibration factor is calculated as:

```
k = TDS_reference / TDS_raw
```

Using:

* `TDS_reference = 300 ppm`
* Measured voltage in tap water = `0.206 V`
* Calculated `TDS_raw ≈ 168.5 ppm`

```
k = 300 / 168.5 ≈ 1.78
```

---

## Final Calibrated TDS Formula

```
TDS (ppm) =
[(133.42 × V³) − (255.86 × V²) + (857.39 × V)] × k
```

Where:

* `k = 1.78`

---

## Validation Results

* Distilled water produces near-zero TDS readings.
* Tap water produces readings close to **300 ppm**.
* Salted water produces significantly higher TDS values.

The observed trend confirms correct sensor behavior and successful calibration.

---

## Notes & Limitations

* The TDS sensor measures **ionic concentration only**.
* It does **not** detect biological contamination or chemical toxins.
* Low TDS does not guarantee potable water.
* Calibration is environment-specific and should be repeated if probe or supply conditions change.
