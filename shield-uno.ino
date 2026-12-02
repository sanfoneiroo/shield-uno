
#include <LiquidCrystal.h>

// LCD 16x2 do Arduino LCD Keypad Shield
LiquidCrystal lcd(8, 9, 4, 5, 6, 7);

// Teclado resistivo
const int botaoAnalogico = A0;

// Tempo de exibicao do botao
const unsigned long tempoExibicao = 3000;

unsigned long inicioExibicao = 0;

enum Botao {
  NENHUM,
  CIMA,
  BAIXO,
  ESQUERDA,
  DIREITA,
  SELECT
};

Botao botaoAtual = NENHUM;
Botao ultimoBotao = NENHUM;

// --------------------------------------------------
// Leitura e identificacao dos botoes
// --------------------------------------------------

Botao lerBotao() {
  int leitura = analogRead(botaoAnalogico);

  if (leitura >= 0 && leitura < 100) {
    return DIREITA;
  }
  else if (leitura >= 100 && leitura < 200) {
    return CIMA;
  }
  else if (leitura >= 200 && leitura < 400) {
    return BAIXO;
  }
  else if (leitura >= 400 && leitura < 600) {
    return ESQUERDA;
  }
  else if (leitura >= 600 && leitura < 800) {
    return SELECT;
  }

  return NENHUM;
}

// --------------------------------------------------
// Nome do botao
// --------------------------------------------------

const char* nomeBotao(Botao botao) {
  switch (botao) {
    case CIMA:
      return "CIMA";

    case BAIXO:
      return "BAIXO";

    case ESQUERDA:
      return "ESQUERDA";

    case DIREITA:
      return "DIREITA";

    case SELECT:
      return "SELECT";

    default:
      return "";
  }
}

// --------------------------------------------------
// Tela inicial
// --------------------------------------------------

void telaInicial() {
  lcd.clear();

  lcd.setCursor(1, 0);
  lcd.print("Shield Arduino");

  lcd.setCursor(1, 1);
  lcd.print("Aguardando...");
}

// --------------------------------------------------
// Tela de botao pressionado
// --------------------------------------------------

void mostrarBotao(Botao botao) {
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Botao detectado:");

  lcd.setCursor(0, 1);
  lcd.print(nomeBotao(botao));
}

// --------------------------------------------------
// SETUP
// --------------------------------------------------

void setup() {
  lcd.begin(16, 2);

  pinMode(botaoAnalogico, INPUT);

  telaInicial();
}

// --------------------------------------------------
// LOOP
// --------------------------------------------------

void loop() {
  unsigned long agora = millis();

  botaoAtual = lerBotao();

  // Detecta novo pressionamento ou troca de botao
  if (botaoAtual != NENHUM &&
      botaoAtual != ultimoBotao) {

    mostrarBotao(botaoAtual);

    inicioExibicao = agora;
  }

  // Retorna para a tela inicial apos 3 segundos
  if (inicioExibicao != 0 &&
      agora - inicioExibicao >= tempoExibicao) {

    telaInicial();

    inicioExibicao = 0;
  }

  ultimoBotao = botaoAtual;
}
