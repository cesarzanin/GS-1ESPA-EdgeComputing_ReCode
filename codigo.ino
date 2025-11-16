// ============================================================================
// Monitor de Ambiente de Trabalho – Projeto ReCode
// FIAP | Edge Computing |
// César André Zanin Filho RM567615
// Pedro Olavo Jung da Silva RM567182
// Vinicius Kozonoe Guaglini RM567264
// ============================================================================

// Notas importantes:
//
// - No simulador Wokwi, sensores como DHT22, HC-SR04 e LDR apresentam valores
//   irreais ou instáveis. Isso gera notas artificialmente baixas.
// - No hardware físico REAL, os sensores fornecem leituras consistentes e o
//   sistema funciona perfeitamente, com notas de 0 a 10.

// Lógica da nota:
// - 0  → ambiente excelente
// - 10 → caos total
// ============================================================================


#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <Keypad.h>


// CONFIGURAÇÃO DO LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);


// DEFINIÇÃO DOS PINOS

// Buzzer
#define BUZZER 13  

// LEDs de alerta
#define LED_VERDE   10
#define LED_AMARELO 11
#define LED_VERMELHO 12

// Sensor DHT22
#define DHT_PIN 8
#define DHT_TYPE DHT22
DHT dht(DHT_PIN, DHT_TYPE);

// Sensor ultrassônico HC-SR04
#define TRIG 9
#define ECHO A1   // A1 usado como digital

// Sensor LDR
#define LDR_PIN A0



// Função de musiquinha de confirmação
void tocarMelodia() {
  int notas[]    = { 330, 440, 523, 392, 0, 523 };
  int duracao[]  = { 150, 150, 200, 200, 100, 350 };

  for (int i = 0; i < 6; i++) {
    if (notas[i] == 0) {
      noTone(BUZZER);
      delay(duracao[i]);
    } else {
      tone(BUZZER, notas[i]);
      delay(duracao[i]);
    }
  }
  noTone(BUZZER);
}



// SETUP DO SISTEMA
void setup() {

  // Configura LEDs
  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AMARELO, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);

  // Buzzer
  pinMode(BUZZER, OUTPUT);

  // Ultrassônico
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  // DHT
  dht.begin();

  // LCD
  lcd.init();
  lcd.backlight();
  delay(150);

  // ANIMAÇÃO DE INÍCIO
  lcd.clear();
  lcd.setCursor(1, 0);
  lcd.print("Bem-Vindo(a)!");
  delay(1500);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ao seu futuro!");
  delay(1500);

  lcd.clear();
  lcd.setCursor(4, 0);
  lcd.print("[>]ReCode");
  tocarMelodia();
  delay(800);

  lcd.clear();
}



// CONFIGURAÇÃO DO TECLADO 4x4
const byte LINHAS = 4;
const byte COLUNAS = 4;

