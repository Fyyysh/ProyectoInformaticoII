#include "LedControl.h"

// variables para codigo
int contador = 0;

int segundos; // milis
int gametime;
int gametimeold;
 
bool objetoDetectado = false; // infrarrojo

bool juegoActivo = false;
unsigned long inicioJuego = 0;

// variables para componentes
LedControl lc=LedControl(6,4,5,4);	// 8x8
//DIN, CS, CLK, NUM

int sensorPin = 2; // infrarrojo
int pinBoton = 7; // boton



void setup() {
  lc.shutdown(0,false);			// enciende la matriz
  lc.setIntensity(0,4);			// establece brillo
  lc.clearDisplay(0);			// blanquea matriz

  lc.shutdown(1,false);			// enciende la matriz
  lc.setIntensity(1,4);			// establece brillo
  lc.clearDisplay(1);			// blanquea matriz

  lc.shutdown(2,false);			// enciende la matriz
  lc.setIntensity(2,4);			// establece brillo
  lc.clearDisplay(2);			// blanquea matriz

  lc.shutdown(3,false);			// enciende la matriz
  lc.setIntensity(3,4);			// establece brillo
  lc.clearDisplay(3);			// blanquea matriz

  pinMode(sensorPin, INPUT);
  pinMode(pinBoton, INPUT_PULLUP); // Botón conectado entre pin 7 y GND

  Serial.begin(9600);
}

void loop() {
  if (!juegoActivo) {
    // Espera a que se presione el botón para comenzar el juego
    if (digitalRead(pinBoton) == LOW) {
      if (digitalRead(pinBoton) == LOW) {
        juegoActivo = true;
        inicioJuego = millis();    // Marca el inicio del juego
        gametimeold = -1;          // Reinicia la variable de comparación de tiempo
        contador = 0;              // Reinicia puntaje
        ClearAll();                // Limpia pantalla
      }
    }
  } else {
    unsigned long segundos = (millis() - inicioJuego) / 1000;
    gametime = 60 - segundos;

    if (gametime > 0) {
      if (gametime != gametimeold) {
        ClearAll();
        Num(gametime, 0); // Muestra tiempo restante
        Num(contador, 2); // Muestra puntos
        Lines();
        gametimeold = gametime;
      }
      DetectarPelota(); // Tu función personalizada
      delay(25); // Anti-ruido
    } else {
      juegoActivo = false;
      Serial.println(contador); // termina el juego y muestra el puntaje por serial para que el python lo copie en el server
    }
  }
}

void DetectarPelota(){
  int estadoSensor = digitalRead(sensorPin);
  if (estadoSensor == LOW && !objetoDetectado) {
    contador++;
    Serial.print("Objeto detectado. Total: ");
    Serial.println(contador);
    objetoDetectado = true;
  }
  if (estadoSensor == HIGH && objetoDetectado) {
    objetoDetectado = false;
  }
}


void ClearAll(){
  lc.clearDisplay(0);
  lc.clearDisplay(1);
  lc.clearDisplay(2);
  lc.clearDisplay(3);
}

void Lines(){
  lc.setLed(1, 0, 0, true);
  lc.setLed(1, 1, 0, true);
  lc.setLed(1, 2, 0, true);
  lc.setLed(1, 3, 0, true);
  lc.setLed(1, 4, 0, true);
  lc.setLed(1, 5, 0, true);
  lc.setLed(1, 6, 0, true);
  lc.setLed(1, 7, 0, true);

  lc.setLed(2, 0, 7, true);
  lc.setLed(2, 1, 7, true);
  lc.setLed(2, 2, 7, true);
  lc.setLed(2, 3, 7, true);
  lc.setLed(2, 4, 7, true);
  lc.setLed(2, 5, 7, true);
  lc.setLed(2, 6, 7, true);
  lc.setLed(2, 7, 7, true);
}

