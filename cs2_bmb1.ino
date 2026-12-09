#include <LiquidCrystal.h>
#include <Keypad.h>

/*
He de añadir la forma de hacer que al mantener el boton 5 segundos se desactive la bomba y salga un mensaje de victoria de CT
ademas de una barra de desactivando, todo esto sonando los pitidos igual.
*/

LiquidCrystal lcd(A1, A0, 5, 4, 3, 2); // Creas una variable tipo LiquidCrystal 
                                       // y le das el valor de los pines correspondientes.

const String CODIGO = "7355608";
String CODIGO_INGRESADO = "";

// Teclado
const byte FILAS = 4; // Byte(dato entero pequeño [0-255])
const byte COLUMNAS = 4;

char teclas[FILAS][COLUMNAS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte pinesFILAS[FILAS] = {6, 7, 8, 9};
byte pinesCOLUMNAS[COLUMNAS] = {10, 11, 12, 13};

Keypad teclado = Keypad(makeKeymap(teclas), pinesFILAS, pinesCOLUMNAS, FILAS, COLUMNAS); 
// Creas un objeto de tipo Keypad llamado teclado, makeKeymap recibe la matriz de teclas para 
// saber que vale cada boton, recive los pines que usa las columnas y filas pasandole los arrays 
// donde són almacenados. Y por ultimo le pasas el numero de filas y columnas de el teclado.

//Led y pitido
const int LED_ROJO = A2 ;
const int PIEZO = A3 ;

// Boton
const int BOTON = A4 ;

unsigned long tiempoUltimoPitido = 0;
unsigned long tiempoInicioDesactivacion = 0;
unsigned long tiempoInicioFaseFinal = 0;

void setup() {
  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("INTRODUCE CLAVE:");
  lcd.setCursor(0, 1);

  pinMode(LED_ROJO, OUTPUT);
  pinMode(PIEZO, OUTPUT);
  pinMode(BOTON, INPUT_PULLUP);
}

void loop() {
  char teclaPulsada = teclado.getKey(); // Si teclaPulsada es diferente a 'No hay tecla'...

  if (teclaPulsada != NO_KEY) {
    if (teclaPulsada == '*') {
      if (CODIGO_INGRESADO.length() > 0) {
        CODIGO_INGRESADO.remove(CODIGO_INGRESADO.length() - 1);
        int pos = CODIGO_INGRESADO.length();
        lcd.setCursor(pos, 1);
        lcd.print(" ");
        lcd.setCursor(pos, 1);
      }
    } else if (teclaPulsada == '#') {
      if (CODIGO_INGRESADO == CODIGO) {
        lcd.setCursor(0, 1);
        lcd.print("                ");
        lcd.setCursor(0, 1);
        lcd.print("CODIGO CORRECTO ");
        delay(1000); //Se queda el mensaje de confirmación 1 segundos.

        //---------------------------------------------- Código de cuenta atras ------------------------------------------------------
        bool bombaDesactivada = false;
        bool desactivando = false;
        bool faseFinal = false;
        bool bombaBoom = false;
        int ultimaCol = -1;

        tiempoUltimoPitido = millis();
        int intervalo = 1000; // Empieza en 1 segundo (ms)

        while(bombaDesactivada == false && bombaBoom == false){ //Mientras no este desactivada o explotada ...
          if (faseFinal == false){ // Si no esta en la fase final
            if (millis() - tiempoUltimoPitido >= intervalo){ //Si el tiempo actual menos en ultimo pitido es mayor o igual al intervalo
              tone(PIEZO, 4000, 50);
              digitalWrite(LED_ROJO, HIGH); // Enciende led, resetea el ultimoPitido al tiempo actual
              tiempoUltimoPitido = millis();
              intervalo = intervalo*0.93; // Reduce el intervalo
            }
            if (millis() - tiempoUltimoPitido >= 50){
              digitalWrite(LED_ROJO, LOW);
            } //Si han pasado mas de 50ms desactiva el LED

            if (intervalo <= 80){
              faseFinal = true;
              tiempoInicioFaseFinal = millis();
              digitalWrite(LED_ROJO, HIGH);
              tone(PIEZO, 4000, 3000);
            }
          }else { //Aqui es el tiempo final
            if (millis() - tiempoInicioFaseFinal >= 3000){
              bombaBoom = true;
            }
          }

          if (digitalRead(BOTON) == LOW){ // Si se detecta el boton pulsao
            if (desactivando == false){ // Si no se esta desactivando, es la primera vez
              desactivando = true;
              tiempoInicioDesactivacion = millis();
              ultimaCol = -1;
              lcd.clear();
              lcd.setCursor(0, 0);
              lcd.print("DESACTIVANDO ...");
            }
            
            unsigned long tiempoPulsado = millis() - tiempoInicioDesactivacion;
            int colActual = (tiempoPulsado * 16UL) / 5000UL;
            if (colActual > 15){
              colActual = 15;
            }
            while (ultimaCol < colActual){
              ultimaCol++;
              lcd.setCursor(ultimaCol, 1);
              lcd.print("#");
            }
            if (tiempoPulsado >= 5000){
              bombaDesactivada = true;
            }
          } else {
            if (desactivando == true){
              desactivando = false;
              ultimaCol = -1;
              lcd.clear();
            }
          }
        }

        // Cortamos cualquier sonido o LED que quedara activo
        noTone(PIEZO);
        digitalWrite(LED_ROJO, LOW);

        // 1. Escribimos el mensaje correspondiente según quién ganó
        lcd.clear();
        if (bombaDesactivada == true) {
          lcd.setCursor(0, 0);
          lcd.print("---DESACTIVADA--");
          lcd.setCursor(0, 1);
          lcd.print("----CT WIN!!----");
        } else {
          lcd.setCursor(0, 0);
          lcd.print("------BOOM------");
          lcd.setCursor(0, 1);
          lcd.print("-TERRORIST WIN!-");
        }

        // 2. Un único bucle for hace el parpadeo para ambos casos
        for (int i = 0; i < 5; i++) {
          lcd.display();
          if (bombaDesactivada == false) {
            digitalWrite(LED_ROJO, HIGH); // El LED rojo solo parpadea si explota
          }
          delay(250);
          lcd.noDisplay();
          digitalWrite(LED_ROJO, LOW);
          delay(150);
        }
        lcd.display(); // Volvemos a encender la pantalla al terminar
        delay(1000);
        // --------------------------------------------------------------------------------------------------------------------

      } else {
        lcd.setCursor(0, 1);
        lcd.print("                ");
        lcd.setCursor(0, 1);
        lcd.print("ERROR           ");
        digitalWrite(LED_ROJO, HIGH);
        tone(PIEZO, 4000, 125);
        delay(1000); //Se queda el mensaje de confirmación 1 segundos.
      }
      digitalWrite(LED_ROJO, LOW);
      CODIGO_INGRESADO = "";
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("INTRODUCE CLAVE:");
      lcd.setCursor(0, 1);

    }else if (teclaPulsada >= '0' && teclaPulsada <= '9'){
      if (CODIGO_INGRESADO.length() < 7 ){
        CODIGO_INGRESADO += teclaPulsada;
        lcd.print(teclaPulsada);
      }
    }
  }
}
