#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define LARGURA 128
#define ALTURA 64
#define OLED_RESET -1
#define ENDERECO_OLED 0x3C

Adafruit_SSD1306 display(LARGURA, ALTURA, &Wire, OLED_RESET);

// ---------- Estrelas de fundo ----------
const uint8_t N_ESTRELAS = 16;
uint8_t estrelaX[N_ESTRELAS];
uint8_t estrelaY[N_ESTRELAS];

// ---------- Luzes da arvore ----------
const uint8_t N_LUZES = 8;
const uint8_t luzX[N_LUZES] = {20, 28, 16, 32, 24, 12, 22, 35};
const uint8_t luzY[N_LUZES] = {18, 18, 33, 33, 36, 46, 44, 46};

// =====================================================
//  Funcoes auxiliares
// =====================================================

void iniciaEstrelas() {
  randomSeed(analogRead(A0));
  for (uint8_t i = 0; i < N_ESTRELAS; i++) {
    estrelaX[i] = random(0, LARGURA);
    estrelaY[i] = random(2, 46);
  }
}

// Estrelas piscando no fundo
void desenhaEstrelasFundo(uint8_t f) {
  for (uint8_t i = 0; i < N_ESTRELAS; i++) {
    if (((f / 2) + i * 3) % 8 > 1) {
      display.drawPixel(estrelaX[i], estrelaY[i], SSD1306_WHITE);
    }
  }
}

// Estrela de 4 pontas + diagonais (a "Estrela de Belem")
void desenhaEstrela(int cx, int cy, int r) {
  int d = r / 2;
  display.drawLine(cx, cy - r, cx, cy + r, SSD1306_WHITE);
  display.drawLine(cx - r, cy, cx + r, cy, SSD1306_WHITE);
  display.drawLine(cx - d, cy - d, cx + d, cy + d, SSD1306_WHITE);
  display.drawLine(cx - d, cy + d, cx + d, cy - d, SSD1306_WHITE);
  display.fillCircle(cx, cy, 1, SSD1306_WHITE);
}

// Colinas ao fundo (linha ondulada)
void desenhaColinas() {
  for (int x = 0; x < LARGURA; x++) {
    int y = 54 + (int)(3 * sin(x / 9.0));
    display.drawPixel(x, y, SSD1306_WHITE);
  }
}

// Coracao (dois circulos + triangulo)
void desenhaCoracao(int cx, int cy, int r) {
  display.fillCircle(cx - r, cy, r, SSD1306_WHITE);
  display.fillCircle(cx + r, cy, r, SSD1306_WHITE);
  display.fillTriangle(cx - 2 * r + 1, cy + r / 2,
                       cx + 2 * r - 1, cy + r / 2,
                       cx, cy + 2 * r + 2, SSD1306_WHITE);
}

// Texto centralizado (imediato)
void centerText(const __FlashStringHelper* txt, int y, uint8_t tam = 1) {
  int16_t x1, y1;
  uint16_t w, h;
  display.setTextSize(tam);
  display.getTextBounds(txt, 0, y, &x1, &y1, &w, &h);
  display.setCursor((LARGURA - w) / 2, y);
  display.print(txt);
}

// Texto centralizado digitado letra por letra (efeito maquina de escrever)
void typeCentered(const __FlashStringHelper* txt, int y, uint8_t tam, int atraso) {
  const char* p = (const char*)txt;
  int len = strlen_P(p);
  display.setTextSize(tam);
  display.setCursor((LARGURA - len * 6 * tam) / 2, y);
  char c;
  while ((c = pgm_read_byte(p++))) {
    display.write(c);
    display.display();
    delay(atraso);
  }
}


//  Cenas

