# Sistema de Irrigação Automática com Arduino
 
Projeto em C para Arduino que controla a rega de uma planta. São **3 entradas** (umidade do solo, botão e nível da caixa d'água) e **2 saídas** (bomba d'água e LED de alerta).
 
A bomba liga sozinha quando o solo está seco, pode ser acionada manualmente pelo botão e nunca liga com a caixa d'água vazia, para não queimar rodando a seco.
 
## Entradas e saídas
 
| Tipo      | Componente                                    | Pino |
|-----------|-----------------------------------------------|------|
| Entrada 1 | Sensor de umidade do solo (ou potenciômetro)  | A0   |
| Entrada 2 | Botão (push button)                           | D2   |
| Entrada 3 | Boia de nível da caixa d'água (ou chave)      | D3   |
| Saída 1   | Bomba d'água (relé) ou LED azul + 220 Ω       | D8   |
| Saída 2   | LED vermelho de alerta + 220 Ω                | D9   |
 
## Materiais
 
- 1 Arduino Uno
- 1 protoboard e jumpers
- 1 potenciômetro (ou sensor de umidade do solo)
- 1 botão
- 1 boia de nível (ou uma chave deslizante para simular)
- 2 LEDs + 2 resistores de 220 Ω (ou 1 LED + 1 módulo relé para a bomba)
 
## Ligação
 
- **Potenciômetro:** pontas no 5V e GND, pino do meio no A0
- **Botão:** um lado no D2, outro no GND (usa o pull-up interno, sem resistor)
- **Boia / chave:** um lado no D3, outro no GND (pull-up interno). Fechada = tem água
- **LEDs:** D8 / D9 → resistor 220 Ω → LED (+) → LED (−) no GND
 
## Como funciona
 
| Caixa d'água | Umidade do solo | Bomba                    | LED de alerta |
|--------------|-----------------|--------------------------|---------------|
| Vazia        | Qualquer        | Desligada (até no botão) | Piscando      |
| Com água     | Abaixo de 30%   | Liga                     | Aceso         |
| Com água     | Entre 30% e 60% | Mantém como estava       | Apagado       |
| Com água     | 60% ou mais     | Desliga                  | Apagado       |
 
- **Margem de segurança:** a bomba liga abaixo de 30% e só desliga a partir de 60%. Assim, quando começa a regar, ela rega até o fim e não fica ligando e desligando sem parar.
- **Modo manual:** enquanto o botão estiver pressionado, a bomba fica ligada (se a caixa tiver água).
- **Proteção da bomba:** com a caixa vazia, a bomba não liga de jeito nenhum e o LED pisca para avisar.
- **Monitor Serial (9600 baud):** mostra umidade, caixa, botão e estado da bomba a cada 200 ms.
 
```
Umidade: 25% | Caixa: OK | Manual: NAO | Bomba: LIGADA
```
 
## Como executar
 
**No Tinkercad (sem hardware):**
1. Acesse [tinkercad.com](https://www.tinkercad.com) → Circuits → Criar novo circuito
2. Monte o circuito conforme a seção de ligação (use uma chave deslizante no lugar da boia)
3. Em *Code*, mude para *Text* e cole o código do arquivo `main.c`
4. Clique em *Iniciar simulação* e abra o Monitor Serial
 
**No Arduino físico:**
1. Abra o código na [Arduino IDE](https://www.arduino.cc/en/software)
2. Selecione a placa *Arduino Uno* e a porta correta
3. Clique em *Carregar* e abra o Monitor Serial em 9600 baud
 
## Ajustes
 
Os limites ficam no topo do código e podem ser alterados:
 
| Constante         | Padrão | Descrição                          |
|-------------------|--------|------------------------------------|
| `UMIDADE_LIGA`    | 30     | % abaixo da qual a bomba liga      |
| `UMIDADE_DESLIGA` | 60     | % a partir da qual a bomba desliga |
 
