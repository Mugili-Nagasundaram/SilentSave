import joblib
import pandas as pd

# Load model
MODEL_PATH = 'ml_model/models/best_sensor_model.pkl'

def load_model():
    try:
        return joblib.load(MODEL_PATH)
    except Exception as e:
        print(f"Error loading model: {e}")
        return None

def predict_risk(model, hr, ecg, resp, temp):
    # Match the column order from training: ['HR', 'ECG', 'Resp', 'Temp']
    input_df = pd.DataFrame(
        [[hr, ecg, resp, temp]],
        columns=['HR', 'ECG', 'Resp', 'Temp']
    )
    return model.predict(input_df)[0]