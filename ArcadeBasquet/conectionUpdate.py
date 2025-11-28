import serial
import time
import threading
import mysql.connector
from mysql.connector import Error

# Configuración serial
puerto = '/dev/ttyUSB0'
baudrate = 9600

# Configuración MySQL
servername = "127.0.0.1"
database = "basquetArcade"
username = "alumno"
password = "alumnoipm"

corriendo = True

def escuchar_stop():
    global corriendo
    while True:
        comando = input()
        if comando.strip().lower() == "stop":
            corriendo = False
            print("Se recibió 'stop'. Terminando el programa...")
            break

def obtener_ultimo_id_jugador(cursor):
    cursor.execute("select id_jugador from Jugador order by id_jugador desc limit 1")
    resultado = cursor.fetchone()
    if resultado:
        return resultado[0]
    else:
        return None

def actualizar_ultimo_intento(cursor, id_jugador, puntaje):
    # Buscar el último intento del jugador
    cursor.execute(
        "SELECT id_intento FROM Intento WHERE id_jugador = %s ORDER BY fecha_hora DESC LIMIT 1",
        (id_jugador,)
    )
    resultado = cursor.fetchone()
    if resultado:
        id_intento = resultado[0]
        # Actualizar el puntaje del último intento
        sql_update = "UPDATE Intento SET puntaje_total = %s, fecha_hora = CURRENT_TIMESTAMP WHERE id_intento = %s"
        cursor.execute(sql_update, (puntaje, id_intento))
        print(f"Puntaje actualizado para intento ID {id_intento} del jugador ID {id_jugador}")
    else:
        # Si no hay intentos previos, insertar uno nuevo
        sql_insert = "INSERT INTO Intento (id_jugador, puntaje_total) VALUES (%s, %s)"
        cursor.execute(sql_insert, (id_jugador, puntaje))
        print(f"No había intentos previos. Se insertó un nuevo intento para jugador ID {id_jugador}")

try:
    # Conexión a la base de datos
    conexion = mysql.connector.connect(
        host=servername,
        database=database,
        user=username,
        password=password
    )

    if conexion.is_connected():
        print("Conectado a la base de datos MySQL")

    arduino = serial.Serial(puerto, baudrate, timeout=1)
    time.sleep(2)  # Espera a que Arduino reinicie

    print("Conectado al Arduino. Escuchando datos...")

    hilo_input = threading.Thread(target=escuchar_stop)
    hilo_input.daemon = True
    hilo_input.start()

    cursor = conexion.cursor()

    while corriendo:
        linea = arduino.readline().decode('utf-8').strip()
        if linea:
            try:
                puntaje = int(linea)
                print(f"Valor recibido: {puntaje}")

                id_jugador = obtener_ultimo_id_jugador(cursor)
                if id_jugador is None:
                    print("No hay jugadores en la base de datos.")
                    continue

                actualizar_ultimo_intento(cursor, id_jugador, puntaje)
                conexion.commit()
                print(f"Puntaje {puntaje} insertado para jugador ID {id_jugador}")

            except ValueError:
                print(f"Formato no válido recibido: {linea}")

    print("Cerrando conexión...")
    cursor.close()
    conexion.close()
    arduino.close()

except mysql.connector.Error as err:
    print(f"Error en MySQL: {err}")

except serial.SerialException as e:
    print(f"No se pudo abrir el puerto {puerto}: {e}")

except Exception as ex:
    print(f"Error inesperado: {ex}")