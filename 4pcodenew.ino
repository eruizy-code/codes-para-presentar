#include <ESP32Servo.h>

// --- Configuración de Pines ---
#define LDR_IZQ 35
#define LDR_DER 34
#define LED_IZQ 25
#define LED_DER 26
#define PIN_SERVO 13

// --- Parámetros ---
const float R_FIJA = 10000.0;
const float ADC_MAX = 4095.0;
const float K_SENSIBILIDAD = 2.0;   // Velocidad de ajuste del servo
const float ZONA_MUERTA = 0.02;     // Evita vibraciones

Servo miServo;
float anguloServo = 90.0;

void setup() {
  Serial.begin(115200);

  pinMode(LDR_IZQ, INPUT);
  pinMode(LDR_DER, INPUT);
  pinMode(LED_IZQ, OUTPUT);
  pinMode(LED_DER, OUTPUT);

  miServo.attach(PIN_SERVO, 500, 2400);
  miServo.write(anguloServo);

  Serial.println("--- RASTREADOR DE LUZ FUNCIONANDO ---");
}

void loop() {

  // 1. Lectura ADC
  int adc_izq = analogRead(LDR_IZQ);
  int adc_der = analogRead(LDR_DER);

  // Evitar división por cero
  float val_izq = (adc_izq <= 0) ? 1.0 : adc_izq;
  float val_der = (adc_der <= 0) ? 1.0 : adc_der;

  // 2. Cálculo de resistencias
  float res_izq = R_FIJA * ((ADC_MAX / val_izq) - 1.0);
  float res_der = R_FIJA * ((ADC_MAX / val_der) - 1.0);

  // 3. DIFERENCIA (sigue la luz)
  float diferencia = (res_izq - res_der) / R_FIJA;

  // 4. Control del servo con zona muerta
  if (abs(diferencia) > ZONA_MUERTA) {
    anguloServo += diferencia * K_SENSIBILIDAD;
  }

  // Limitar ángulo
  anguloServo = constrain(anguloServo, 0, 180);
  miServo.write((int)anguloServo);

  // 5. LEDs indicadores
  int margen = 150;

  if (adc_izq > (adc_der + margen)) {
    digitalWrite(LED_IZQ, HIGH);
    digitalWrite(LED_DER, LOW);
  } 
  else if (adc_der > (adc_izq + margen)) {
    digitalWrite(LED_IZQ, LOW);
    digitalWrite(LED_DER, HIGH);
  } 
  else {
    digitalWrite(LED_IZQ, LOW);
    digitalWrite(LED_DER, LOW);
  }

  // 6. Monitor serial
  Serial.print("LDR Izq (RΩ): ");
  Serial.print(res_izq);
  Serial.print(" | LDR Der (RΩ): ");
  Serial.print(res_der);
  Serial.print(" | Diff: ");
  Serial.print(diferencia);
  Serial.print(" | Servo: ");
  Serial.println((int)anguloServo);

  delay(50);
}
  if (adc_izq > (adc_der + margen)) {
    // Luz concentrada a la IZQUIERDA
    digitalWrite(LED_IZQ, HIGH);
    digitalWrite(LED_DER, LOW);
  } 
  else if (adc_der > (adc_izq + margen)) {
    // Luz concentrada a la DERECHA
    digitalWrite(LED_IZQ, LOW);
    digitalWrite(LED_DER, HIGH);
  } 
  else {
    // Luz equilibrada: Ambos apagados (o podrías prender ambos si prefieres)
    digitalWrite(LED_IZQ, LOW);
    digitalWrite(LED_DER, LOW);
  }

  // 4. Mostrar información en Monitor Serial
  Serial.print("Res_Izq: ");
  Serial.print(res_izq);
  Serial.print(" Ohm | ");
  
  Serial.print("Res_Der: ");
  Serial.print(res_der);
  Serial.print(" Ohm | ");

  // Identificar posición para el usuario
  if (digitalRead(LED_IZQ)) Serial.println("-> FOCO: IZQUIERDA");
  else if (digitalRead(LED_DER)) Serial.println("-> FOCO: DERECHA");
  else Serial.println("-> FOCO: CENTRO / EQUILIBRADO");

  delay(20); // Muestreo cada 250ms
}