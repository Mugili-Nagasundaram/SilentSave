from flask import Flask, render_template
import joblib
import pandas as pd
import requests

app = Flask(__name__)

# Load trained model
model = joblib.load('best_sensor_model.pkl')

@app.route('/')
def dashboard():
    try:
        url = 'http://iotbegineer.com/api/sensors'   # your IoT API
        headers = {
            'username': 'iotbegin011',
            'Content-Type': 'application/json'
        }

        response = requests.get(url, headers=headers)
        response_data = response.json()

        if 'data' in response_data and response_data['data']:
            first = response_data['data'][0]

            hr = int(float(first['sensor2']))
            resp = int(float(first['sensor3']))
            ecg = float(first['sensor4'])   # ECG is float
            temp = float(first['sensor1'])

            # Model input
            input_df = pd.DataFrame(
                [[hr, ecg, resp, temp]],
                columns=['HR', 'ECG', 'Resp', 'Temp']
            )

            prediction = model.predict(input_df)[0]

            return render_template(
                'dashboard.html',
                hr=hr,
                resp=resp,
                ecg=ecg,
                temp=temp,
                risk=prediction
            )

    except Exception as e:
        print(e)

    return render_template('dashboard.html', error="No IoT data available")

if __name__ == "__main__":
    app.run(debug=False,port=200)
