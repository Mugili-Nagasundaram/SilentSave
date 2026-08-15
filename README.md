# 🫀 SILENT SAVE: AI-Powered System for Early Detection of Silent Heart Attack

**SILENT SAVE** is an integrated IoT and Machine Learning system designed for real-time cardiac monitoring and early prediction of silent heart attacks in high-risk patients.

---

## 📌 Features
- **Real-Time Data Acquisition**: Monitors ECG, Heart Rate, Respiration Rate, and Temperature via ESP32.
- **Machine Learning Analysis**: Uses **Random Forest** and **K-Nearest Neighbors (KNN)** algorithms to classify heart attack risk levels (*Normal*, *Mild Risk*, *High Risk*).
- **Interactive IoT Dashboard**: Displays live vital signs, charts, and system status updates.
- **Automated Emergency Alerts**: Sends SMS alerts via GSM with patient location link when critical threshold levels are crossed.

---

## 🛠️ Project Structure
```text
silent-save/
├── hardware/      # ESP32 firmware & sensor scripts
├── ml_model/      # Preprocessing notebooks & model training scripts
├── backend/       # API server, ML inference pipeline, & GSM logic
└── dashboard/     # Interactive IoT frontend dashboard