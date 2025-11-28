from flask import Flask, jsonify, send_from_directory
import serial
import threading
import time
import json

app = Flask(__name__, static_folder='static')

SERIAL_PORT = 'COM3'  # Cambiar según corresponda
BAUD_RATE = 9600

ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)

latest_scores = []
lock = threading.Lock()

def serial_listener():
    buffer = ''
    while True:
        if ser.in_waiting:
            data = ser.read(ser.in_waiting).decode(errors='ignore')
            buffer += data
            # Intentar extraer JSON entre [ y ] completos
            start = buffer.find('[')
            end = buffer.find(']', start)
            if start != -1 and end != -1:
                json_str = buffer[start:end+1]
                buffer = buffer[end+1:]
                try:
                    scores = json.loads(json_str)
                    with lock:
                        global latest_scores
                        latest_scores = scores
                    print("Lista de puntuaciones actualizada desde Arduino.")
                except json.JSONDecodeError:
                    pass
        time.sleep(0.1)

@app.route('/')
def index():
    return send_from_directory(app.static_folder, 'index.html')

@app.route('/scores')
def get_scores():
    with lock:
        return jsonify(latest_scores)

if __name__ == '__main__':
    listener_thread = threading.Thread(target=serial_listener, daemon=True)
    listener_thread.start()
    app.run(debug=True)
