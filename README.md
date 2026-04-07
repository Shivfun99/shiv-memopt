# Memopt++



**Memopt++** is a C++-based adaptive Linux memory governor that proactively reduces memory pressure using **cgroups v2**, **ZRAM compression**, and **KSM deduplication** to prevent system lag and OOM crashes under heavy workloads.

Instead of reacting *after* an OOM event, Memopt++ acts early.

---
without memopt++
<img width="1600" height="920" alt="image" src="https://github.com/user-attachments/assets/dcb6aabf-0a67-4ada-8a2d-948040058e2c" />
with memopt++
<img width="1600" height="958" alt="image" src="https://github.com/user-attachments/assets/e11ccdba-3849-43bc-8cfd-3d13615dbfc9" />




##  Overview

Modern Linux systems often become unresponsive under memory-intensive workloads such as:

* 20+ browser tabs
* Chrome + VSCode + Docker
* Large JavaScript applications
* 8GB–16GB RAM laptops

Memopt++ continuously monitors system memory pressure and dynamically applies intelligent control policies before the system reaches critical levels.

---

##  Key Features

* ✅ Real-time memory pressure monitoring
* ✅ Adaptive mode switching (Normal → Emergency)
* ✅ cgroups v2 memory enforcement
* ✅ ZRAM compressed memory management
* ✅ KSM duplicate page merging
* ✅ Chrome process isolation
* ✅ Lightweight C++17 daemon
* ✅ Distributed via APT repository

---

## 🏗 Architecture

```
Monitor  →  Controller  →  Enforcement Layer
```

### 1.Monitor

* Reads `/proc/meminfo`
* Calculates memory pressure percentage
* Tracks Chrome RSS usage

### 2.Controller

Determines system mode dynamically:

* 🟢 Normal
* 🟡 Moderate
* 🟠 Aggressive
* 🔴 Emergency

Adjusts limits and policies based on real-time pressure.

### 3.Enforcement Layer

* Applies `memory.high` (soft limit)
* Applies `memory.max` (hard cap)
* Enables and tunes ZRAM
* Adjusts KSM scanning rate
* Forces reclaim during emergency

---

##  Memory Pressure Formula

```
Pressure % = ((Total RAM - Available RAM) / Total RAM) × 100
```

### Example

* Total RAM = 8GB
* Available RAM = 2GB
* Pressure = 75%

This triggers **Aggressive Mode**.

---

##  Adaptive Modes

| Mode          | Trigger | Behavior                            |
| ------------- | ------- | ----------------------------------- |
| 🟢 Normal     | < 55%   | Monitoring only                     |
| 🟡 Moderate   | > 55%   | Light memory limits                 |
| 🟠 Aggressive | > 75%   | Strong limits + compression         |
| 🔴 Emergency  | > 90%   | Strict enforcement + forced reclaim |

The system automatically scales protection intensity.

---

##  Optimization Techniques

###  cgroups v2

* Applies limits per process group
* Uses `memory.high` and `memory.max`
* Prevents a single app from consuming all RAM

###  ZRAM

* Creates compressed swap inside RAM
* Compresses inactive memory pages
* Faster than disk swap
* Increases effective memory capacity

###  KSM (Kernel Same-page Merging)

* Detects identical memory pages
* Merges duplicates
* Saves 5–15% memory in browser-heavy workloads

---

##  Real-World Example

**Scenario:** 20 YouTube tabs on an 8GB RAM system

### Without Memopt++

* RAM usage > 90%
* System lag
* High swap usage
* Risk of OOM crash

### With Memopt++

* Chrome isolated in cgroup
* Background tabs compressed
* Duplicate memory merged
* Pressure stabilized around 80–85%
* No freeze or OOM

---

##  Installation (Ubuntu / Debian)

### Add Repository Key

```bash
curl -fsSL https://shivfun99.github.io/shiv-memopt-repo/shiv-memopt.gpg | \
sudo gpg --dearmor -o /usr/share/keyrings/shiv-memopt.gpg
```

### Add Repository

```bash
echo "deb [signed-by=/usr/share/keyrings/shiv-memopt.gpg] https://shivfun99.github.io/shiv-memopt-repo stable main" | \
sudo tee /etc/apt/sources.list.d/shiv-memopt.list
```

### Update & Install

```bash
sudo apt update
sudo apt install shiv-memopt
```

---

## Check Status

```bash
sudo shiv-memopt --status
```

Displays:

* Current memory pressure %
* Active mode
* Chrome RSS
* Applied memory limits

---

##  Uninstall

```bash
sudo apt purge shiv-memopt
```

---

##  Build From Source

### Requirements

* C++17 compatible compiler
* Linux kernel with cgroups v2 enabled
* ZRAM support
* KSM enabled

### Build Steps

```bash
git clone https://github.com/Shivfun99/shiv-memopt.git
cd memopt
mkdir build && cd build
cmake ..
make
sudo make install
```

---

## Best Use Cases

✔ 8GB–16GB RAM laptops
✔ Browser-heavy workloads
✔ Development environments
✔ Systems with limited swap
✔ Container-based workflows

---

##  Limitations

* Less noticeable impact on 32GB+ systems
* Cannot significantly reduce active media buffer memory
* CPU-bound workloads unaffected
* Requires root privileges

---

##  Why Memopt++ Is Different

Most systems react only after OOM.

Memopt++:

* Predicts memory pressure
* Applies gradual adaptive control
* Integrates multiple kernel subsystems
* Prevents failure instead of reacting to it

It acts as a lightweight userspace memory governance layer on top of the Linux kernel.

---

##  Future Improvements

* Web dashboard for monitoring
* Prometheus metrics support
* Adaptive learning policy engine
* Container-aware memory control
* Desktop notifications on mode switching

---

##  Contributing

Pull requests are welcome.

For major changes:

1. Open an issue first
2. Discuss proposed improvements
3. Follow clean C++17 coding standards

---

##  License

MIT License

---

##  One-Line Summary

**Memopt++** is a C++ adaptive Linux memory governor that proactively stabilizes memory pressure using cgroups v2, ZRAM compression, and KSM deduplication to prevent system lag and OOM crashes.
