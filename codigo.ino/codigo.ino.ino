#include <Wire.h> 

#include <Adafruit_GFX.h> 

#include <Adafruit_SSD1306.h> 

#include <Servo.h> 

  

// OLED 

#define SCREEN_WIDTH 128 

#define SCREEN_HEIGHT 64 

#define OLED_RESET    -1 

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET); 

  

// ENTRADA 

const int trigPin1 = 9; 

const int echoPin1 = 8; 

const int trigPin2 = 10; 

const int echoPin2 = 11; 

const int servoEntradaPin = 7; 

  

// SALIDA 

const int trigPin3 = 4; 

const int echoPin3 = 5; 

const int servoSalidaPin = 6; 

const int ldrPin = A0;  

  

long duration; 

int distance1, distance2, distance3; 

int luzValor; 

  

Servo servoEntrada; 

Servo servoSalida; 

  

int personas = 0; 

bool barreraEntradaAbierta = false; 

bool barreraSalidaAbierta = false; 

  

int medirDistancia(int trigPin, int echoPin){ 

  digitalWrite(trigPin, LOW); 

  delayMicroseconds(2); 

  digitalWrite(trigPin, HIGH); 

  delayMicroseconds(10); 

  digitalWrite(trigPin, LOW); 

  

  duration = pulseIn(echoPin, HIGH); 

  return duration * 0.034 / 2; 

} 

  

void setup() { 

  Serial.begin(9600); 

  

  pinMode(trigPin1, OUTPUT); 

  pinMode(echoPin1, INPUT); 

  pinMode(trigPin2, OUTPUT); 

  pinMode(echoPin2, INPUT); 

  pinMode(trigPin3, OUTPUT); 

  pinMode(echoPin3, INPUT); 

  

  servoEntrada.attach(servoEntradaPin); 

  servoSalida.attach(servoSalidaPin); 

  

  servoEntrada.write(90);  

  servoSalida.write(90);   

  

  // Inicializar OLED 

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {  

    Serial.println(F("No se encontró OLED")); 

    for(;;); 

  } 

  display.clearDisplay(); 

  display.setTextSize(2); 

  display.setTextColor(SSD1306_WHITE); 

  display.setCursor(0,0); 

  display.println("Personas:"); 

  display.setCursor(0,30); 

  display.println(personas); 

  display.display(); 

} 

  

void loop() { 

  distance1 = medirDistancia(trigPin1, echoPin1); 

  distance2 = medirDistancia(trigPin2, echoPin2); 

  distance3 = medirDistancia(trigPin3, echoPin3); 

  luzValor = analogRead(ldrPin); 

  

  // ENTRADA 

  bool sensor1Detecta = (distance1 > 0 && distance1 <= 20); 

  bool sensor2Detecta = (distance2 > 0 && distance2 <= 20); 

  

  if(sensor1Detecta && !barreraEntradaAbierta){ 

    servoEntrada.write(180); 

    barreraEntradaAbierta = true; 

  } 

  

  if(barreraEntradaAbierta && !sensor1Detecta && sensor2Detecta){ 

    servoEntrada.write(90); 

    barreraEntradaAbierta = false; 

    personas++; 

    actualizarOLED(); 

  } 

  

  // SALIDA 

  bool sensorSalidaDetecta = (distance3 > 0 && distance3 <= 20); 

  

  if(sensorSalidaDetecta && !barreraSalidaAbierta){ 

    servoSalida.write(180); 

    barreraSalidaAbierta = true; 

  } 

  

  if(barreraSalidaAbierta && luzValor < 500){ 

    delay(500); 

    servoSalida.write(90); 

    barreraSalidaAbierta = false; 

    if(personas>0) personas--; 

    actualizarOLED(); 

  } 

  

  delay(200); 

} 

  

void actualizarOLED(){ 

  display.clearDisplay(); 

  display.setCursor(0,0); 

  display.println("Personas:"); 

  display.setCursor(0,30); 

  display.println(personas); 

  display.display(); 

} 

 