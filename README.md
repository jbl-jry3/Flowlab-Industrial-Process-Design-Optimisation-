# FlowLab: Industrial Process Design & Optimisation Simulator

## The problem

A common industrial process design problem is choosing a pump for peak demand, then running it inefficiently when the plant needs less flow. Imagine a factory where three production lines share one cooling-water pump. The pump must supply all three lines on a busy shift. On a quieter shift, only one line runs. An operator can partially close a valve to reduce flow, but that valve dissipates some of the pressure the pump used electricity to create. The active line still gets cooling water, but the plant may be paying more than necessary to deliver it.

The project is framed around how a factory could minimise the electricity used to deliver cooling water as production demand changes, while maintaining the required flow and pressure.

## What FlowLab does

FlowLab compares two ways of controlling a centrifugal pump as demand changes: throttling with a valve at full speed, or slowing the pump with a variable-speed drive (VSD). For each load it finds where the pump curve meets the system curve, converts head and flow into electrical power, sums power × hours into energy, and turns the saving into a payback period. My own lab measurements check the key modelling assumption, that pipe and fitting losses grow with flow squared.

Built for the first-year BEng Chemical Engineering project *Industrial Process Design & Optimisation*, University of Bath.

## Run it

Open `public/index.html` in a browser. It is a single self-contained page. Fonts load from Google Fonts when online and fall back to system fonts offline.

## What is on the page

| Section | What it does |
|---|---|
| Intro | What the tool is for and why pumping energy matters in industry |
| Cooling circuit | Animated example: one pump, three parallel machines. Click machines on or off, switch between valve and variable-speed control, read flow, head, speed and power |
| Operating point | Power and explanation for the selected strategy, plus the difference against the other one |
| Engineering calculator | Enter any pump curve, system, efficiencies, load profile, tariff and drive cost. Outputs operating points, daily and annual energy, cost saved and simple payback, with a pump-curve vs system-curve chart |
| The science | Six steps from Bernoulli's equation to payback, with worked numbers |
| Lab check | My HM 250.08 pressure-loss data, fitted as Δp = aQⁿ, with K and Re for each section |
| Evidence | What was done, the checks, and the raw lab data |
| Model notes | Assumptions, limitations and the automatic check against the C++ model |

## Model

Let Q be flow and s the fraction of full pump speed.

* System curve: H_sys = H_static + H_friction. Entered either as friction head at a design flow, scaled with Q², or from pipe and fittings using Darcy–Weisbach, H_f = (fL/D + ΣK)·u²/2g, with the Darcy friction factor from the Haaland equation (64/Re when laminar).
* Pump curve at full speed: H = H₀ − aQ², through the shut-off head H₀ and one rated point. By the affinity laws the curve at speed s is H = H₀s² − aQ².
* Valve control: the pump runs at full speed and the valve dissipates the excess head.
* Variable speed: s = √((H_sys + aQ²)/H₀), so the pump makes exactly the head needed.
* Pump efficiency: η = η_best − k(1 − Q/(s·Q_best))².
* Electrical power: P = ρgQH / (η_pump · η_motor · η_drive), with no drive term for valve control. ρ = 1,000 kg/m³, g = 9.81 m/s².
* Energy: E = Σ Pᵢtᵢ over the load profile. Payback = drive installed cost ÷ yearly cost saved.

### Three-machine example (default preset)

H_sys = 5 + 7x² m and H = 18s² − 6x² m with x = Q / 30 L/min; η_best = 0.55 at 30 L/min, k = 0.28; motor 0.84; drive 0.97. These are illustrative values.

| Machines | Q (L/min) | Head needed (m) | Speed | Valve (W) | VSD (W) |
|---:|---:|---:|---:|---:|---:|
| 0 | 0 | 0 | off | 0.0 | 0.0 |
| 1 | 10 | 5.78 | 59.8% | 79.3 | 23.4 |
| 2 | 20 | 8.11 | 77.4% | 115.0 | 59.8 |
| 3 | 30 | 12.00 | 100% | 127.4 | 131.3 |

