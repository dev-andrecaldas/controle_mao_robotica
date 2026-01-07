#include <SoftwareSerial.h>
#include <Servo.h>

// Define os pinos do Arduino para a comunicacao com o modulo HC-05
#define PIN_BT_RX 2 // RX do Arduino (vai para o TX do HC-05)
#define PIN_BT_TX 3 // TX do Arduino (vai para o RX do HC-05)

SoftwareSerial bluetooth(PIN_BT_RX, PIN_BT_TX);

// Objetos Servo (5 servos disponiveis)
// PINAGEM ATUALIZADA:
Servo myservoPolegar;   // Pino 9
Servo myservoIndicador; // Pino 10
Servo myservoMedio;     // Pino 4
Servo myservoAnelar;    // Pino 8
Servo myservoMindinho;  // Pino 6 (INVERTIDO)

// Variaveis para armazenar a posicao atual (angulo) de cada servo
int anguloPolegar = 0;
int anguloIndicador = 0;
int anguloMedio = 0;
int anguloAnelar = 0;
int anguloMindinho = 180; //INVERTIDO

// Define a velocidade de ajuste (quantos graus mudar por loop)
const int passo = 50; // Move 10 graus por comando

void setup() {
  Serial.begin(9600);
  bluetooth.begin(9600);

  // Anexa os 5 servos aos pinos digitais do Arduino
  myservoPolegar.attach(9);
  myservoIndicador.attach(10);
  myservoMedio.attach(4);
  myservoAnelar.attach(8);
  myservoMindinho.attach(6); 
  
  // Posicao inicial (fechada)
  myservoPolegar.write(180);
  myservoIndicador.write(0);
  myservoMedio.write(0);
  myservoAnelar.write(0);
  myservoMindinho.write(0);
}

void loop() {
  // Verifica se ha dados disponiveis no buffer do Bluetooth
  if (bluetooth.available() > 0) {
    char recebido = bluetooth.read();

    // --- Mindinho (Pino 6) - INVERTIDO ---
    if (recebido == 'B') { // ABRIR = Aumentar angulo (Comando 'A')
      if (anguloMindinho > 0) anguloMindinho -= passo;
    } else if (recebido == 'A') { // FECHAR = Diminuir angulo (Comando 'B')
      if (anguloMindinho < 180) anguloMindinho += passo;
    }
    
    // --- Anelar (Pino 8) ---
    else if (recebido == 'D') {  // ABRIR = Aumentar angulo (Comando 'C')
      if (anguloAnelar < 180) anguloAnelar += passo;
    } else if (recebido == 'C') { // FECHAR = Diminuir angulo (Comando 'D')
      if (anguloAnelar > 0) anguloAnelar -= passo;
    }

    // --- Medio (Pino 4) ---
    else if (recebido == 'E') { // ABRIR = Aumentar angulo (Comando 'E')
      if (anguloMedio < 180) anguloMedio += passo;
    } else if (recebido == 'F') { // FECHAR = Diminuir angulo (Comando 'F')
      if (anguloMedio > 0) anguloMedio -= passo;
    }

    // --- Indicador (Pino 10) ---
    else if (recebido == 'H') { // ABRIR = Aumentar angulo (Comando 'G')
      if (anguloIndicador < 180) anguloIndicador += passo;
    } else if (recebido == 'G') { // FECHAR = Diminuir angulo (Comando 'H')
      if (anguloIndicador > 0) anguloIndicador -= passo;
    }

    // --- Polegar (Pino 9) ---
    else if (recebido == 'I') {  // ABRIR = Aumentar angulo (Comando 'I')
      if (anguloPolegar < 180) anguloPolegar += passo;
    } else if (recebido == 'J') { // FECHAR = Diminuir angulo (Comando 'J')
      if (anguloPolegar > 0) anguloPolegar -= passo;
    }

    // Aplica o novo angulo aos 5 servos
    myservoPolegar.write(anguloPolegar);
    myservoIndicador.write(anguloIndicador);
    myservoMedio.write(anguloMedio);
    myservoAnelar.write(anguloAnelar);
    myservoMindinho.write(anguloMindinho);
  }
}
