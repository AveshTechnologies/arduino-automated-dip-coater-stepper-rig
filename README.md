# Automated Lab Dip Coating Stepper Controller (Arduino Uno + CNC Shield V3 + NEMA 17)

Research-grade desktop **sol-gel & thin-film dip coater** starter firmware built on **Arduino Uno**, **CNC Shield V3**, **A4988 stepper driver**, **NEMA 17 + T8 leadscrew linear rig**, and **top/bottom optical limit end-stops** with calibrated `mm/min` immersion/withdrawal speed math.

- **Full Hardware Kit & Lab Documentation:** https://aveshtech.in/projects/automated-dip-coating-lab-process-stepper/
- **Kit Options:** Complete DIY Kit (₹6,849) or Fully Assembled & Bench-Tested (+₹899 → ₹7,748)

---

## Verified Bill of Materials (BOM)

| Qty | Component | Specification |
| :---: | :--- | :--- |
| 1 | Arduino Uno R3 + CNC Shield V3 | Standardized Z/X-axis stepper breakout |
| 1 | A4988 Stepper Driver (1/16 Microstepping) | Configured with 3 microstep jumpers for smooth film withdrawal |
| 1 | NEMA 17 Stepper + T8 200mm Leadscrew Rig | `8mm` lead (4-start) + linear rods & bearings |
| 2 | Top & Bottom Limit End-Stops | Auto-homing + travel over-run protection |
| 1 | 16×2 I2C LCD + Rotary Knob + 12V 3A Bench PSU | Configurable immersion speed, dwell time & multi-cycle count |

## Speed Calibration Formula (T8-8mm Leadscrew, 1/16 Microstepping)

- Full steps per revolution (`NEMA 17`, `1.8°`): `200`
- Microsteps per revolution (`1/16`): `200 × 16 = 3200 steps/rev`
- Leadscrew pitch (`T8`, 4-start): `8 mm/rev` → **`400 steps/mm`**
- Therefore, for a target withdrawal speed $v$ in `mm/min`:
  $$\text{Step Delay (\mu s)} = \frac{60 \times 10^6}{v \times 400} = \frac{150,000}{v}$$

---

## About Avesh Technologies

Engineered and bench-tested at **Avesh Technologies** (Mohali / Chandigarh, India) — maker workshop & R&D electronics lab crafting optical 3D shadow projection lamps, custom 3D printed functional enclosures & decor, and 173+ ESP32, Arduino, ESP8266 & Raspberry Pi IoT project kits.

- **Official Store:** https://aveshtech.in
- **173+ IoT & AIoT Projects Hub:** https://aveshtech.in/projects/
- **Custom 3D Printing Quote Engine:** https://aveshtech.in/custom-3d-printing
- **YouTube Bench Tests & Lamp Demos:** https://www.youtube.com/@AveshTechnologies
- **LinkedIn:** https://www.linkedin.com/company/aveshtech-in/
- **Instagram:** https://www.instagram.com/aveshtech.in_/
- **Engineering Support:** support@aveshtech.in | WhatsApp: https://wa.me/917988456595