// 1. A estrela atravessa o ceu ate parar sobre Belem
void cenaEstrela() {
  for (uint8_t f = 0; f <= 50; f++) {
    display.clearDisplay();
    desenhaEstrelasFundo(f);
    desenhaColinas();

    int x = 6 + (58L * f) / 50;   
    int y = 6 + (28L * f) / 50;   

    // rastro da estrela
    for (uint8_t t = 1; t <= 4; t++) {
      display.drawPixel(x - t * 4, y - t * 2, SSD1306_WHITE);
    }
    desenhaEstrela(x, y, 7 + ((f / 3) % 2));
    display.display();
    delay(60);
  }
  typeCentered(F("Noite em Belem"), 0, 1, 50);
  typeCentered(F("Uma estrela anuncia"), 10, 1, 40);
  delay(2500);
}

// 2. Manjedoura com o menino Jesus e a estrela no alto
void cenaManjedoura() {
  const int cx = 62, cy = 40;  // posicao do bebe

  for (uint8_t f = 0; f < 60; f++) {
    display.clearDisplay();

    // estrela sobre o estabulo
    desenhaEstrela(64, 6, 5 + ((f / 4) % 2));

    // estabulo
    display.drawTriangle(26, 30, 64, 13, 102, 30, SSD1306_WHITE);
    display.drawLine(34, 30, 34, 53, SSD1306_WHITE);
    display.drawLine(94, 30, 94, 53, SSD1306_WHITE);
    display.drawLine(10, 53, 118, 53, SSD1306_WHITE);

    // manjedoura
    display.drawLine(50, 43, 78, 43, SSD1306_WHITE);
    display.drawLine(50, 43, 56, 50, SSD1306_WHITE);
    display.drawLine(78, 43, 72, 50, SSD1306_WHITE);
    display.drawLine(56, 50, 72, 50, SSD1306_WHITE);
    display.drawLine(56, 50, 52, 53, SSD1306_WHITE);
    display.drawLine(72, 50, 76, 53, SSD1306_WHITE);

    // bebe (cabeca + corpo enrolado)
    display.fillCircle(cx, cy, 3, SSD1306_WHITE);
    display.fillRect(cx + 3, cy, 10, 3, SSD1306_WHITE);

    // raios de luz saindo do menino (metade de cima)
    for (uint8_t k = 0; k < 5; k++) {
      float a = PI + (k + 1) * PI / 6.0;
      int r2 = 10 + ((f / 3 + k) % 3) * 2;
      display.drawLine(cx + 7 * cos(a), cy + 7 * sin(a),
                       cx + r2 * cos(a), cy + r2 * sin(a), SSD1306_WHITE);
    }

    if (f >= 15) centerText(F("Jesus nasceu"), 56);
    display.display();
    delay(90);
  }
}

// 3. O anuncio do anjo aos pastores
void slideSalvador() {
  display.clearDisplay();
  desenhaEstrela(8, 30, 3);
  desenhaEstrela(120, 30, 3);
  display.display();
  typeCentered(F("Anjo aos pastores:"), 4, 1, 45);
  typeCentered(F("Hoje vos nasceu o"), 20, 1, 45);
  typeCentered(F("Salvador, que e"), 30, 1, 45);
  typeCentered(F("Cristo, o Senhor!"), 40, 1, 45);
  typeCentered(F("Lucas 2:11"), 54, 1, 45);
  delay(3000);
}

// 4. Emanuel = Deus conosco
void slideEmanuel() {
  display.clearDisplay();
  desenhaEstrela(10, 20, 4);
  desenhaEstrela(118, 20, 4);
  display.display();
  typeCentered(F("Emanuel"), 12, 2, 80);
  typeCentered(F("Deus conosco"), 36, 1, 50);
  typeCentered(F("Mateus 1:23"), 54, 1, 45);
  delay(3000);
}

// 5. Jesus, a luz do mundo
void slideLuz() {
  for (uint8_t f = 0; f < 50; f++) {
    display.clearDisplay();
    display.fillCircle(64, 20, 4, SSD1306_WHITE);
    for (uint8_t k = 0; k < 12; k++) {
      float a = k * PI / 6.0;
      int r2 = 11 + ((f + k) % 4) * 2;
      display.drawLine(64 + 7 * cos(a), 20 + 7 * sin(a),
                       64 + r2 * cos(a), 20 + r2 * sin(a), SSD1306_WHITE);
    }
    if (f >= 8) {
      centerText(F("Eu sou a luz do mundo"), 42);
      centerText(F("Joao 8:12"), 54);
    }
    display.display();
    delay(80);
  }
}

