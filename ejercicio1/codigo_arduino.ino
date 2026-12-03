// ============================================================
// EJERCICIO 1: Simulacion de Sensores con Clases
// EJERCICIO 2: Control de Leds con Clases
// EJERCICIO 3: Control de tiempo con clase Timer (millis)
// A0 = Temperatura (REAL - LM35)
// A1 = Humedad (SIMULADO)
// A2 = Luz / fotoresistencia (SIMULADO)
// LEDs: 8 (temp), 9 (humedad), 10 (luz)
// Monitor Serie: 'A' = iniciar, 'D' = detener, 'R' = resetear
//Tinkercad tiene monitor serie para enviar las letras 
// ============================================================

// ============================================================
// EJERCICIO 1 - CLASE BASE SENSOR
// ============================================================
class Sensor {
  protected:
    float valor;
    const char* magnitud;
    int pin;

  public:
    Sensor(const char* _magnitud, int _pin = -1) {
      magnitud = _magnitud;
      pin = _pin;
      valor = 0;
    }

    float leerMedicion() { return valor; }

    void generarMedicion() { }

    const char* getMagnitud() { return magnitud; }
    float getValor()          { return valor; }
};

// ---------- SENSOR DE TEMPERATURA ----------
class SensorTemperatura : public Sensor {
  private:
    float minTemp;
    float maxTemp;

  public:
    SensorTemperatura(int _pin, float _min = 10, float _max = 35)
      : Sensor("C", _pin) {
      minTemp = _min;
      maxTemp = _max;
    }

    void generarMedicion() {
      if (pin >= 0) {
        int raw = analogRead(pin);
        valor = (raw * 5.0 / 1024.0) * 100.0;
      } else {
        long minV = (long)(minTemp * 10);
        long maxV = (long)(maxTemp * 10);
        valor = random(minV, maxV) / 10.0;
      }
    }

    bool fueraDeRango() { return (valor < minTemp || valor > maxTemp); }
    float getMax()      { return maxTemp; }
};

// ---------- SENSOR DE HUMEDAD ----------
class SensorHumedad : public Sensor {
  private:
    int umbralSeco;

  public:
    SensorHumedad(int _pin, int _umbral = 700)
      : Sensor("%", _pin) {
      umbralSeco = _umbral;
    }

    void generarMedicion() {
      if (pin >= 0) {
        int raw = analogRead(pin);
        valor = map(raw, 1023, 300, 0, 100);
        valor = constrain((int)valor, 0, 100);
      } else {
        valor = random(20, 90);
      }
    }

    const char* estadoSuelo() {
      if (valor < 30) return "Seco";
      if (valor < 60) return "Humedo";
      return "Muy humedo";
    }

    bool estaSeco() { return valor < 30; }
};

// ---------- SENSOR DE LUZ ----------
class SensorLuz : public Sensor {
  private:
    int luxMax;

  public:
    SensorLuz(int _pin, int _luxMax = 1000)
      : Sensor("lux", _pin) {
      luxMax = _luxMax;
    }

    void generarMedicion() {
      if (pin >= 0) {
        int raw = analogRead(pin);
        valor = map(raw, 0, 1023, 0, luxMax);
      } else {
        valor = random(0, luxMax);
      }
    }

    bool esDeDia() { return valor > (luxMax * 0.3); }
};

// ============================================================
// EJERCICIO 2 - CLASE LED
// ============================================================
class Led {
  private:
    int pin;
    bool estado;
    unsigned long tiempoAnterior;
    bool parpadeando;
    unsigned long intervalo;

  public:
    Led(int _pin) {
      pin = _pin;
      estado = false;
      parpadeando = false;
      tiempoAnterior = 0;
      intervalo = 500;
      pinMode(pin, OUTPUT);
      digitalWrite(pin, LOW);
    }

    void encender() {
      estado = true;
      parpadeando = false;
      digitalWrite(pin, HIGH);
    }

    void apagar() {
      estado = false;
      parpadeando = false;
      digitalWrite(pin, LOW);
    }

    void parpadear(unsigned long _intervalo = 500) {
      intervalo = _intervalo;
      parpadeando = true;
    }

    void actualizar() {
      if (!parpadeando) return;
      unsigned long ahora = millis();
      if (ahora - tiempoAnterior >= intervalo) {
        tiempoAnterior = ahora;
        estado = !estado;
        digitalWrite(pin, estado ? HIGH : LOW);
      }
    }

    void toggle() {
      if (estado) apagar();
      else        encender();
    }

    bool getEstado() { return estado; }
    int  getPin()    { return pin; }
};

// ============================================================
// EJERCICIO 3 - CLASE TIMER (solo millis, sin librerias)
// ============================================================
class Timer {
  private:
    unsigned long inicio;      // millis() cuando arrancó
    unsigned long acumulado;   // tiempo acumulado antes de detener
    bool corriendo;            // true si está contando

