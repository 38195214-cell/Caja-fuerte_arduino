// Tarea1, curso 3 de robotica
//Maria Esther Hernandez Ortega
//Este codigo es para la simulacion de una caja fuerte

#include <Keypad.h>
#include <Servo.h>

Servo miServo;

const byte filas =4;
const byte columnas =4;

char Keys [filas][columnas] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte pinFilas[filas] = {11, 10, 9, 8};
byte pinColumnas[columnas] = {A0, A1, A2, A3};

//				matriz, pinFilas, pinColumnas, filas, columnas
Keypad teclado = Keypad(makeKeymap(Keys), pinFilas, pinColumnas, filas, columnas);	//Objeto teclado

char tecla;

const byte R =2;
const byte B = 3;
const byte G =12;

const byte buzzer = 5; 

char clave [8];
char claveCorrecta[8] = "123456#";
byte indice =0;
byte comparador;


void setup()
{
  Serial.begin(9600);
  pinMode(R, OUTPUT);
  pinMode(B, OUTPUT);
  pinMode(G, OUTPUT);
  pinMode(buzzer, OUTPUT);
  miServo.attach(4);
  miServo.write(180);	//caja abierta
}

void loop()
{
  tecla = teclado.getKey();
  
  if(tecla){
    clave[indice] = tecla;
    indice++;
    Serial.println(clave);
  }
  
  if (indice>6){
    indice = 6;
  }
  
  if (tecla =='#'){
    //stricmp = string compare (comparar cadenas)
    comparador = strcmp(clave, claveCorrecta);
    
    if (comparador == 0){
      Serial.println("Clave Correcta");
      digitalWrite(R, LOW);
      digitalWrite(G, LOW);
      digitalWrite(B, HIGH);
      miServo.write(180);// caja abierta
      digitalWrite(buzzer, HIGH);
      delay(500);
      digitalWrite(buzzer, LOW);
      indice =0;
    }
    
    
    else{	//lo mismo que if(comparador > 0){
      Serial.println("clave incorrecta");
      digitalWrite(R, HIGH);
      digitalWrite(G, LOW);
      digitalWrite(B, LOW);
      miServo.write(90);// caja cerrada
      digitalWrite(buzzer, HIGH);
      delay(200);
      digitalWrite(buzzer, LOW);
      delay(200);
      digitalWrite(buzzer, HIGH);
      delay(200);
      digitalWrite(buzzer, LOW);
      digitalWrite(R, HIGH);
      delay(1500);
      
      indice = 0;
      
    }
  
  }
  
}
