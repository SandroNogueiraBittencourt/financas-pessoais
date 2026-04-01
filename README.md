# 📘 ADR - Architecture Decision Record

## Sistema de Controle de Finanças Pessoais


## 📌 ADR 001 — Escolha de Arquitetura Híbrida (C + Go)

### Status

Aprovado

### Contexto

O sistema tem como objetivo gerenciar finanças pessoais, incluindo:

- Entradas (salário, rendimentos, extras)

- Saídas fixas e variáveis

- Cálculo de saldo (superávit/déficit)

Era necessário escolher uma arquitetura que fosse:

- Performática

- Simples de executar localmente

- Didática (para aprendizado e portfólio)

- Modular (separação de responsabilidades)


### Decisão

Foi adotada uma **arquitetura híbrida**, composta por:

- **Backend em C**

  - Processamento de dados financeiros

  - Persistência em arquivo binário

  - API HTTP

- **Frontend em Go**

  - Interface web

  - Renderização HTML

  - Proxy de requisições para o backend


### Justificativa

#### Backend em C

- Alta performance

- Controle de memória

- Baixo overhead

#### Frontend em Go

- Facilidade para criação de APIs

- Integração HTTP simples

- Uso do Gin para produtividade


### Consequências

#### Positivas

- Separação clara de responsabilidades

- Sistema leve e rápido

- Boa base para portfólio

#### Negativas

- Duas linguagens diferentes

- Debug mais complexo


## 📌 ADR 002 — Comunicação via HTTP REST

### Status

Aprovado

### Decisão

Uso de API REST via HTTP.

### Endpoints

- `GET /api/resumo`

- `POST /api/transacao`

### Justificativa

- Simples

- Testável com curl/Postman

- Desacoplamento entre frontend e backend


## 📌 ADR 003 — Persistência em Arquivo Binário

### Status

Aprovado

### Decisão

Uso de arquivo `financas.dat`

### Justificativa

- Simples

- Sem dependência de banco

- Portável

### Consequências

- Baixa escalabilidade

- Difícil inspeção manual


## 📌 ADR 004 — Servidor HTTP em C

### Status

Aprovado

### Decisão

Uso de biblioteca leve para HTTP

### Justificativa

- Baixo consumo de recursos

- Controle total da API


## 📌 ADR 005 — Frontend com Gin (Go)

### Status

Aprovado

### Decisão

Uso do framework Gin

### Justificativa

- Simples e rápido

- Boa documentação

- Suporte a templates


## 📌 ADR 006 — Separação de Portas

### Status

Aprovado

### Decisão

- Backend: `9090`

- Frontend: `3000`

### Justificativa

- Evita conflitos

- Facilita debug


## 📌 ADR 007 — Uso de CORS Aberto

### Status

Aprovado

### Decisão

```
`Access-Control-Allow-Origin: \*`
```

### Justificativa

- Facilita desenvolvimento local

### Observação

Não recomendado para produção.


## 📊 Arquitetura Geral

```
`\[ Browser \]`

`     ↓`

`\[ Frontend Go :3000 \]`

`     ↓ HTTP`

`\[ Backend C :9090 \]`

`     ↓`

`\[ financas.dat \]`
```


## 🚀 Evoluções Futuras

- Banco de dados (SQLite)

- Autenticação de usuários

- Dashboard com gráficos

- API REST completa (CRUD)

- Docker


## 📌 Conclusão

A arquitetura adotada atende aos objetivos de:

- Simplicidade

- Performance

- Modularidade

- Valor educacional

O sistema está preparado para evoluções futuras sem necessidade de reestruturação completa.

