# Natal no OLED

Animação natalina para display OLED SSD1306 (128x64, I2C, endereço `0x3C`) com Arduino, usando as bibliotecas **Adafruit GFX** e **Adafruit SSD1306**.

O projeto conta, em cenas animadas, o significado cristão do Natal e termina com uma mensagem de Feliz Natal. Foi criado com fins de estudo sobre telas OLED e como elas funcionam com o Arduino.

## Cenas

| # | Cena | Descrição |
|---|------|-----------|
| 1 | Estrela de Belém | A estrela cruza o céu com rastro e para sobre Belém |
| 2 | Manjedoura | Estábulo, menino Jesus, raios de luz pulsando e a estrela no alto |
| 3 | Salvador | O anúncio do anjo aos pastores (Lucas 2:11) |
| 4 | Emanuel | "Deus conosco" (Mateus 1:23) |
| 5 | Luz do mundo | Raios animados (João 8:12) |
| 6 | Amor | Coração pulsando (João 3:16) |
| 7 | Árvore de Natal | Árvore com luzes piscando e "Feliz Natal!" |
| 8 | Mensagem final | Mensagem sobre o Natal digitada letra por letra |

As cenas rodam em loop.

## Materiais

- 1x Arduino (Uno, Nano ou similar)
- 1x Display OLED SSD1306 128x64 I2C (endereço `0x3C`)
- 4x jumpers
- Cabo USB

## Ligação

| OLED | Arduino Uno/Nano | ESP32 (DevKit padrão) |
|------|------------------|-----------------------|
| VCC  | 5V (ou 3.3V, conforme o módulo) | 3.3V |
| GND  | GND | GND |
| SDA  | SDA  | GPIO 21 |
| SCK  | SCL  | GPIO 22 |

> Alguns módulos usam o endereço `0x3D`. Se a tela não ligar, confira o endereço com um sketch *I2C Scanner* e ajuste `ENDERECO_OLED` no código.

## Bibliotecas

Instale pela Arduino IDE em **Sketch → Incluir Biblioteca → Gerenciar Bibliotecas**:

- `Adafruit GFX Library`
- `Adafruit SSD1306`

A `Wire` já vem com a IDE.

## Como usar

1. Monte o circuito conforme a tabela de ligação.
2. Abra o arquivo `natal_oled.ino` na Arduino IDE.
3. Selecione a placa e a porta.
4. Faça o upload.
5. Se a tela não for encontrada, o Serial Monitor (9600 baud) mostra uma mensagem de erro.

## Conceitos praticados

- Inicialização do display com `display.begin(SSD1306_SWITCHCAPVCC, 0x3C)`.
- Desenho em buffer: tudo é desenhado na RAM e só `display.display()` envia para a tela. `clearDisplay()` limpa o buffer a cada quadro.
- Primitivas da Adafruit GFX: `drawLine`, `drawTriangle`, `fillTriangle`, `fillCircle`, `fillRect`, `drawPixel`.
- Animação por quadros com `for` e `delay()`.
- Efeito de máquina de escrever com `display.write()`.
- Economia de RAM com `F("...")`, que guarda as strings na memória flash. No Uno, o buffer da tela já usa 1 KB dos 2 KB de RAM.

## Personalização

- **Velocidade:** altere os `delay()` de cada cena.
- **Textos:** edite as chamadas `typeCentered()` e `centerText()`. Cada linha comporta até 21 caracteres no tamanho 1.
- **Ordem das cenas:** reordene as chamadas dentro de `loop()`.
- **Tela 128x32:** troque `ALTURA` para `32` e reajuste as posições das cenas.

## Demonstração
<video src="/home/alcides/Arduino/displayzinho/christmas project.mp4" width="320" height="240" controls></video>

## Limitações

- A fonte padrão da Adafruit GFX não tem acentos, por isso os textos estão sem eles (ex.: "Belem", "coracao").

## Créditos

Código desenvolvido por **Alcides Neto** com a ajuda do **Claude**, assistente de IA da [Anthropic](https://www.anthropic.com), na construção e explicação do código.

## Licença

Este projeto está licenciado sob a **Licença MIT**.

```
MIT License

Copyright (c) 2026 Alcides Neto

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```