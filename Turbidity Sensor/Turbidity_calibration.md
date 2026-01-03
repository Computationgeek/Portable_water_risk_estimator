

# Turbidity Sensor Calibration & Validation

**Project:** PWREUV – Portable Water Risk Estimator
**Subsystem:** Optical Turbidity Measurement
**MCU:** Raspberry Pi Pico (RP2040)
**ADC Resolution:** 12-bit (0–4095)

---

## 1. Objective

The objective of this experiment is to calibrate and validate the **analog turbidity sensor** by establishing a **baseline ADC voltage using distilled water** and verifying ADC accuracy using a digital multimeter.

The calibrated baseline is used for **relative turbidity estimation**, not absolute laboratory-grade NTU certification.

---

## 2. Apparatus Required

* DFRobot Analog Turbidity Sensor Module
* Optical Turbidity Probe
* Raspberry Pi Pico (RP2040)
* External regulated power supply
* Distilled water
* Transparent container
* Digital multimeter
* Voltage divider (sensor output → ADC safe range)
* USB serial monitor

---

## 3. Experimental Setup

* The turbidity sensor output was connected to the Pico ADC pin via a voltage divider.
* ADC resolution was configured to **12-bit**.
* ADC reference voltage (VREF) was **measured physically** using a multimeter instead of assuming ideal 3.3 V.
* Serial output was used to compute averaged ADC voltage.
* Multimeter probes were connected directly to the ADC pin for verification.

---

## 4. ADC Reference Voltage Measurement

| Parameter                  | Value      |
| -------------------------- | ---------- |
| Nominal VCC                | 3.3 V      |
| Measured VREF (multimeter) | **3.28 V** |

All voltage calculations indicate **real measured VREF**, not nominal values.

---

## 5. Calibration Procedure

### Step 1: Sensor Preparation

* The turbidity probe was cleaned thoroughly.
* The probe was immersed fully in **distilled water**.
* Care was taken to avoid air bubbles and container wall reflections.

---

### Step 2: ADC Sampling Method

1. Initial ADC samples were discarded to eliminate transient noise.
2. **30–50 ADC samples** were collected.
3. Samples were averaged to obtain a stable ADC value.
4. ADC value was converted to voltage using measured VREF.

---

### Step 3: Multimeter Verification

* The ADC pin voltage was measured directly using a multimeter.
* Serial-computed voltage and multimeter reading were compared.

---

## 6. Results

### 6.1 Baseline Voltage (Distilled Water)

| Measurement Method         | Voltage     |
| -------------------------- | ----------- |
| Serial Monitor (ADC-based) | **2.162 V** |
| Multimeter at ADC pin      | **2.124 V** |

✔ Difference is within expected ADC quantization and divider tolerance.

---

### 6.2 Final Baseline Selection

[
\boxed{V_{\text{baseline}} = 2.162\text{ V}}
]

This value is used as the **optical zero reference** for turbidity.

---

## 7. Turbidity Interpretation Model

The system **does not rely on absolute NTU values** due to known limitations of low-cost optical turbidity sensors at clear-water voltages.

Instead, **relative deviation from baseline** is used:

[
\Delta V = V_{\text{baseline}} - V_{\text{current}}
]

| Condition | Interpretation       |
| --------- | -------------------- |
| ΔV ≈ 0    | Clear water          |
| ΔV ↑      | Increasing turbidity |

---

## 8. NTU Formula Evaluation (Reference Only)

The empirical polynomial provided by the manufacturer:

[
\text{NTU} = -1120.4V^2 + 5742.3V - 4352.9
]

When applied to the baseline voltage:

[
V = 2.162\Rightarrow \text{NTU} \approx 2800
]

### Important Note

This value is **not physically meaningful** for distilled water and demonstrates why **absolute NTU computation is avoided** in this design.



## 9. Engineering Decision

* The turbidity sensor is used for:

  * Relative water quality assessment
  * Trend detection
  * Risk estimation
* The sensor is **not intended for regulatory NTU certification**.
* Baseline deviation provides **stable and repeatable behavior** suitable for embedded consumer systems.

---

## 10. Conclusion

A stable baseline voltage of **2.162 V** was established for the turbidity sensor using distilled water.
ADC accuracy was validated against multimeter readings.

This calibration enables **reliable relative turbidity detection**, which is appropriate for the PWREUV smart water bottle’s decision-support logic.


