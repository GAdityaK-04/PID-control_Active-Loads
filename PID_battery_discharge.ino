int Re = A0;
int Vbat = A1;
int Base_drive = 6;

float Ts, proportional, derivative;
float err = 0.003; 
float integral = 0;
float prevI = 0;

float I_setpoint;
float I_current;

unsigned long now;
unsigned long lastTime = 0;

float Kp = 12; 
float Ki = 25;
float Kd = 0.3;

void setup() {
  pinMode(Re, INPUT);
  pinMode(Vbat, INPUT);
  pinMode(Base_drive, OUTPUT);
  Serial.begin(115200);
}

void loop() {
  now = millis();

  I_setpoint = 0.003f;

  if ((now - lastTime) >= 20) {
    float V_Re = analogRead(Re) * (5.0f / 1023.0f);
    I_current = V_Re / 1000.0f;

    Ts = (now - lastTime) / 1000.0;
    err = I_setpoint - I_current;

    integral = constrain(integral + (err * Ts), 0.0f, 0.87f / Ki);
    derivative = (prevI - I_current)/Ts;

    prevI = I_current;

    float val = 0.13f + (Kp * err) + (Ki * integral) + (Kd * derivative);
    val = constrain(val, 0.f, 1.0f);
    int pwm_out = (int)(255 * val);
    analogWrite(Base_drive, pwm_out); //re-check point: 'pwm_out' and 'x'
    V_Re = analogRead(Re);
    lastTime = now;

    float V_bat_ADC = analogRead(Vbat);

    float V_bat = V_bat_ADC * (5.0f/1023.0f);

    //Serial.print(V_bat,5); Serial.print(","); Serial.print(pwm_out); Serial.print(","); 
    Serial.println(I_current,5);
  }
}
