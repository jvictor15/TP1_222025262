# ScrumDesk – Sistema de Gerenciamento de Projetos Scrum

> **Trabalho Prático 1 · Técnicas de Programação 1 · UnB**  
> Matrícula: `222025262`

Sistema completo de gerenciamento de projetos utilizando a metodologia **Scrum**,
desenvolvido em **C++** (backend) com interface de terminal e uma moderna
**interface web** (frontend) em HTML/CSS/JavaScript puro.

---

## Estrutura do Projeto

```
TP1_222025262/
│
├── README.md                   ← Este arquivo
├── autores.txt                 ← Identificação e instruções
│
├── backend/                    ← Sistema C++ (Camada de Serviço + Apresentação)
│   ├── TP1_222025262.cbp       ← Projeto Code::Blocks
│   ├── Makefile                ← Build alternativo (GNU Make)
│   ├── src/                    ← Código-fonte C++
│   │   ├── dominios.hpp/cpp    ← 10 domínios com validação
│   │   ├── entidades.hpp/cpp   ← 4 entidades do sistema
│   │   ├── interfaces.hpp      ← Contratos de serviço (abstrações)
│   │   ├── servicos.hpp/cpp    ← Implementação das regras de negócio
│   │   ├── apresentacao.hpp/cpp← Interface textual via cin/cout
│   │   ├── main.cpp            ← Ponto de entrada + DI Container
│   │   └── testes.cpp          ← 86 testes unitários dos domínios
│   └── bin/                    ← Executáveis gerados (git-ignored)
│       ├── app.exe
│       └── testes.exe
│
├── frontend/                   ← Interface Web (SPA)
│   ├── index.html              ← Shell HTML da aplicação
│   ├── css/
│   │   └── main.css            ← Design System (glassmorphism, dark theme)
│   ├── js/
│   │   └── main.js             ← SPA completa (domínios + serviços + UI)
│   └── assets/                 ← Ícones e imagens
│
├── docs/                       ← Documentação
│   ├── analise_requisitos.md   ← RF, RNF, regras, diagramas de classes
│   ├── smoke_test.md           ← 25 casos de teste + roteiro de vídeo
│   └── doxygen/                ← HTML gerado pelo Doxygen (após `make docs`)
│       └── html/
│           └── index.html
│
├── configs/                    ← Configurações de ferramentas
│   └── Doxyfile                ← Configuração do Doxygen
│
└── logs/                       ← Logs de execução (git-ignored)
    └── .gitkeep
```

---

## Compilação e Execução

### Pré-requisitos

| Ferramenta | Versão mínima | Uso |
|------------|---------------|-----|
| GCC/G++    | 7.0           | Compilação C++14 |
| Code::Blocks | 20.03      | IDE (opcional) |
| GNU Make   | 3.81          | Build alternativo |
| Doxygen    | 1.9           | Geração de docs |

### Opção 1 – Code::Blocks

1. Abra `backend/TP1_222025262.cbp` no Code::Blocks
2. Selecione o target desejado:
   - **Debug** → sistema principal com símbolos de depuração
   - **Release** → sistema principal otimizado
   - **Testes** → testes unitários dos domínios
3. Pressione `F9` para compilar e executar

### Opção 2 – Linha de Comando (g++ direto)

```bash
# Sistema principal
cd backend
g++ -std=c++14 -Wall -O2 -o bin/app.exe \
    src/dominios.cpp src/entidades.cpp \
    src/servicos.cpp src/apresentacao.cpp src/main.cpp

# Testes unitários
g++ -std=c++14 -Wall -g -o bin/testes.exe \
    src/dominios.cpp src/entidades.cpp src/testes.cpp

# Executar
bin/app.exe
bin/testes.exe
```

### Opção 3 – Makefile

```bash
cd backend
make           # compila app (Release)
make debug     # compila app (Debug)
make testes    # compila + executa 86 testes
make docs      # gera Doxygen HTML
make all       # app + testes + docs
make clean     # remove artefatos
```

---

## Interface Web

Abra o arquivo `frontend/index.html` diretamente no navegador — **nenhum servidor necessário**.

**Credenciais pré-cadastradas:**

| E-mail | Senha | Papel |
|--------|-------|-------|
| `admin@admin` | `Admin1` | Mestre Scrum |
| `po@scrum` | `Ab1Cd2` | Proprietário de Produto |
| `dev@scrum` | `Cd1Ef2` | Desenvolvedor |

---

## Regras de Negócio Implementadas

| # | Regra | Onde |
|---|-------|------|
| R1 | Projeto só pode ser criado por Mestre Scrum | `ServicoProjeto::criar` |
| R2a | História nasce com estado "A FAZER" | `ServicoHistoriaDeUsuario::criar` |
| R2b | História deve estar associada a um Projeto | `ServicoHistoriaDeUsuario::criar` |
| R3 | Sprint deve estar associada a um Projeto existente | `ServicoPlanoDeSprint::criar` |
| R4 | Σ capacidades dos Sprints ≤ duração do Projeto | criar/atualizar Sprint e Projeto |
| R5 | Σ estimativas das Histórias ≤ capacidade do Sprint | associar/atualizar História |

---

## Resultados dos Testes

```
Total de testes : 86
Aprovados [PASS]: 86   ✅
Reprovados [FAIL]: 0
```

---

## Arquitetura

```
┌──────────────────────────────────┐
│        Apresentação (UI)         │  ← cin/cout + Web SPA
├──────────────────────────────────┤
│       Interfaces (Contratos)     │  ← IServico* (abstrações)
├──────────────────────────────────┤
│     Serviço (Business Rules)     │  ← Regras 1–5 + BD em memória
├──────────────────────────────────┤
│        Entidades (Modelo)        │  ← Pessoa, Projeto, Sprint, Historia
├──────────────────────────────────┤
│        Domínios (Validação)      │  ← 10 classes com invariantes
└──────────────────────────────────┘
```