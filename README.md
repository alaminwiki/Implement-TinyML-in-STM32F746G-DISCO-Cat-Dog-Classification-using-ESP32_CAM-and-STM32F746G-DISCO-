# Implement-TinyML-in-STM32F746G-DISCO-Cat-Dog-Classification-using-ESP32_CAM-and-STM32F746G-DISCO-


Project Video : https://youtu.be/k_eWJdKfDL8 


<img width="1481" height="823" alt="Screenshot 2026-12-10 090330" src="https://github.com/user-attachments/assets/8c0d2f9e-fa40-4897-97a7-d264f79a2951" />


<img width="1886" height="867" alt="Screenshot 2026-12-10 090826" src="https://github.com/user-attachments/assets/4861d02b-224f-423f-b9cd-b870f50221ae" />

<img width="1622" height="775" alt="Screenshot 2026-12-10 090731" src="https://github.com/user-attachments/assets/1a8a0e2e-120d-4f7a-ba3d-98f3004adf2f" />

<img width="1558" height="810" alt="Screenshot 2026-12-10 090526" src="https://github.com/user-attachments/assets/ba64282d-fdcb-41a9-a72a-3448216926ff" />


# Cat vs. Dog Classification on STM32F746G-DISCO with ESP32-CAM (TinyML / X-CUBE-AI)

An end-to-end **TinyML / Edge AI** project  that trains a custom lightweight Convolutional Neural Network (CNN) in TensorFlow/Keras, applies **Full INT8 Post-Training Quantization**, and deploys it onto an **STM32F746G-DISCO** (ARM Cortex-M7 @ 216 MHz) paired with an **ESP32-CAM**.

---

## Key Highlights

- **90.24% Official Test Accuracy** on the TensorFlow Datasets `cats_vs_dogs` benchmark using a compact **125,954-parameter** CNN.
- **Embedded-First Preprocessing:** Resized to **96×96 Grayscale** (3× lower input memory footprint than RGB) and normalized to `[0.0, 1.0]`.
- **Full INT8 Quantization:** Converted to TensorFlow Lite (`TFLITE_BUILTINS_INT8`) with representative dataset calibration—shrinking the model to **~148.8 KB Flash** and **~47.8 KB RAM** for activations.
- **Bare-Metal Deployment:** Running on **STM32F746NG** (1024 KB Flash, 320 KB internal SRAM) with **I-Cache, D-Cache, and Hardware FPU (`fpv5-sp-d16`)** enabled via **X-CUBE-AI v10.2.1**.
- **On-Chip Image & Display Pipeline:** Integrates **SDMMC1 (4-bit) + FatFS**, **LibJPEG**, **LTDC (480×272 RGB565)**, **DMA2D**, and external **FMC SDRAM** (framebuffer at `0xC0000000`).

---

## Model Training & Architecture

Trained on Google Colab (T4 GPU) using **TensorFlow 2.21.0** on the `cats_vs_dogs` dataset (**18,610** train / **2,326** validation / **2,326** test images):

- **Data Augmentation:** `RandomFlip("horizontal")`, `RandomRotation(0.1)`, `RandomZoom(0.1)`, `RandomContrast(0.2)`
- **Feature Extractor:** 4× `Conv2D (3×3, ReLU)` + `MaxPooling2D (2×2)` blocks (`16 → 32 → 64 → 64` filters)
- **Classifier Head:** `Flatten` (1,024) → `Dense(64, ReLU)` → `Dropout(0.5)` → `Dense(2, Softmax)`
- **Training Setup:** Adam (`lr=0.0005`), `SparseCategoricalCrossentropy`, `EarlyStopping` (patience 8), `ReduceLROnPlateau` (factor 0.5, patience 3)
- **Test Set Performance:** **90.24% accuracy** (`loss: 0.2327`)

---

## Edge AI Deployment Specs (X-CUBE-AI)

| Metric | Value |
| :--- | :--- |
| **Target MCU** | `STM32F746NGHx` (ARM Cortex-M7 @ 216 MHz) |
| **Model Format** | TensorFlow Lite — Full INT8 Quantized (`Img_cnn_int8_Sigmoid.tflite`) |
| **AI Runtime** | STM32Cube.AI MCU Runtime (`X-CUBE-AI v10.2.1`, `NetworkRuntime1020_CM7_GCC.a`) |
| **Compute Complexity** | 20,634,612 MACCs (~20.63M) |
| **Model Flash Footprint** | 152,354 Bytes (~148.8 KB) |
| **Activation RAM Buffer** | 48,936 Bytes (~47.8 KB) |
| **Heap / Stack Size** | `0x800` (2 KB) / `0x800` (2 KB) |

---

## Hardware & Software Stack

### Hardware
- **Inference Board:** STM32F746G-DISCO (STM32F746NG, 1 MB Flash, 320 KB SRAM, 25 MHz HSE)
- **Camera Module:** ESP32-CAM
- **Display:** Onboard 4.3" 480×272 RGB LCD-TFT (`RK043FN48H-CT672B`)
- **External Memory & Storage:** FMC SDRAM (`MT48LC4M32B2B5-6A`) + MicroSD slot (`PC13` detect)
- **Serial Interfaces:** `USART1` (ST-LINK Virtual COM Port) & `USART6` (`PC6`/`PC7` Arduino TX/RX)

### Software & Middleware
- **ML Training:** Python 3, TensorFlow 2.21.0, TensorFlow Datasets, Google Colab (T4 GPU)
- **MCU Configuration:** STM32CubeMX v6.16.1 (`STM32Cube FW_F7 V1.17.4`)
- **AI Pack:** `STMicroelectronics.X-CUBE-AI` v10.2.1
- **IDE & Compiler:** STM32CubeIDE (`arm-none-eabi-gcc`)
- **Middleware & Drivers:** `FATFS`, `LIBJPEG`, `STM32746G-Discovery` BSP

---

