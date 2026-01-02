# TURBIDITY SENSOR CALIBRATION

## Baseline calibration using distilled water

## Apparatus Required
1. Distilled water (you already have this)
2. Clean transparent container
3. Turbidity sensor connected to the MCU(GPIO28)
4. Serial output on serial monitor

Step-by-step procedure

Step 1: Prepare the setup

Power OFF the system

Clean the turbidity probe (rinse with distilled water)

Fill the container with distilled water

Ensure no bubbles, no shaking

Step 2: Enter calibration mode

You should have one explicit calibration mode, for example:

Hold button during power-on
or

Long press button (5s)

Display:

CALIBRATION
TURBIDITY
PLACE IN DISTILLED WATER

Step 3: Stabilize

Place sensor fully in distilled water

Wait 3–5 seconds

Do NOT move the sensor

Step 4: Sample and average

Take 30–50 ADC samples

Average them

Convert to voltage

This averaged voltage is yo
