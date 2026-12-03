# practico_8
Tinkercad [ejercicio 1_2_3](https://www.tinkercad.com/things/fQ1ydcmhtXs-tp8/editel?returnTo=https%3A%2F%2Fwww.tinkercad.com%2Fdashboard&sharecode=naH5No3GZgMHtd18mHvxN2nghMVgK7uGVbBYSsJxOB0) /

## Respuesta a la pregunta 1.4: 
Para agregar un sensor real se modifica el pin que recibe el constructor (de -1 a A0) y se asegura que generarMedicion() use analogRead(pin) con la fórmula de conversión correspondiente al sensor (para el LM35: (raw * 5.0 / 1024.0) * 100.0). La clase SensorTemperatura ya hereda de Sensor y sobrescribe generarMedicion(); solo se instancia con el pin físico A0. Además hay que conectar el sensor (LM35: +Vs→5V, Vout→A0, GND→GND) y calibrar los rangos (minTemp, maxTemp). Los sensores de humedad y luz quedan simulados con pin = -1, demostrando que la misma clase sirve para ambos modos.
