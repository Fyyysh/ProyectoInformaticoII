import express from "express";
import mysql from "mysql2";
import cors from "cors";

const app = express();
const PORT = 3000;

app.use(cors());
app.use(express.json());

const db = mysql.createConnection({
  host: "localhost",
  user: "alumno",
  password: "alumnoipm",
  database: "basquetArcade"
});

// Endpoint para registrar jugador + intento
app.post("/jugador", (req, res) => {
  const { nombre } = req.body;

  if (!nombre) {
    return res.status(400).json({ error: "El nombre es requerido" });
  }

  // 1. Verificar si existe el jugador
  const sqlCheck = "SELECT * FROM Jugador WHERE nombre = ?";
  db.query(sqlCheck, [nombre], (err, result) => {
    if (err) return res.status(500).json({ error: err });

    if (result.length > 0) {
      const jugador = result[0];
      // 2. Insertar intento para jugador existente
      insertarIntento(jugador.id_jugador, res, jugador.nombre);
    } else {
      // 3. Crear jugador y luego insertar intento
      const sqlInsertJugador = "INSERT INTO Jugador (nombre) VALUES (?)";
      db.query(sqlInsertJugador, [nombre], (err, insertResult) => {
        if (err) return res.status(500).json({ error: err });

        const nuevoJugadorId = insertResult.insertId;
        insertarIntento(nuevoJugadorId, res, nombre);
      });
    }
  });
});

// Función auxiliar para insertar intento
function insertarIntento(id_jugador, res, nombre) {
  const sqlInsertIntento =
    "INSERT INTO Intento (id_jugador, puntaje_total) VALUES (?, ?)";

  db.query(sqlInsertIntento, [id_jugador, 0], (err, intentoResult) => {
    if (err) return res.status(500).json({ error: err });

    res.json({
      mensaje: "Jugador registrado y nuevo intento creado",
      jugador: { id_jugador, nombre },
      intento: {
        id_intento: intentoResult.insertId,
        puntaje_total: 0
      }
    });
  });
}





//Endpoint de Buscar por Jugador
app.post("/intentos", (req, res) => {
  const { nombre } = req.body;

  //verifica si pusieron algo
  if (!nombre) {
    return res.status(400).json({ error: "El nombre es requerido" });
  }
  
  // el "[nombre]" es los que hiría en "?".
  const sqlJugador = "SELECT id_jugador FROM Jugador WHERE nombre = ?";
  db.query(sqlJugador, [nombre], (err, jugadorResult) => {

    if (err) return res.status(500).json({ error: err });              //verifica
    if (jugadorResult.length === 0) {                                  //verifica
      return res.status(404).json({ error: "Jugador no encontrado" }); //verifica
    }
    const id_jugador = jugadorResult[0].id_jugador; //sacamos el id por el nombre

    const sqlIntentos = "SELECT puntaje_total, fecha_hora FROM Intento WHERE id_jugador = ?";
    db.query(sqlIntentos, [id_jugador], (err, intentosResult) => {
      if (err) return res.status(500).json({ error: err });             //verifica

      res.json(intentosResult);
    });
  });
});

app.listen(PORT, () => {
  console.log(`Servidor corriendo en http://localhost:${PORT}`);
});

//////////////////////////////////////
// Endpoint: traer todos los jugadores con sus intentos
app.get("/jugadores", (req, res) => {
  const sql = `
    SELECT j.id_jugador, j.nombre, i.puntaje_total, i.fecha_hora
    FROM Jugador j
    LEFT JOIN Intento i ON j.id_jugador = i.id_jugador
    ORDER BY j.id_jugador, i.puntaje_total DESC
  `;

  db.query(sql, (err, result) => {
    if (err) return res.status(500).json({ error: err });

    // Agrupar intentos por jugador
    const jugadores = {};
    result.forEach(row => {
      if (!jugadores[row.id_jugador]) {
        jugadores[row.id_jugador] = {
          id_jugador: row.id_jugador,
          nombre: row.nombre,
          intentos: []
        };
      }
      if (row.puntaje_total !== null) {
        jugadores[row.id_jugador].intentos.push({
          puntaje_total: row.puntaje_total,
          fecha_hora: row.fecha_hora
        });
      }
    });

    res.json(Object.values(jugadores));
  });
});
