document.addEventListener("DOMContentLoaded", function () {
    const ctx = document.getElementById('vitalsChart');

    if (!ctx) return;

    // Read current vital values dynamically from DOM
    const hr = parseFloat(document.querySelectorAll('.vital-card .value')[0]?.textContent) || 0;
    const resp = parseFloat(document.querySelectorAll('.vital-card .value')[1]?.textContent) || 0;
    const ecg = parseFloat(document.querySelectorAll('.vital-card .value')[2]?.textContent) || 0;
    const temp = parseFloat(document.querySelectorAll('.vital-card .value')[3]?.textContent) || 0;

    new Chart(ctx, {
        type: 'bar',
        data: {
            labels: ['Heart Rate (BPM)', 'Respiration (RPM)', 'ECG (mV)', 'Temperature (°C)'],
            datasets: [{
                label: 'Current Sensor Reading',
                data: [hr, resp, ecg, temp],
                backgroundColor: [
                    'rgba(231, 76, 60, 0.7)',
                    'rgba(52, 152, 219, 0.7)',
                    'rgba(155, 89, 182, 0.7)',
                    'rgba(241, 196, 15, 0.7)'
                ],
                borderColor: [
                    'rgba(231, 76, 60, 1)',
                    'rgba(52, 152, 219, 1)',
                    'rgba(155, 89, 182, 1)',
                    'rgba(241, 196, 15, 1)'
                ],
                borderWidth: 1
            }]
        },
        options: {
            responsive: true,
            scales: {
                y: {
                    beginAtZero: true
                }
            }
        }
    });
});