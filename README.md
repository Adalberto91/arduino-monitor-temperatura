# 🌡️ Monitor de Temperatura com Arduino

Minha formação em eletrotécnica e o trabalho com robótica me ensinaram que o aluno entende de verdade quando vê o código *fazendo* alguma coisa no mundo real. Este é um projeto de aula: o Arduino lê um sensor de temperatura, mostra o valor no monitor serial e acende um LED de alerta quando esquenta demais.

## O problema

Como saber se um ambiente (sala de aula, laboratório, estufa) passou de um limite seguro de temperatura, sem depender de alguém olhando o termômetro o tempo todo? É a base de qualquer sistema de monitoramento — do ar-condicionado ao alerta industrial.

## Materiais

| Item | Quantidade |
|---|---|
| Arduino Uno (ou similar) | 1 |
| Sensor de temperatura LM35 | 1 |
| LED vermelho e LED verde | 1 de cada |
| Resistor de 220 Ω | 2 |
| Protoboard e jumpers | — |

## O circuito

```
LM35:   VCC ──► 5V do Arduino
        GND ──► GND do Arduino
        Saída ──► pino A0

LED vermelho (alerta): pino 8 ──► resistor 220Ω ──► ânodo do LED, cátodo ──► GND
LED verde (tudo ok):   pino 9 ──► resistor 220Ω ──► ânodo do LED, cátodo ──► GND
```

⚠️ Confira a pinagem do seu LM35 antes de ligar: com a parte chata virada para você, os pinos são VCC, saída e GND. Inverter pode queimar o sensor.

## Como funciona o código

O LM35 entrega **10 mV para cada grau Celsius**. O Arduino lê o pino analógico de 0 a 1023 (0 a 5 V), então a conversão é:

```cpp
temperatura = leitura * 5.0 / 1023.0 * 100.0;
```

O código faz a média de 10 leituras para suavizar o ruído, imprime a temperatura a cada segundo e compara com `LIMITE_ALERTA` (30 °C — ajuste para a sua realidade). Acima do limite, acende o LED vermelho; abaixo, o verde.

## Como rodar

**Na placa real:** abra `monitor_temperatura.ino` na Arduino IDE, selecione a placa e a porta, faça o upload e abra o Monitor Serial em 9600 baud. Aproxime a mão do sensor (ou um copo morno, com cuidado) e veja o alerta acender.

**Sem placa (simulação):** dá para montar o mesmo circuito no [Tinkercad Circuits](https://www.tinkercad.com/circuits) e colar o código — lá o sensor é o "Temperature Sensor [TMP36]", que tem uma pequena diferença de leitura em relação ao LM35 (o TMP36 soma 0,5 V). Ou seja: a simulação serve para aprender a lógica e a montagem, mas o valor exato da temperatura pode variar um pouco em relação à bancada. Sendo honesto: este repositório foi organizado como material didático; valide sempre na bancada antes de usar como medição de verdade.

## O que eu ensino (e aprendo) com este projeto

- Leitura analógica e conversão de sinal em grandeza física;
- Por que média de leituras deixa o sensor mais confiável;
- Saída digital para sinalização (o LED como "alarme");
- A ponte entre eletrotécnica, programação e robótica — que é onde eu mais gosto de ensinar.

## Próximos passos

- [ ] Mostrar a temperatura num display LCD 16x2;
- [ ] Acionar um buzzer ou relé (ex.: ligar um ventilador) no alerta;
- [ ] Registrar o histórico e enviar para uma planilha ou API;
- [ ] Trocar o LM35 por um DHT22 para medir também a umidade.

---
Feito por [Adalberto Santana](https://github.com/Adalberto91) · Professor no SENAI Bahia · Eletrotécnica, robótica e Full Stack