  public:
    Timer() {
      inicio = 0;
      acumulado = 0;
      corriendo = false;
    }

    // 'A' -> iniciar
    void iniciar() {
      if (!corriendo) {
        inicio = millis();
        corriendo = true;
      }
    }

    // 'D' -> detener (guarda lo acumulado)
    void detener() {
      if (corriendo) {
        acumulado += (millis() - inicio);
        corriendo = false;
      }
    }

    // 'R' -> resetear a cero
    void resetear() {
      acumulado = 0;
      inicio = millis();
      corriendo = false;
    }

    // Tiempo transcurrido en milisegundos
    unsigned long transcurridoMs() {
      if (corriendo) {
        return acumulado + (millis() - inicio);
      }
      return acumulado;
    }

    // Tiempo transcurrido en segundos (float)
    float transcurridoSeg() {
      return transcurridoMs() / 1000.0;
    }

    bool estaCorriendo() { return corriendo; }
};

// ============================================================
// INSTANCIAS
// ============================================================

// --- Sensores ---
SensorTemperatura temp(A0);   // REAL en A0
SensorHumedad     hum(-1);    // Simulado
SensorLuz         luz(-1);    // Simulado

// --- LEDs ---
Led ledTemp(8);
Led ledHumedad(9);
Led ledLuz(10);

// --- Timer ---
Timer cronometro;

// Variable para el último tiempo impreso en consola
unsigned long ultimoPrintTimer = 0;

// ============================================================
// SETUP
// ============================================================
void setup() {
  Serial.begin(9600);
  randomSeed(analogRead(A5));
  Serial.println("==================================================");
  Serial.println(" EJ1: Sensores | EJ2: LEDs | EJ3: Timer (millis)");
  Serial.println("==================================================");
  Serial.println("Comandos por Monitor Serie:");
  Serial.println("  'A' = Iniciar cronometro");
  Serial.println("  'D' = Detener cronometro");
  Serial.println("  'R' = Resetear cronometro");
  Serial.println("==================================================");
}

// ============================================================
// Leer comando del monitor serie
// ============================================================
void leerComandoSerial() {
  if (Serial.available() > 0) {
    char c = Serial.read();

    // Ignorar saltos de línea y retornos de carro
    if (c == '\n' || c == '\r' || c == ' ') return;

    if (c == 'A' || c == 'a') {
      cronometro.iniciar();
      Serial.println(">> Timer INICIADO");
    } else if (c == 'D' || c == 'd') {
      cronometro.detener();
      Serial.print(">> Timer DETENIDO en ");
      Serial.print(cronometro.transcurridoSeg());
      Serial.println(" s");
    } else if (c == 'R' || c == 'r') {
      cronometro.resetear();
      Serial.println(">> Timer RESETEADO a 0");
    } else {
      Serial.print(">> Comando no reconocido: ");
      Serial.println(c);
    }
  }
}

// ============================================================
// LOOP
// ============================================================
void loop() {
  // ---------- 3. Leer comandos del monitor serie ----------
  leerComandoSerial();

  // ---------- 1. Leer sensores ----------
  temp.generarMedicion();
  hum.generarMedicion();
  luz.generarMedicion();

  // ---------- 2. LEDs reaccionan a sensores ----------
  if (temp.fueraDeRango()) ledTemp.encender();
  else                     ledTemp.apagar();

  if (hum.estaSeco())      ledHumedad.parpadear(300);
  else                     ledHumedad.apagar();

  if (luz.esDeDia())       ledLuz.encender();
  else                     ledLuz.apagar();

  // Actualizar parpadeos
  ledTemp.actualizar();
  ledHumedad.actualizar();
  ledLuz.actualizar();

  // ---------- Mostrar sensores por serial ----------
  Serial.print("Temp: ");
  Serial.print(temp.leerMedicion());
  Serial.print(" C");
  if (temp.fueraDeRango()) Serial.print(" [ALERTA]");
  Serial.print(" | Hum: ");
  Serial.print(hum.leerMedicion());
  Serial.print(" % (");
  Serial.print(hum.estadoSuelo());
  Serial.print(") | Luz: ");
  Serial.print(luz.leerMedicion());
  Serial.print(" lux (");
  Serial.print(luz.esDeDia() ? "DIA" : "NOCHE");
  Serial.println(")");

  // ---------- 3. Mostrar timer cada 500 ms ----------
  unsigned long ahora = millis();
  if (ahora - ultimoPrintTimer >= 500) {
    ultimoPrintTimer = ahora;
    Serial.print("   Timer: ");
    Serial.print(cronometro.transcurridoSeg());
    Serial.print(" s  [");
    Serial.print(cronometro.estaCorriendo() ? "CORRIENDO" : "DETENIDO");
    Serial.println("]");
  }

  // Pequeña pausa para no saturar el monitor serie
  delay(200);
}
