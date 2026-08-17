#include "LedControl.h"

// Pines para la matriz de LEDs MAX7219
const int pinDIN = 12; // Pin DIN (Data In)
const int pinCS = 11;  // Pin CS (Chip Select/Load)
const int pinCLK = 10; // Pin CLK (Clock)

// Creamos un objeto LedControl para la matriz (1 matriz)
LedControl lc = LedControl(pinDIN, pinCLK, pinCS, 1);

// Pin analógico para el sensor de humedad del suelo
const int sensorHumedadPin = A7;

// Variables para el sensor de humedad
int valorSensorHumedad = 0; // Valor crudo del sensor (0-1023)
int porcentajeHumedad = 0;  // Porcentaje de humedad (0-100%)

void setup() {
  // Inicialización de la matriz de LEDs
  lc.shutdown(0, false);     // Enciende la matriz
  lc.setIntensity(0, 8);     // Establece el brillo (0-15)
  lc.clearDisplay(0);        // Limpia la pantalla
  
  Serial.begin(9600);

}

void loop() {
  // --- LECTURA DEL SENSOR DE HUMEDAD ---
  valorSensorHumedad = analogRead(sensorHumedadPin);

  porcentajeHumedad = map(valorSensorHumedad, 1023, 0, 0, 100);
 
  porcentajeHumedad = constrain(porcentajeHumedad, 0, 100); // Aseguramos que esté entre 0 y 100

 
  // --- MOSTRAR CARA SEGÚN LA HUMEDAD ---
  lc.clearDisplay(0); // Limpiamos la matriz antes de dibujar una nueva cara

  if (porcentajeHumedad >= 40) {
    dibujarCaraFeliz(); // Muy húmedo: Cara feliz
  } else if (porcentajeHumedad >= 20 && porcentajeHumedad < 40) {
    dibujarCaraNeutra(); // Humedad media: Cara neutra
  } else {
    dibujarCaraTriste(); // Seco: Cara triste
  }

 
  delay(1000); 
}

// --- FUNCIONES PARA DIBUJAR CARAS EN LA MATRIZ ---

// Cara Feliz 
void dibujarCaraFeliz() {
  lc.clearDisplay(0); // Limpiamos la pantalla

  // Ojo izquierdo
  lc.setLed(0, 1, 2, true); // Fila 1, Columna 3
  lc.setLed(0, 2, 2, true); // Fila 2, Columna 3
  lc.setLed(0, 1, 1, true); // Fila 2, Columna 3
  lc.setLed(0, 2, 1, true); // Fila 2, Columna 3
  


  // Ojo derecho 
  lc.setLed(0, 1, 5, true); // Fila 1, Columna 5
  lc.setLed(0, 2, 5, true); // Fila 2, Columna 5
  lc.setLed(0, 1, 6, true); // Fila 1, Columna 5
  lc.setLed(0, 2, 6, true); // Fila 2, Columna 5

  // Sonrisa (ampliada desde tu ejemplo)
  
  
  lc.setLed(0, 5, 2, true); // Fila 4, Columna 2
  lc.setLed(0, 6, 2, true); // Fila 4, Columna 2

  lc.setLed(0, 6, 3, true); // Fila 5, Columna 3
  lc.setLed(0, 6, 4, true); // Fila 5, Columna 4


  lc.setLed(0, 5, 5, true); // Fila 4, Columna 6 (final de la sonrisa)
  lc.setLed(0, 6, 5, true); // Fila 4, Columna 6 (final de la sonrisa)


}

// Función para dibujar una cara feliz con dos líneas en los ojos y sin borde
void dibujarCaraTriste() {
  lc.clearDisplay(0); // Limpiamos la pantalla

  // Ojo izquierdo (tu formato)
  lc.setLed(0, 1, 2, true); // Fila 1, Columna 3
  lc.setLed(0, 2, 2, true); // Fila 2, Columna 3
  lc.setLed(0, 1, 1, true); // Fila 2, Columna 3
  lc.setLed(0, 2, 1, true); // Fila 2, Columna 3


  // Ojo derecho (tu formato)
  lc.setLed(0, 1, 5, true); // Fila 1, Columna 5
  lc.setLed(0, 2, 5, true); // Fila 2, Columna 5
  lc.setLed(0, 1, 6, true); // Fila 1, Columna 5
  lc.setLed(0, 2, 6, true); // Fila 2, Columna 5

///////
  lc.setLed(0, 6, 2, true); // Fila 5, Columna 2
  lc.setLed(0, 5, 2, true); // Fila 5, Columna 2
  

  lc.setLed(0, 5, 3, true); // Fila 4, Columna 3
  lc.setLed(0, 5, 4, true); // Fila 4, Columna 4


 
  lc.setLed(0, 5, 5, true); // Fila 0, Columna 5
  lc.setLed(0, 6, 5, true); // Fila 0, Columna 5



}
// Cara Neutra (ojos y línea recta)
void dibujarCaraNeutra() {
 
 
  // Ojo izquierdo  
  lc.setLed(0, 1, 2, true); // Fila 1, Columna 3
  lc.setLed(0, 2, 2, true); // Fila 2, Columna 3
  lc.setLed(0, 1, 1, true); // Fila 2, Columna 3
  lc.setLed(0, 2, 1, true); // Fila 2, Columna 3


  // Ojo derecho (tu formato)
  lc.setLed(0, 1, 5, true); // Fila 1, Columna 5
  lc.setLed(0, 2, 5, true); // Fila 2, Columna 5
  lc.setLed(0, 1, 6, true); // Fila 1, Columna 5
  lc.setLed(0, 2, 6, true); // Fila 2, Columna 5

  // Boca seria (línea recta)
  lc.setLed(0, 5, 2, true); // Fila 4, Columna 3
  lc.setLed(0, 5, 3, true); // Fila 4, Columna 4
  lc.setLed(0, 5, 4, true); // Fila 4, Columna 5
  lc.setLed(0, 5, 5, true); // Fila 4, Columna 6
  lc.setLed(0, 5, 6, true); // Fila 4, Columna 6
  lc.setLed(0, 4, 1, true); // Fila 4, Columna 2
  lc.setLed(0, 4, 2, true); // Fila 4, Columna 3
  lc.setLed(0, 4, 3, true); // Fila 4, Columna 4
  lc.setLed(0, 4, 4, true); // Fila 4, Columna 5
  lc.setLed(0, 4, 5, true); // Fila 4, Columna 6

}

 