#define PINO_UMIDADE   A0
#define PINO_BOTAO     2
#define PINO_NIVEL     3
#define PINO_BOMBA     8
#define PINO_ALERTA    9

#define UMIDADE_LIGA     30
#define UMIDADE_DESLIGA  60

int bombaLigada = 0;
unsigned long ultimoPisca = 0;
int estadoPisca = 0;

int lerUmidade(void) {
  int leitura = analogRead(PINO_UMIDADE);
  return map(leitura, 0, 1023, 0, 100);
}

int botaoPressionado(void) {
  return digitalRead(PINO_BOTAO) == LOW;
}

int caixaComAgua(void) {
  return digitalRead(PINO_NIVEL) == LOW;
}

void piscarAlerta(void) {
  if (millis() - ultimoPisca >= 300) {
    ultimoPisca = millis();
    estadoPisca = !estadoPisca;
    digitalWrite(PINO_ALERTA, estadoPisca);
  }
}

void setup() {
  pinMode(PINO_BOTAO, INPUT_PULLUP);
  pinMode(PINO_NIVEL, INPUT_PULLUP);
  pinMode(PINO_BOMBA, OUTPUT);
  pinMode(PINO_ALERTA, OUTPUT);

  digitalWrite(PINO_BOMBA, LOW);
  digitalWrite(PINO_ALERTA, LOW);

  Serial.begin(9600);
  Serial.println("Sistema de irrigacao iniciado");
}

void loop() {
  int umidade  = lerUmidade();
  int manual   = botaoPressionado();
  int temAgua  = caixaComAgua();
  int soloSeco = (umidade < UMIDADE_LIGA);

  if (!temAgua) {
    bombaLigada = 0;
  } else if (soloSeco) {
    bombaLigada = 1;
  } else if (umidade >= UMIDADE_DESLIGA) {
    bombaLigada = 0;
  }

  if (temAgua && (manual || bombaLigada)) {
    digitalWrite(PINO_BOMBA, HIGH);
  } else {
    digitalWrite(PINO_BOMBA, LOW);
  }

  if (!temAgua) {
    piscarAlerta();
  } else if (soloSeco) {
    digitalWrite(PINO_ALERTA, HIGH);
  } else {
    digitalWrite(PINO_ALERTA, LOW);
  }

  Serial.print("Umidade: ");
  Serial.print(umidade);
  Serial.print("% | Caixa: ");
  Serial.print(temAgua ? "OK" : "VAZIA");
  Serial.print(" | Manual: ");
  Serial.print(manual ? "SIM" : "NAO");
  Serial.print(" | Bomba: ");
  Serial.println((temAgua && (manual || bombaLigada)) ? "LIGADA" : "DESLIGADA");

  delay(200);
}
