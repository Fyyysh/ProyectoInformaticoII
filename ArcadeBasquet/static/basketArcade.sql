drop database basquetArcade;

create database basquetArcade;
use basquetArcade;
CREATE TABLE Jugador (
    id_jugador INT AUTO_INCREMENT PRIMARY KEY,
    nombre VARCHAR(50) NOT NULL
);
CREATE TABLE Intento (
    id_intento INT AUTO_INCREMENT PRIMARY KEY,
    id_jugador INT NOT NULL,
    puntaje_total INT,
    fecha_hora DATETIME DEFAULT CURRENT_TIMESTAMP, -- para saber cuándo fue
    FOREIGN KEY (id_jugador) REFERENCES Jugador(id_jugador)
);

select * from Jugador;
select * from Intento;
select * from Jugador join Intento on Jugador.id_jugador = Intento.id_jugador;

delete from Jugador;
delete from Intento;

TRUNCATE TABLE Intento;
TRUNCATE TABLE Jugador;


-- puntaje total de un id jugador
SELECT puntaje_total, fecha_hora FROM Intento WHERE id_jugador = ?;  -- ID DETERMINADO
-- TOP 10 JUGADORES
SELECT j.nombre, i.puntaje_total, i.fecha_hora FROM Intento i JOIN Jugador j ON i.id_jugador = j.id_jugador ORDER BY i.puntaje_total DESC limit 10;
-- Mejor intento por jugador
SELECT j.nombre, MAX(i.puntaje_total) AS mejor_puntaje FROM Intento i JOIN Jugador j ON i.id_jugador = j.id_jugador GROUP BY j.id_jugador, j.nombre ORDER BY mejor_puntaje DESC;
 
 
 -- inserts
 -- Insertar 50 jugadores con nombres realistas
INSERT INTO Jugador (nombre) VALUES
('Martín Gómez'), ('Lucía Fernández'), ('Santiago López'), ('Valentina Pérez'), ('Diego Rodríguez'),
('Camila González'), ('Matías Sánchez'), ('Julieta Ramírez'), ('Tomás Torres'), ('Mía Díaz'),
('Federico Moreno'), ('Sofía Herrera'), ('Bruno Castro'), ('Isabella Vargas'), ('Nicolás Flores'),
('Emma Rojas'), ('Agustín Ortega'), ('Victoria Molina'), ('Benjamín Soto'), ('Martina Cabrera'),
('Lucas Jiménez'), ('Renata Silva'), ('Thiago Reyes'), ('Emilia Paredes'), ('Julián Herrera'),
('Catalina Fuentes'), ('Santino Bravo'), ('Antonella Acosta'), ('Enzo Campos'), ('Francesca Delgado'),
('Alan Espinoza'), ('Luna Peña'), ('Maximiliano Navarro'), ('Camila Aguirre'), ('Leandro Ríos'),
('Mara Figueroa'), ('Ezequiel Robles'), ('Florencia Medina'), ('Matías Cárdenas'), ('Valeria León'),
('Hugo Serrano'), ('Luciana Duarte'), ('Bruno Valenzuela'), ('Alma Ponce'), ('Santino Silva'),
('Renata Castro'), ('Thiago Herrera'), ('Julieta Vargas'), ('Agustín Moreno'), ('Emma López');

-- Insertar intentos
-- Jugador1 con 10 intentos
INSERT INTO Intento (id_jugador, puntaje_total) VALUES
(1, 10),(1, 15),(1, 12),(1, 18),(1, 20),(1, 17),(1, 14),(1, 13),(1, 16),(1, 19);

-- Jugadores 2 a 50 con al menos 3 intentos
INSERT INTO Intento (id_jugador, puntaje_total) VALUES
(2, 8),(2, 12),(2, 9),
(3, 7),(3, 11),(3, 10),
(4, 9),(4, 14),(4, 12),
(5, 6),(5, 8),(5, 7),
(6, 13),(6, 15),(6, 12),
(7, 10),(7, 11),(7, 9),
(8, 12),(8, 14),(8, 13),
(9, 8),(9, 9),(9, 10),
(10, 11),(10, 13),(10, 12),
(11, 14),(11, 15),(11, 13),
(12, 9),(12, 10),(12, 12),
(13, 7),(13, 8),(13, 9),
(14, 10),(14, 12),(14, 11),
(15, 13),(15, 14),(15, 12),
(16, 8),(16, 9),(16, 7),
(17, 12),(17, 15),(17, 13),
(18, 10),(18, 11),(18, 9),
(19, 14),(19, 16),(19, 13),
(20, 9),(20, 10),(20, 11),
(21, 8),(21, 9),(21, 10),
(22, 13),(22, 12),(22, 14),
(23, 11),(23, 12),(23, 10),
(24, 9),(24, 10),(24, 11),
(25, 12),(25, 13),(25, 14),
(26, 7),(26, 8),(26, 9),
(27, 10),(27, 11),(27, 12),
(28, 13),(28, 14),(28, 15),
(29, 9),(29, 10),(29, 11),
(30, 8),(30, 9),(30, 10),
(31, 12),(31, 13),(31, 11),
(32, 10),(32, 11),(32, 12),
(33, 14),(33, 15),(33, 13),
(34, 9),(34, 10),(34, 11),
(35, 12),(35, 13),(35, 14),
(36, 8),(36, 9),(36, 10),
(37, 11),(37, 12),(37, 10),
(38, 9),(38, 10),(38, 11),
(39, 12),(39, 13),(39, 14),
(40, 10),(40, 11),(40, 9),
(41, 13),(41, 14),(41, 12),
(42, 9),(42, 10),(42, 11),
(43, 12),(43, 13),(43, 14),
(44, 8),(44, 9),(44, 10),
(45, 11),(45, 12),(45, 13),
(46, 10),(46, 11),(46, 12),
(47, 9),(47, 10),(47, 11),
(48, 12),(48, 13),(48, 14),
(49, 10),(49, 11),(49, 12),
(50, 9),(50, 10),(50, 11);
