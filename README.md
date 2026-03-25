# FPGA-Accelerated SVM and WFSVM Implementations on PYNQ-Z2

This repository contains the hardware overlays, control scripts, and Python implementations used in the experimental evaluation of Support Vector Machine (SVM) and Weighted Feature SVM (WFSVM) models deployed on the PYNQ-Z2 FPGA platform.

The code and overlays correspond directly to the results reported in the associated journal article and are provided to support reproducibility and verification of the published findings.

---

## Repository Structure

The repository is organized into the following directories:

### 1. Batch_Processing/
Contains FPGA overlay files a for batch-mode SVM inference, where multiple samples are processed sequentially using a single hardware accelerator instance.

**Contents:**
- `.bit` file (FPGA overlay)
- `.tcl` hardware configuration file
- Python overlay 

---

### 2. Parallel_Processing/
Includes overlays and scripts implementing parallel SVM inference, enabling improved throughput through concurrent computation.

**Contents:**
- `.bit` file
- `.tcl` file
- Python overlay scripts

---

### 3. Optimized_Parallel_Processing/
Provides optimized parallel SVM implementations with enhanced hardware utilization and reduced  latency.

**Contents:**
- `.bit` file
- `.tcl` file
- Python overlay scripts

---

### 4. WFSVM/
Contains the WFSVM implementation. Feature weighting is performed at the software level, and the weighted feature vectors are evaluated using the same FPGA-based SVM accelerator.

**Contents:**
- FPGA overlay files (`.bit`, `.tcl`)
- Python overlay scripts for FPGA inference
- Python source files for WFSVM feature-weight generation and optimization

---

### 5. Without_BRAM/
Includes FPGA implementations that do not use BRAM resources, intended for comparative evaluation of resource utilization and performance.

**Contents:**
- `.bit` file
- `.tcl` file
- Python overlay scripts

---

## WFSVM Python Code Description

The WFSVM algorithm is implemented using Python scripts that:
- Generate multiple candidate feature-weight sets (`dothis.py`)
- Apply feature weighting to the dataset
- Train and evaluate SVM models iteratively to identify optimal feature weights (`WFSVM Python code.py`)

## Convert.py
A Python-based implementation of the model along with a conversion step to generate C code compatible with Vivado High-Level Synthesis (HLS).

## Hardware Platform

- Board: **PYNQ-Z2 (Zynq-7020)**
- Interface: AXI-Lite
  Python (PYNQ framework)

All overlays were tested and validated on the PYNQ-Z2 board.

---

## Related Publication

This repository supports the experimental results presented in the associated journal article on FPGA-accelerated SVM and WFSVM models.

---

## License

The code and overlays are provided for academic and research use.
