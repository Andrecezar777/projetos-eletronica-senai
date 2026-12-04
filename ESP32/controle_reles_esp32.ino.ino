
const int BOTAO_LIGA = 32;
const int BOTAO_DESLIGA = 33;
const int RELE = 25;

bool motorLigado = false;

bool estadoAnteriorLiga = HIGH;
bool estadoAnteriorDesliga = HIGH;

unsigned long tempoLiga = 0;
unsigned long tempoDesliga = 0;

const unsigned long debounce = 50;

void setup() {
  Serial.begin(115200);

  pinMode(BOTAO_LIGA, INPUT_PULLUP);
  pinMode(BOTAO_DESLIGA, INPUT_PULLUP);

  pinMode(RELE, OUTPUT);

  // Inicia sempre desligado
  digitalWrite(RELE, LOW);

  Serial.println("Sistema iniciado - Motor desligado");
}

void loop() {
  bool leituraLiga = digitalRead(BOTAO_LIGA);
  bool leituraDesliga = digitalRead(BOTAO_DESLIGA);

  // Botao LIGA
  if (leituraLiga == LOW && estadoAnteriorLiga == HIGH &&
      millis() - tempoLiga > debounce) {

    motorLigado = true;
    tempoLiga = millis();

    Serial.println("MOTOR LIGADO");
  }

  // Botao DESLIGA - tem prioridade
  if (leituraDesliga == LOW && estadoAnteriorDesliga == HIGH &&
      millis() - tempoDesliga > debounce) {

    motorLigado = false;
    tempoDesliga = millis();

    Serial.println("MOTOR DESLIGADO");
  }

  estadoAnteriorLiga = leituraLiga;
  estadoAnteriorDesliga = leituraDesliga;

  digitalWrite(RELE, motorLigado ? HIGH : LOW);
}
// Versao 1.1 - Teste de controle de versoes no GitHub