// 6. O amor de Deus
void slideAmor() {
  for (uint8_t f = 0; f < 50; f++) {
    display.clearDisplay();
    desenhaCoracao(64, 15, 5 + ((f / 4) % 2));
    if (f >= 8) {
      centerText(F("Deus amou o mundo de"), 36);
      centerText(F("tal maneira que deu"), 45);
      centerText(F("seu Filho. Joao 3:16"), 54);
    }
    display.display();
    delay(90);
  }
}

// 7. Arvore de Natal 
void cenaArvore() {
  for (uint8_t f = 0; f < 60; f++) {
    display.clearDisplay();

    // arvore
    display.fillTriangle(24, 6, 12, 22, 36, 22, SSD1306_WHITE);
    display.fillTriangle(24, 16, 8, 36, 40, 36, SSD1306_WHITE);
    display.fillTriangle(24, 28, 4, 50, 44, 50, SSD1306_WHITE);
    display.fillRect(21, 50, 6, 10, SSD1306_WHITE);
    desenhaEstrela(24, 3, 3);

    // luzes piscando (pontos pretos sobre a arvore)
    for (uint8_t i = 0; i < N_LUZES; i++) {
      if (((f / 3) + i) % 2) {
        display.fillCircle(luzX[i], luzY[i], 1, SSD1306_BLACK);
      }
    }

    // texto
    display.setTextSize(2);
    display.setCursor(58, 12);
    display.print(F("Feliz"));
    display.setCursor(52, 30);
    display.print(F("Natal!"));

    // estrelinhas piscando
    if ((f / 4) % 2) desenhaEstrela(112, 56, 2);
    else             desenhaEstrela(60, 56, 2);

    display.display();
    delay(100);
  }
}

// 8. Mensagem final
void cenaMensagemFinal() {
  display.clearDisplay();
  desenhaEstrela(14, 5, 3);
  desenhaEstrela(114, 5, 3);
  display.display();

  typeCentered(F("Feliz Natal!"), 2, 1, 70);
  typeCentered(F("O Natal e Deus perto"), 18, 1, 45);
  typeCentered(F("de nos. Que o amor e"), 28, 1, 45);
  typeCentered(F("a paz de Cristo vivam"), 38, 1, 45);
  typeCentered(F("em seu coracao!"), 48, 1, 45);
  // Obs.: a fonte padrao da Adafruit_GFX nao tem acentos, por isso o texto e ASCII.

  // estrelas piscando por alguns segundos antes de recomecar
  for (uint8_t f = 0; f < 30; f++) {
    uint16_t cor = (f % 2) ? SSD1306_WHITE : SSD1306_BLACK;
    display.fillRect(10, 1, 9, 9, SSD1306_BLACK);
    display.fillRect(110, 1, 9, 9, SSD1306_BLACK);
    if (cor == SSD1306_WHITE) {
      desenhaEstrela(14, 5, 3);
      desenhaEstrela(114, 5, 3);
    }
    display.display();
    delay(150);
  }
}

//  setup / loop
// =====================================================

void setup() {
  Serial.begin(9600);

  if (!display.begin(SSD1306_SWITCHCAPVCC, ENDERECO_OLED)) {
    Serial.println(F("OLED nao encontrado em 0x3C. Verifique SDA/SCL e o endereco."));
    for (;;);
  }

  display.setTextColor(SSD1306_WHITE, SSD1306_BLACK);  // texto branco com fundo preto
  iniciaEstrelas();
  display.clearDisplay();
  display.display();
}

void loop() {
  cenaEstrela();
  cenaManjedoura();
  slideSalvador();
  slideEmanuel();
  slideLuz();
  slideAmor();
  cenaArvore();
  cenaMensagemFinal();
}