Default shift (2 h at one machine, 3 h at two, 3 h at three): 0.886 kWh with the valve and 0.620 kWh with the VSD, a 30% saving. At full load the valve is fully open, so the drive's 3% loss makes it 3.9 W worse. Over 250 days at £0.25/kWh the saving is about 66 kWh or £17 a year, so a £300 drive pays back in about 18 years: the method works, but this pump is too small for the saving to matter. The plant-scale preset (about 23 kW, illustrative) pays back in under a year.

## Lab data

GUNT HM 250 hydraulic bench, Group 58, 12 November 2026. Raw files are in `data/`.

* **HM 250.07 Venturi** (25 mm inlet, 10 mm throat), forward and reversed at about 13.9, 10 and 3.9 L/min. At 13.9 L/min static pressure fell 5,458 Pa from inlet to throat while total pressure fell 276 Pa, consistent with Bernoulli in converging flow. The diffuser recovered about 70% of the drop forward but only 21–49% reversed. At 3.9 L/min, sensor offsets (about ±60 Pa) exceed the dynamic pressure, so those runs are not used for velocities.
* **HM 250.08 losses in pipe elements** (4 mm bore, 200 mm sections): orifice, 60° nozzle, straight pipe, S-bend, sharp S-bend, 4 × 90° bend, needle valve. Fitting Δp = aQⁿ to points above Re 4,000 gives n = 1.84–1.99, supporting the Q² loss model. The straight pipe's K is about twice the Blasius friction value; the steady excess (about 1.38) matches entry plus exit losses, so per-fitting K values were found by subtracting the straight-pipe K: sharp 90° bend 1.46, smooth 90° bend 0.11, coil 0.06 per 90°, needle valve 4.33.

The rig is far smaller than an industrial circuit, so the data checks the *form* of the loss model and gives indicative K values; it does not set the plant coefficients.

## Verification

* `model.cpp` (C++17) evaluates the four example operating points and checks them with compile-time `static_assert`s: idle pump off, 20 L/min at two machines, part-load saving, design duty, drive loss at full load.
* The page recomputes those four points every time it loads and reports the difference from `duties.json` (currently under 1×10⁻⁸).
* `node build.mjs` regenerates `public/index.html` from `app.html` and `duties.json`.
* Hand checks of the one-machine powers and shift totals are written out in The science section.

## Limitations

1. Pump curves and efficiencies are illustrative, not from a real datasheet.
2. Motor and drive efficiencies are constant; real ones fall at low load, so part-load savings are optimistic.
3. K values are treated as constant, although the lab data shows K falls 15–30% with Re in friction-dominated sections.
4. Simple payback ignores maintenance, discounting and tariff changes.
5. Minimum pump flow, motor cooling at low speed and drive harmonics are not modelled.

## Files

| File | Purpose |
|---|---|
| `app.html` | Editable page source; contains the `/* DUTY_TABLE */` placeholder |
| `duties.json` | The four operating points exported from `model.cpp` |
| `build.mjs` | Embeds `duties.json` into `app.html` and writes `public/index.html` |
| `public/index.html` | Built, deployable page |
| `model.cpp` | C++17 reference model |
| `vercel.json` | Vercel build settings |
| `data/` | Raw lab CSVs and rig screenshots |

## Rebuild

```sh
c++ -std=c++17 -O2 model.cpp -o flowmodel
./flowmodel > duties.json
node build.mjs
```

On Windows, in a Visual Studio Developer Command Prompt: `cl /nologo /EHsc /std:c++17 model.cpp /Fe:flowmodel.exe`, then `flowmodel.exe > duties.json` and `node build.mjs`.

## References

* Hydraulic Institute, Europump and US Department of Energy (2004). *Variable Speed Pumping: A Guide to Successful Applications*. https://www.energy.gov/sites/prod/files/2014/05/f16/variable_speed_pumping.pdf
* *1A Fluid Flow Experimental Guide*, CE10233 Transport Phenomena 1 (Fluid Flow), University of Bath.
* Transport Phenomena 1 lecture notes, CE10083, section 3 (fluid mechanics), including the table of fitting loss coefficients.
* Coulson and Richardson's *Chemical Engineering*, Volume 1, section 2.4.2.
