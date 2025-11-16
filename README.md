# 📘 README – Projeto ReCode – Monitor de Ambiente de Trabalho
### Global Solution 2025 – FIAP

---

## 👥 Integrantes

| Nome Completo                 | RM      |
|-------------------------------|---------|
| César André Zanin Filho       | 567615  |
| Pedro Olavo Jung da Silva     | 567182  |
| Vinícius Kozonoe Guaglini     | 567264  |

---

## 🧠 Descrição do Projeto – ReCode

O **ReCode** é um dispositivo de Edge Computing criado para analisar o nível de estresse em ambientes de trabalho usando sensores conectados ao Arduino.

O objetivo não é substituir profissionais, mas **ajudar os trabalhadores a entenderem seu ambiente**, gerando **novas habilidades e capacitações de acordo com a nota final**.

O sistema mede:

- Temperatura  
- Umidade  
- Luminosidade  
- “Nível de atividade / ruído” (simulado pelo sensor ultrassônico HC-SR04)

Ao final do expediente, o usuário recebe uma **nota de 0 a 10**, onde:

- **0 a 3.9** → ambiente excelente  
- **4 a 6.9** → ambiente moderado  
- **7 a 10** → ambiente crítico  

Após isso, o trabalhador acessa o site ReCode e vê **profissões do futuro** recomendadas para sua área.

---

## 🖥️ Simulação no Wokwi

**Abrir projeto no Wokwi:**  
https://wokwi.com/projects/447606817291632641

> Observação: sensores no simulador nem sempre retornam valores reais.

---

## 🔗 Site Oficial ReCode

Repositório e página do projeto:  
https://github.com/GS-Global-Solution/Global-Solution---2025.git


---

## 🔌 Tabela de Conexões (Mapeamento de Pinos)

### 📟 LCD I2C

| Componente | Pino Arduino |
|-----------|---------------|
| VCC | 5V |
| GND | GND |
| SDA | SDA (A4) |
| SCL | SCL (A5) |

---

### 🎛️ Keypad 4×4

| Linha/Coluna | Pino Arduino |
|--------------|--------------|
| R1 | D7 |
| R2 | D6 |
| R3 | D5 |
| R4 | D4 |
| C1 | D3 |
| C2 | D2 |
| C3 | D1 |
| C4 | D0 |

---

### 🌡️ DHT22 – Temperatura e Umidade

| Pino | Conexão |
|------|---------|
| VCC | 5V |
| GND | GND |
| DATA | D8 |
| NC | — |

> Na versão física, o DHT22 pode ser substituído pelo **DHT11**.

---

### ☀️ LDR – Sensor de Luminosidade

| Pino | Conexão |
|------|---------|
| LDR → A0 | A0 |
| Resistor → GND | GND |
| Outro lado do LDR | 5V |

---

### 🔊 “Som” – Simulado com HC-SR04

| Pino | Conexão |
|------|---------|
| VCC | 5V |
| GND | GND |
| TRIG | D9 |
| ECHO | A1 |

> Futuramente poderá ser trocado por um **sensor real de som** (KY-037, KY-038 ou MAX9814).

---

### 🔔 Buzzer e LEDs

| Componente | Pino |
|-----------|------|
| Buzzer | D13 |
| LED Verde | D10 |
| LED Amarelo | D11 |
| LED Vermelho | D12 |

---

## 📊 Como a Nota é Calculada

Cada variável gera uma nota entre **0 (ótimo)** e **10 (ruim)**:

### Temperatura
- 22°C → 0  
- 40°C → 10

### Umidade
- 40% → 0  
- 80% → 10

### Luminosidade
- 0 → 0  
- 1023 → 10

### “Som” (simulado por distância)
- 60 cm → 0 (calmo)  
- 2 cm → 10 (super movimentado)

Média final:

```
notaFinal = (temp + umid + luz + som) / 4
```

---

## 🕒 Temporizador

- Inicia após a escolha do ambiente  
- Mostra horas:minutos:segundos  
- Coleta os sensores continuamente  
- Finaliza quando usuário pressiona **#**

---

## 🎭 Brincadeira de “Setor Suspeito”

Após a nota final, o sistema mostra uma mensagem divertida com base no setor e na nota:

Exemplos:

- Restaurante → "Cozinha?"  
- Escritório → "Atendimento?"  
- Indústria → "Máquinas?"  
- Hospital → "Trauma?"  
- Comércio → "Promoção?"

---

## ⚠️ Limitações do Wokwi

- DHT22 retorna valores incorretos com frequência  
- HC-SR04 oscila bastante  
- LDR gera valores muito baixos  
- Portanto, notas podem sair **exageradamente baixas**

No **hardware físico**, tudo funciona corretamente.

---

## 🔮 Melhorias Futuros – Versão Física

- Substituir ultrassônico por sensor de som real  
- Trocar DHT22 por DHT11  
- Adicionar sensor PIR (movimento)  
- Usar EEPROM ou cartão SD para logs  
- Envio dos dados via API para o site ReCode

---

## 🧭 Como Utilizar

1. Ligue o Arduino  
2. Aguarde a animação inicial  
3. Escolha o ambiente usando o teclado  
4. Confirme com **#**  
5. Deixe o sistema coletando dados  
6. Para finalizar, pressione **#**  
7. Veja sua nota e o LED indicador  
8. Leia o “setor suspeito”  
9. Acesse o site ReCode e consulte sua profissão recomendada  

---

## 🏁 Conclusão

O dispositivo ReCode demonstra:

- Análise de ambiente real  
- Auxílio à capacitação profissional  
- Interação simples e intuitiva  
- Forte possibilidade de expansão tecnológica  

