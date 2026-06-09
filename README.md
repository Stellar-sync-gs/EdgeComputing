# Stellar Sync - Painel de Alertas Orbitais

## Descrição do projeto

Stellar Sync é um sistema integrado de gestão de tráfego orbital desenvolvido como resposta ao problema crescente de congestionamento espacial. Hoje, mais de 45.700 objetos rastreáveis orbitam a Terra — satélites ativos, inativos, fragmentos de foguetes e detritos de colisões passadas. Sem coordenação entre operadoras, mais de 1.000 avisos de colisão são emitidos por dia, e os satélites realizam manobras de desvio desnecessárias que consomem combustível e reduzem sua vida útil.

O sistema é composto por três camadas complementares: um módulo Python para análise orbital e detecção de risco, um painel físico em Arduino para alertas em tempo real, e uma interface web para apresentação da solução. Este repositório contém o módulo de alertas físicos, que traduz os níveis de risco calculados pelo sistema central em sinais visuais e sonoros para operadores de monitoramento.

## Objetivo da solução

Demonstrar como dados de risco orbital podem ser comunicados em tempo real por meio de um painel de alertas físico, reduzindo o tempo de resposta e auxiliando na tomada de decisão para evitar colisões entre satélites e detritos espaciais. O painel representa a camada de comunicação do Stellar Sync: transforma uma análise computacional em informação imediata e acessível para quem opera o monitoramento.

## Componentes utilizados

| Componente       | Quantidade | Pino   | Função                                         |
|------------------|------------|--------|------------------------------------------------|
| Arduino Uno      | 1          | —      | Microcontrolador principal                     |
| LED Verde        | 1          | D2     | Indicador de risco baixo                       |
| LED Amarelo      | 1          | D3     | Indicador de risco médio                       |
| LED Vermelho     | 1          | D4     | Indicador de risco crítico                     |
| Buzzer           | 1          | D5     | Alerta sonoro em situação crítica              |
| Display LCD 16x2 | 1          | D7–D12 | Exibe informações do satélite e da aproximação |
| Potenciômetro    | 1          | A0     | Simula a entrada de dados de risco orbital     |

A biblioteca LiquidCrystal.h, nativa da Arduino IDE, é utilizada para controle do display LCD. Nenhuma biblioteca externa é necessária.

## Funcionamento

O potenciômetro simula a entrada de dados de risco provenientes do módulo de análise orbital em Python. A cada iteração do loop principal, o sistema lê o valor analógico do potenciômetro (0–1023), classifica o nível de risco e aciona os componentes correspondentes.

| Valor do sensor | Nível de risco | LED ativo | Buzzer | Distância simulada | Tempo para colisão |
|-----------------|----------------|-----------|--------|--------------------|--------------------|
| > 700           | BAIXO          | Verde     | OFF    | 850 km             | 12 min             |
| 301 – 700       | MEDIO          | Amarelo   | OFF    | 400 km             | 5 min              |
| <= 300          | CRITICO        | Vermelho  | ON     | 50 km              | 30 seg             |

Para cada nível de risco, o display LCD alterna entre duas telas com intervalo de 2 segundos:

- Tela 1: nome do satélite monitorado e o nível de risco atual
- Tela 2: distância entre os objetos e o tempo estimado até a colisão

Em risco crítico, o buzzer é acionado continuamente junto ao LED vermelho, sinalizando necessidade de ação imediata. Em uma integração real com o módulo Python, o potenciômetro seria substituído por comunicação serial, recebendo os valores de risco calculados a partir de trajetórias orbitais reais.

## Estrutura do circuito

O circuito é organizado da seguinte forma:

**LEDs de status**
- LED Verde no pino D2: aceso quando o risco é baixo
- LED Amarelo no pino D3: aceso quando o risco é médio
- LED Vermelho no pino D4: aceso quando o risco é crítico
- Apenas um LED permanece aceso por vez; os demais são desligados

**Alerta sonoro**
- Buzzer no pino D5: acionado somente em risco crítico, junto ao LED vermelho

**Display LCD 16x2**
- Conectado nos pinos D7 (RS), D8 (Enable) e D9–D12 (dados D4–D7)
- Inicializado com lcd.begin(16, 2) para 16 colunas e 2 linhas
- Atualizado a cada 2 segundos alternando entre as telas de status

**Entrada de dados simulada**
- Potenciômetro no pino analógico A0
- Leitura feita com analogRead(A0) a cada ciclo do loop

## Instruções de execução

### Simulação no Tinkercad

1. Acesse o link da simulação: https://www.tinkercad.com/things/9TnvCbn9AVI-simulacao-aviso-de-colisao?sharecode=hgJZdrbqCNmmBG-8nEWi-sxbrs8WewHYlegK5Y7McZU
2. Clique em "Iniciar Simulação"
3. Gire o potenciômetro para alternar entre os níveis de risco e observar o comportamento do painel

### Execução física

1. Monte o circuito conforme a estrutura de pinos descrita acima
2. Abra o arquivo painel_alertas.ino na Arduino IDE (versão 1.8 ou superior)
3. Verifique se a biblioteca LiquidCrystal está disponível em Sketch > Incluir Biblioteca
4. Conecte o Arduino Uno ao computador via cabo USB
5. Selecione a porta correta em Ferramentas > Porta
6. Clique em "Carregar" para fazer o upload do código
7. Ajuste o potenciômetro para simular os diferentes níveis de risco

## Estrutura do repositório

```
stellar-sync/
├── arduino/
│   └── painel_alertas.ino      # Codigo do painel de alertas
├── python/
│   └── stellar_sync.py         # Sistema de analise orbital
├── web/
│   ├── index.html              # Landing page
│   ├── style.css
│   └── script.js
└── README.md
```

## Contexto e ODS

O Stellar Sync foi desenvolvido para o Global Solution da FIAP, respondendo ao desafio de sustentabilidade espacial. A janela de segurança sem controle orbital caiu de 121 dias em 2018 para apenas 2,8 dias em 2025. Sem coordenação entre operadoras, o risco de atingir o efeito Kessler — uma cascata irreversível de colisões que tornaria órbitas inteiras inutilizáveis — aumenta a cada ano.

O projeto contribui com os seguintes Objetivos de Desenvolvimento Sustentável da ONU:

- ODS 9: Industria, Inovacao e Infraestrutura
- ODS 11: Cidades e Comunidades Sustentaveis
- ODS 13: Acao Climatica

## Integrantes

- Beatriz Soares Salve- RM568791
- Estela Mariano da Silva- RM569513
- Gabriela Correa Pinon Labrada - RM5698449

Alunas do 1º ano de Engenharia de Software — FIAP