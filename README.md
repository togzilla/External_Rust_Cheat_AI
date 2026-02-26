# Prism Framework
---

### Quick Start
1. **Compile:** Build the Driver solution first, then the User Mode.
2. **Cleanup:** Run the `.bat` script included to clean remnants.
3. **Load:** Use mapper to load the driver into memory.
4. **Warning:** Test in a **VM** first to ensure stability.
5. **Run:** Launch the target, then start the compiled EXE.

---

### Build Order
| Component | Directory | Build System |
|---|---|---|
| Kernel Driver (`.sys`) | `NullKD/` | Visual Studio / WDK |
| User Mode Overlay (`.exe`) | `User/` | Visual Studio |
| Mapper (`.exe`) | `kdmapper/` | Visual Studio |

---

> **Disclaimer:** This project is for educational purposes only.