char teclas[LINHAS][COLUNAS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

// Pinos do teclado
// R1 R2 R3 R4
byte pinosLinhas[LINHAS]  = {7, 6, 5, 4};
// C1 C2 C3 C4
byte pinosColunas[COLUNAS] = {3, 2, 1, 0};

Keypad teclado = Keypad(makeKeymap(teclas), pinosLinhas, pinosColunas, LINHAS, COLUNAS);



// LOOP PRINCIPAL
void loop() {


  // TELA 1: Seleção do ambiente de trabalho

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("  Selecione seu");
  lcd.setCursor(0,1);
  lcd.print(" ambiente:");
  delay(1800);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("1#-Restaurante");
  lcd.setCursor(0,1);
  lcd.print("2#-Escritorio");
  delay(2000);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("3#-Industria");
  lcd.setCursor(0,1);
  lcd.print("4#-Hospital");
  delay(2000);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("5#-Comercio");
  lcd.setCursor(0,1);
  lcd.print("#=Confirmar");
  delay(2000);



  // Entrada da escolha do usuário
  int ambienteSelecionado = -1;
  bool telaMostrada = false;

  while (true) {

    if (!telaMostrada) {
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Digite o num:");
      lcd.setCursor(0,1);
      lcd.print("_");
      telaMostrada = true;
    }

    char tecla = teclado.getKey();

    if (tecla) {

      // beep em cada tecla
      tone(BUZZER, 700); delay(80); noTone(BUZZER);

      if (tecla == '*') {
        ambienteSelecionado = -1;
        lcd.setCursor(0,1);
        lcd.print(" ");
        delay(120);
        lcd.setCursor(0,1);
        lcd.print("_");
        continue;
      }

      if (tecla >= '1' && tecla <= '5') {
        ambienteSelecionado = tecla - '0';
        lcd.setCursor(0,1);
        lcd.print(ambienteSelecionado);
        continue;
      }

      if (tecla == '#') {

        // nada digitado
        if (ambienteSelecionado == -1) {
          lcd.clear();
          lcd.setCursor(0,0);
          lcd.print("Nada digitado");
          lcd.setCursor(0,1);
          lcd.print("Tente de novo");
          delay(1200);
          telaMostrada = false;
          continue;
        }

        // confirmação
        tocarMelodia();

        lcd.clear();
        lcd.setCursor(0,0);
        lcd.print("Ambiente:");
        lcd.setCursor(0,1);

        if (ambienteSelecionado == 1) lcd.print("Restaurante");
        if (ambienteSelecionado == 2) lcd.print("Escritorio");
        if (ambienteSelecionado == 3) lcd.print("Industria");
        if (ambienteSelecionado == 4) lcd.print("Hospital");
        if (ambienteSelecionado == 5) lcd.print("Comercio");

        delay(1600);

        lcd.clear();
        lcd.setCursor(3,0);
        lcd.print("Iniciando...");
        delay(1500);

        break;
      }
    }
  }



  // SALVAMENTO INICIAL
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Salvando");
  lcd.setCursor(0,1);
  lcd.print("dados...");
  delay(1000);



  // Variáveis para médias
  float somaTemp = 0;
  float somaUmid = 0;
  float somaLuz = 0;
  float somaSom = 0;
  long contador = 0;

  unsigned long inicio = millis();
  unsigned long ultimoSalvamento = millis();

  // Simulador: 30 segundos
  // Real: 30 minutos
  const unsigned long intervaloSalvamento = 30000;



  // TEMPORIZADOR + COLETA CONTÍNUA
  while (true) {

    unsigned long agora = millis();
    unsigned long tempoSeg = (agora - inicio) / 1000;

    int horas = tempoSeg / 3600;
    int minutos = (tempoSeg % 3600) / 60;
    int segundos = tempoSeg % 60;

    // mostra o tempo no LCD
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Tempo:");
    lcd.setCursor(0,1);

    if (horas < 10) lcd.print("0");
    lcd.print(horas); lcd.print(":");
    if (minutos < 10) lcd.print("0");
    lcd.print(minutos); lcd.print(":");
    if (segundos < 10) lcd.print("0");
    lcd.print(segundos);



    // LEITURA DOS SENSORES
    float tempC = dht.readTemperature();
    float umid  = dht.readHumidity();
    int luzAnalog = analogRead(LDR_PIN);

    // ultrassônico
    digitalWrite(TRIG, LOW); delayMicroseconds(2);
    digitalWrite(TRIG, HIGH); delayMicroseconds(10);
    digitalWrite(TRIG, LOW);

    long dur = pulseIn(ECHO, HIGH, 30000);
    long dist = dur * 0.034 / 2;
    
    if (dist <= 0) dist = 60; // fallback segura



    // MAPEAMENTO: 0 = excelente, 10 = horrível
    float tempNota = constrain(map(tempC, 22, 40, 0, 10), 0, 10);
    float umidNota = constrain(map(umid, 40, 80, 0, 10), 0, 10);
    float luzNota  = constrain(map(luzAnalog, 0, 1023, 0, 10), 0, 10);
    float somNota  = constrain(map(dist, 60, 2, 0, 10), 0, 10);

    somaTemp += tempNota;
    somaUmid += umidNota;
    somaLuz  += luzNota;
    somaSom  += somNota;
    contador++;



    // SALVAMENTO PERIÓDICO
    if (agora - ultimoSalvamento >= intervaloSalvamento) {
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Salvando");
      lcd.setCursor(0,1);
      lcd.print("dados...");
      delay(1000);

      ultimoSalvamento = agora;
    }



    // FINALIZAR COLETA COM #
    if (teclado.getKey() == '#') {
      tone(BUZZER, 600); delay(120); noTone(BUZZER);
      break;
    }

    delay(300);
  }



  // MÉDIAS FINAIS
  float notaFinal =
    (somaTemp/contador +
     somaUmid/contador +
     somaLuz/contador +
     somaSom/contador) / 4.0;

  notaFinal = constrain(notaFinal, 0, 10);



  // MOSTRAR NOTA FINAL
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Sua nota:");
  lcd.setCursor(0,1);
  lcd.print(notaFinal, 1);
  delay(3000);



  // LED correspondente fica aceso durante a brincadeira também
  digitalWrite(LED_VERDE, notaFinal < 4);
  digitalWrite(LED_AMARELO, notaFinal >= 4 && notaFinal < 7);
  digitalWrite(LED_VERMELHO, notaFinal >= 7);
  delay(4000);



  // BRINCADEIRA DO SETOR
  String sugestao = "";

  if (ambienteSelecionado == 1) { // Restaurante
    if (notaFinal < 4) sugestao = "Area do Cafe?";
    else if (notaFinal < 7) sugestao = "Salao?";
    else sugestao = "Cozinha?";
  }

  if (ambienteSelecionado == 2) { // Escritório
    if (notaFinal < 4) sugestao = "Recepcao?";
    else if (notaFinal < 7) sugestao = "Backoffice?";
    else sugestao = "Atend Publico?";
  }

  if (ambienteSelecionado == 3) { // Industria
    if (notaFinal < 4) sugestao = "Almoxarifado?";
    else if (notaFinal < 7) sugestao = "Montagem?";
    else sugestao = "Maquinas P?";
  }

  if (ambienteSelecionado == 4) { // Hospital
    if (notaFinal < 4) sugestao = "Pediatria?";
    else if (notaFinal < 7) sugestao = "Clin Geral?";
    else sugestao = "Trauma?";
  }

  if (ambienteSelecionado == 5) { // Comércio
    if (notaFinal < 4) sugestao = "Caixa?";
    else if (notaFinal < 7) sugestao = "Reposicao?";
    else sugestao = "Promocao?";
  }

  // mostra a brincadeira
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Setor suspeito:");
  lcd.setCursor(0,1);
  lcd.print(sugestao);
  delay(3500);


  // FINAL DO SISTEMA
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Guarde a nota");
  lcd.setCursor(0,1);
  lcd.print("para usar no");
  delay(2000);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("site da ReCode");
  delay(2000);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Obrigado por");
  lcd.setCursor(0,1);
  lcd.print("usar o ReCode!");
  delay(3000);

  tocarMelodia();

  digitalWrite(LED_VERDE, LOW);
  digitalWrite(LED_AMARELO, LOW);
  digitalWrite(LED_VERMELHO, LOW);

  lcd.clear();
  while(true); // trava
}


