# TDS Sensor Documentation
Overview

The Total Dissolved Solids (TDS) sensor is used to estimate the ionic content of water by measuring electrical conductivity. Since raw analog output varies across probes and environments, calibration is required to obtain meaningful and repeatable values.

This project uses a single-point scale calibration method suitable for a portable embedded system.

Sensor & Test Setup

Sensor supply voltage: 3.3 V

ADC resolution: 12-bit (0–4095)

Measurement temperature: ~25 °C

Probe stabilization time: 30 seconds

ADC readings averaged for noise reduction

Measured Sensor Voltages
Water Sample	Measured Voltage (V)	Description
Distilled Water	0.048	Near-zero ionic content (sanity check)
Tap Water	0.206	Moderate dissolved solids (reference)
Salted Water	2.408	High ionic concentration