//Mostrar numeros en el coso. (DE 0 A 99 MAXIMO ABSOLUTO)
void Num(int n, int y){

  if(n > 9){
    int decenas = n/10;
    int unidades = n - (decenas*10);

    Num(decenas, y);
    Num(unidades, y+1);

  }else{
    int x = 0;

    if(y == 3){
        x = 0;
    }else if(y == 2){
        x = 1;
    }else if(y == 1){
        x = 2;
    }else if(y == 0){
        x = 3;
    }

    lc.clearDisplay(x);
    switch(n){
      case 0:
        lc.setLed(x, 0, 3, true);
        lc.setLed(x, 0, 4, true);

        lc.setLed(x, 1, 2, true);
        lc.setLed(x, 1, 3, true);
        lc.setLed(x, 1, 4, true);
        lc.setLed(x, 1, 5, true);

        lc.setLed(x, 2, 2, true);
        lc.setLed(x, 2, 4, true);
        lc.setLed(x, 2, 5, true);

        lc.setLed(x, 3, 2, true);
        lc.setLed(x, 3, 4, true);
        lc.setLed(x, 3, 5, true);

        lc.setLed(x, 4, 2, true);
        lc.setLed(x, 4, 4, true);
        lc.setLed(x, 4, 5, true);

        lc.setLed(x, 5, 2, true);
        lc.setLed(x, 5, 4, true);
        lc.setLed(x, 5, 5, true);

        lc.setLed(x, 6, 2, true);
        lc.setLed(x, 6, 3, true);
        lc.setLed(x, 6, 4, true);
        lc.setLed(x, 6, 5, true);

        lc.setLed(x, 7, 3, true);
        lc.setLed(x, 7, 4, true);
        break;

      case 1:
        lc.setLed(x, 0, 2, true);
        lc.setLed(x, 0, 3, true);
        lc.setLed(x, 0, 4, true);
        lc.setLed(x, 0, 5, true);

        lc.setLed(x, 1, 2, true);
        lc.setLed(x, 1, 3, true);
        lc.setLed(x, 1, 4, true);
        lc.setLed(x, 1, 5, true);

        lc.setLed(x, 2, 3, true);
        lc.setLed(x, 2, 4, true);

        lc.setLed(x, 3, 3, true);
        lc.setLed(x, 3, 4, true);

        lc.setLed(x, 4, 3, true);
        lc.setLed(x, 4, 4, true);

        lc.setLed(x, 5, 3, true);
        lc.setLed(x, 5, 4, true);
        lc.setLed(x, 5, 5, true);
        
        lc.setLed(x, 6, 3, true);
        lc.setLed(x, 6, 4, true);
        lc.setLed(x, 6, 5, true);

        lc.setLed(x, 7, 3, true);
        lc.setLed(x, 7, 4, true);
        break;
      
      case 2:
        lc.setLed(x, 0, 2, true);
        lc.setLed(x, 0, 3, true);
        lc.setLed(x, 0, 4, true);
        lc.setLed(x, 0, 5, true);

        lc.setLed(x, 1, 2, true);
        lc.setLed(x, 1, 3, true);
        lc.setLed(x, 1, 4, true);
        lc.setLed(x, 1, 5, true);

        lc.setLed(x, 2, 4, true);
        lc.setLed(x, 2, 5, true);

        lc.setLed(x, 3, 3, true);
        lc.setLed(x, 3, 4, true);

        lc.setLed(x, 4, 2, true);
        lc.setLed(x, 4, 3, true);

        lc.setLed(x, 5, 2, true);
        lc.setLed(x, 5, 3, true);
        lc.setLed(x, 5, 5, true);
        
        lc.setLed(x, 6, 2, true);
        lc.setLed(x, 6, 3, true);
        lc.setLed(x, 6, 4, true);
        lc.setLed(x, 6, 5, true);

        lc.setLed(x, 7, 3, true);
        lc.setLed(x, 7, 4, true);
        break;

      case 3:
        lc.setLed(x, 0, 3, true);
        lc.setLed(x, 0, 4, true);

        lc.setLed(x, 1, 2, true);
        lc.setLed(x, 1, 3, true);
        lc.setLed(x, 1, 4, true);
        lc.setLed(x, 1, 5, true);

        lc.setLed(x, 2, 2, true);
        lc.setLed(x, 2, 3, true);

        lc.setLed(x, 3, 3, true);
        lc.setLed(x, 3, 4, true);

        lc.setLed(x, 4, 2, true);
        lc.setLed(x, 4, 3, true);

        lc.setLed(x, 5, 2, true);
        lc.setLed(x, 5, 3, true);
        lc.setLed(x, 5, 5, true);
        
        lc.setLed(x, 6, 2, true);
        lc.setLed(x, 6, 3, true);
        lc.setLed(x, 6, 4, true);
        lc.setLed(x, 6, 5, true);

        lc.setLed(x, 7, 3, true);
        lc.setLed(x, 7, 4, true);
        break;

      case 4:
        lc.setLed(x, 0, 2, true);
        lc.setLed(x, 0, 3, true);

        lc.setLed(x, 1, 2, true);
        lc.setLed(x, 1, 3, true);

        lc.setLed(x, 2, 2, true);
        lc.setLed(x, 2, 3, true);

        lc.setLed(x, 3, 2, true);
        lc.setLed(x, 3, 3, true);
        lc.setLed(x, 3, 4, true);
        lc.setLed(x, 3, 5, true);

        lc.setLed(x, 4, 2, true);
        lc.setLed(x, 4, 3, true);
        lc.setLed(x, 4, 4, true);
        lc.setLed(x, 4, 5, true);

        lc.setLed(x, 5, 2, true);
        lc.setLed(x, 5, 3, true);
        lc.setLed(x, 5, 5, true);
        
        lc.setLed(x, 6, 2, true);
        lc.setLed(x, 6, 3, true);
        lc.setLed(x, 6, 4, true);

        lc.setLed(x, 7, 2, true);
        lc.setLed(x, 7, 3, true);
        // lc.setLed(x, 7, 5, true);
        break;
        
      case 5:
        // lc.setLed(x, 0, 2, true);
        lc.setLed(x, 0, 3, true);
        lc.setLed(x, 0, 4, true);
        // lc.setLed(x, 0, 5, true);

        lc.setLed(x, 1, 2, true);
        lc.setLed(x, 1, 3, true);
        lc.setLed(x, 1, 4, true);
        lc.setLed(x, 1, 5, true);

        lc.setLed(x, 2, 2, true);
        lc.setLed(x, 2, 3, true);

        lc.setLed(x, 3, 2, true);
        lc.setLed(x, 3, 3, true);
        lc.setLed(x, 3, 4, true);
        lc.setLed(x, 3, 5, true);

        lc.setLed(x, 4, 4, true);
        lc.setLed(x, 4, 5, true);

        lc.setLed(x, 5, 4, true);
        lc.setLed(x, 5, 5, true);
        
        lc.setLed(x, 6, 2, true);
        lc.setLed(x, 6, 3, true);
        lc.setLed(x, 6, 4, true);
        lc.setLed(x, 6, 5, true);

        // lc.setLed(x, 7, 2, true);
        lc.setLed(x, 7, 3, true);
        lc.setLed(x, 7, 4, true);
        // lc.setLed(x, 7, 5, true);
        break;

      case 6:
        // lc.setLed(x, 0, 2, true);
        lc.setLed(x, 0, 3, true);
        lc.setLed(x, 0, 4, true);
        // lc.setLed(x, 0, 5, true);

        lc.setLed(x, 1, 2, true);
        lc.setLed(x, 1, 3, true);
        lc.setLed(x, 1, 4, true);
        lc.setLed(x, 1, 5, true);


        lc.setLed(x, 2, 2, true);
        // lc.setLed(x, 2, 3, true);
        lc.setLed(x, 2, 4, true);
        lc.setLed(x, 2, 5, true);

        lc.setLed(x, 3, 2, true);
        lc.setLed(x, 3, 3, true);
        lc.setLed(x, 3, 4, true);
        lc.setLed(x, 3, 5, true);

        lc.setLed(x, 4, 4, true);
        lc.setLed(x, 4, 5, true);

        lc.setLed(x, 5, 4, true);
        lc.setLed(x, 5, 5, true);
        
        lc.setLed(x, 6, 2, true);
        lc.setLed(x, 6, 3, true);
        lc.setLed(x, 6, 4, true);
        lc.setLed(x, 6, 5, true);

        // lc.setLed(x, 7, 2, true);
        lc.setLed(x, 7, 3, true);
        lc.setLed(x, 7, 4, true);
        // lc.setLed(x, 7, 5, true);
        break;
      
      case 7:
        lc.setLed(x, 0, 3, true);
        lc.setLed(x, 0, 4, true);

        lc.setLed(x, 1, 3, true);
        lc.setLed(x, 1, 4, true);

        lc.setLed(x, 2, 3, true);
        lc.setLed(x, 2, 4, true);

        lc.setLed(x, 3, 3, true);
        lc.setLed(x, 3, 4, true);

        lc.setLed(x, 4, 2, true);
        lc.setLed(x, 4, 3, true);

        lc.setLed(x, 5, 2, true);
        lc.setLed(x, 5, 3, true);
        lc.setLed(x, 5, 5, true);
        
        lc.setLed(x, 6, 2, true);
        lc.setLed(x, 6, 3, true);
        lc.setLed(x, 6, 4, true);
        lc.setLed(x, 6, 5, true);

        lc.setLed(x, 7, 2, true);
        lc.setLed(x, 7, 3, true);
        lc.setLed(x, 7, 4, true);
        lc.setLed(x, 7, 5, true);
        break;

      case 8:
        lc.setLed(x, 0, 3, true);
        lc.setLed(x, 0, 4, true);

        lc.setLed(x, 1, 2, true);
        lc.setLed(x, 1, 3, true);
        lc.setLed(x, 1, 4, true);
        lc.setLed(x, 1, 5, true);

        lc.setLed(x, 2, 2, true);
        lc.setLed(x, 2, 4, true);
        lc.setLed(x, 2, 5, true);

        lc.setLed(x, 3, 3, true);
        lc.setLed(x, 3, 4, true);

        lc.setLed(x, 4, 2, true);
        lc.setLed(x, 4, 4, true);
        lc.setLed(x, 4, 5, true);

        lc.setLed(x, 5, 2, true);
        lc.setLed(x, 5, 4, true);
        lc.setLed(x, 5, 5, true);
        
        lc.setLed(x, 6, 2, true);
        lc.setLed(x, 6, 3, true);
        lc.setLed(x, 6, 4, true);
        lc.setLed(x, 6, 5, true);

        lc.setLed(x, 7, 3, true);
        lc.setLed(x, 7, 4, true);
        break;

      case 9:
        lc.setLed(x, 0, 3, true);
        lc.setLed(x, 0, 4, true);

        lc.setLed(x, 1, 2, true);
        lc.setLed(x, 1, 3, true);
        lc.setLed(x, 1, 4, true);
        lc.setLed(x, 1, 5, true);

        lc.setLed(x, 2, 2, true);
        lc.setLed(x, 2, 3, true);

        lc.setLed(x, 3, 2, true);
        lc.setLed(x, 3, 3, true);
        lc.setLed(x, 3, 4, true);

        lc.setLed(x, 4, 2, true);
        lc.setLed(x, 4, 4, true);
        
        lc.setLed(x, 4, 5, true);

        lc.setLed(x, 5, 2, true);
        lc.setLed(x, 5, 4, true);
        lc.setLed(x, 5, 5, true);
        
        lc.setLed(x, 6, 2, true);
        lc.setLed(x, 6, 3, true);
        lc.setLed(x, 6, 4, true);
        lc.setLed(x, 6, 5, true);

        lc.setLed(x, 7, 3, true);
        lc.setLed(x, 7, 4, true);
        break;
    }
  }
}
