# Análise de Requisitos – Sistema de Gerenciamento Scrum

**Disciplina:** Técnicas de Programação 1  
**Trabalho:** TP1  
**Matrícula:** 222025262

---

## 1. Visão Geral do Sistema

O sistema implementa um gerenciador de projetos baseado na metodologia Scrum.
Permite que equipes criem projetos, planejem sprints e acompanhem histórias de
usuário através de um ciclo de vida com estados definidos.

### Metodologia Scrum (contexto)
- **Projeto**: Conjunto de trabalho a ser realizado em um período
- **Sprint**: Iteração curta (1 a 4 semanas) com objetivo definido
- **História de Usuário**: Funcionalidade descrita do ponto de vista do usuário
- **Quadro Kanban**: "A FAZER" → "FAZENDO" → "FEITO"

---

## 2. Atores / Papéis do Sistema

| Papel | Responsabilidades |
|-------|-------------------|
| **MESTRE SCRUM** | Gerencia projetos e planos de sprint; facilita o processo Scrum |
| **PROPRIETARIO DE PRODUTO** | Cria, prioriza e exclui histórias de usuário; define o backlog |
| **DESENVOLVEDOR** | Visualiza tudo; atualiza estado e estimativa das histórias |

---

## 3. Entidades do Sistema

| Entidade | Chave Primária | Atributos |
|----------|----------------|-----------|
| **Pessoa** | Email | Nome, Senha, Papel |
| **Projeto** | Codigo | Nome, Data Inicio, Data Termino |
| **PlanoDeSprint** | Codigo | Objetivo, Capacidade (Tempo) |
| **HistoriaDeUsuario** | Codigo | Titulo, Papel, Acao, Valor, Estimativa, Prioridade, Estado |

---

## 4. Domínios do Sistema

| Domínio | Regra de Validação |
|---------|-------------------|
| **Codigo** | Exatamente 5 chars: 2 letras maiúsculas + 3 dígitos (ex: AB123) |
| **Data** | Formato DD/MM/AAAA, datas válidas, ano entre 2000 e 2999 |
| **Email** | local@domínio, local ≤ 64 chars, domínio ≤ 255 chars |
| **Estado** | Enum: "A FAZER", "FAZENDO", "FEITO" |
| **Nome** | 1 a 10 chars, apenas letras e espaços, sem espaço no início/fim |
| **Papel** | Enum: "DESENVOLVEDOR", "MESTRE SCRUM", "PROPRIETARIO DE PRODUTO" |
| **Prioridade** | Enum: "ALTA", "MEDIA", "BAIXA" |
| **Senha** | 6 chars, ≥1 maiúscula, ≥1 minúscula, ≥1 dígito, sem sequências |
| **Tempo** | Inteiro de 1 a 365 |
| **Texto** | 1 a 40 chars, letras/dígitos/vírgula/ponto/espaço, sem dupla pontuação |

---

## 5. Requisitos Funcionais

### 5.1 Tabela de Funcionalidades × Entidades × Papéis

| # | Funcionalidade | Entidade | Papel(is) Autorizado(s) |
|---|----------------|----------|------------------------|
| RF01 | Autenticar (Login) | Pessoa | Público (não logado) |
| RF02 | Cadastrar Usuário | Pessoa | Público (não logado) |
| RF03 | Visualizar Perfil | Pessoa | Próprio usuário |
| RF04 | Editar Perfil (nome, senha, papel) | Pessoa | Próprio usuário |
| RF05 | Excluir Conta | Pessoa | Próprio usuário |
| RF06 | Criar Projeto | Projeto | MESTRE SCRUM |
| RF07 | Visualizar Projeto | Projeto | Todos logados |
| RF08 | Editar Projeto | Projeto | MESTRE SCRUM |
| RF09 | Excluir Projeto | Projeto | MESTRE SCRUM |
| RF10 | Criar Plano de Sprint | PlanoDeSprint | MESTRE SCRUM |
| RF11 | Visualizar Plano de Sprint | PlanoDeSprint | Todos logados |
| RF12 | Editar Plano de Sprint | PlanoDeSprint | MESTRE SCRUM |
| RF13 | Excluir Plano de Sprint | PlanoDeSprint | MESTRE SCRUM |
| RF14 | Criar História de Usuário | HistoriaDeUsuario | PROPRIETARIO DE PRODUTO |
| RF15 | Visualizar História de Usuário | HistoriaDeUsuario | Todos logados |
| RF16 | Editar História de Usuário | HistoriaDeUsuario | Todos logados |
| RF17 | Excluir História de Usuário | HistoriaDeUsuario | PROPRIETARIO DE PRODUTO |
| RF18 | Associar História a Sprint | HistoriaDeUsuario | Todos logados |
| RF19 | Validar domínio Codigo | Código | Sistema |
| RF20 | Validar domínio Data | Data | Sistema |
| RF21 | Validar domínio Email | Email | Sistema |
| RF22 | Validar domínio Estado | Estado | Sistema |
| RF23 | Validar domínio Nome | Nome | Sistema |
| RF24 | Validar domínio Senha | Senha | Sistema |
| RF25 | Validar domínios Tempo e Texto | Tempo, Texto | Sistema |

---

## 6. Requisitos Não Funcionais

| # | Requisito | Descrição |
|---|-----------|-----------|
| RNF01 | Linguagem | C++ padrão (C++14), compatível com Code::Blocks |
| RNF02 | Arquitetura | Em camadas: Domínio → Entidade → Serviço → Apresentação |
| RNF03 | Interface | Textual via cin/cout |
| RNF04 | Persistência | Em memória (sem banco de dados externo) |
| RNF05 | Documentação | Doxygen completo em todas as classes e métodos |
| RNF06 | Tratamento de Erros | Exceções std::invalid_argument em todos os domínios |
| RNF07 | Encapsulamento | Atributos privados, acesso somente via getters/setters |

---

## 7. Regras de Negócio

### Regra 1 – Criação de Projeto por Mestre Scrum
> Um Projeto só pode ser criado por um usuário com Papel = "MESTRE SCRUM".
> O criador torna-se automaticamente o Mestre Scrum responsável pelo projeto.

### Regra 2 – Estado Inicial e Vínculo de História
> (2a) Uma História de Usuário sempre nasce com Estado = "A FAZER",
> independentemente do valor fornecido pelo usuário.  
> (2b) Toda História deve obrigatoriamente estar associada a um Projeto existente no momento da criação.

### Regra 3 – Vínculo Obrigatório do Sprint ao Projeto
> Um Plano de Sprint deve obrigatoriamente ser associado a um Projeto existente
> no momento da criação.

### Regra 4 – Capacidade Total dos Sprints ≤ Duração do Projeto
> A soma das capacidades (em dias) de todos os Planos de Sprint associados a um
> Projeto não pode exceder a duração total do Projeto (diferença em dias entre
> a data de início e a data de término).  
> Esta regra é verificada ao criar ou atualizar um Sprint ou ao atualizar um Projeto.

### Regra 5 – Estimativas das Histórias ≤ Capacidade do Sprint
> A soma das estimativas (em dias) de todas as Histórias de Usuário associadas
> a um Plano de Sprint não pode exceder a capacidade desse Sprint.  
> Esta regra é verificada ao associar uma História a um Sprint e ao atualizar
> a estimativa de uma História já associada.

---

## 8. Restrições de Integridade Referencial

| Associação | Tipo | Obrigatoriedade |
|------------|------|-----------------|
| Projeto → Pessoa (Mestre Scrum) | N:1 | Obrigatória |
| PlanoDeSprint → Projeto | N:1 | Obrigatória |
| HistoriaDeUsuario → Projeto | N:1 | Obrigatória |
| HistoriaDeUsuario → PlanoDeSprint | N:0..1 | Opcional |

---

## 9. Diagrama de Classes (ASCII)

```
+------------------+      cria      +------------------+
|     Pessoa       |<---------------| ServicoPessoa    |
|------------------|                +------------------+
| -email: Email    |
| -nome: Nome      |   responsavel
| -senha: Senha    |<-------+       +------------------+
| -papel: Papel    |        |       |     Projeto      |
+------------------+        |       |------------------|
                            +------>| -codigo: Codigo  |
+------------------+                | -nome: Nome      |
| PlanoDeSprint    |  pertence a    | -inicio: Data    |
|------------------|<---------------| -termino: Data   |
| -codigo: Codigo  |                +------------------+
| -objetivo: Texto |                        |
| -capacidade:Tempo|                   tem N sprints
+------------------+
        |
        | contem N historias
        v
+----------------------+
|  HistoriaDeUsuario   |
|----------------------|
| -codigo: Codigo      |
| -titulo: Texto       |
| -papel: Texto        |
| -acao: Texto         |
| -valor: Texto        |
| -estimativa: Tempo   |
| -prioridade:Prioridade|
| -estado: Estado      |
+----------------------+
```

---

## 10. Arquitetura em Camadas

```
┌─────────────────────────────────────────────────────┐
│              CAMADA DE APRESENTAÇÃO                 │
│  CtrlApresentacaoControle                           │
│  CtrlApresentacaoAutenticacao                       │
│  CtrlApresentacaoPessoa                             │
│  CtrlApresentacaoProjeto                            │
│  CtrlApresentacaoPlanoDeSprint                      │
│  CtrlApresentacaoHistoriaDeUsuario                  │
├─────────────────────────────────────────────────────┤
│              INTERFACES (Contratos)                 │
│  IServicoPessoa  IServicoProjeto                    │
│  IServicoPlanoDeSprint  IServicoHistoriaDeUsuario   │
├─────────────────────────────────────────────────────┤
│              CAMADA DE SERVIÇO                      │
│  ServicoPessoa  ServicoProjeto                      │
│  ServicoPlanoDeSprint  ServicoHistoriaDeUsuario     │
│  (BD::namespace – armazenamento em memória)         │
├─────────────────────────────────────────────────────┤
│              CAMADA DE ENTIDADE                     │
│  Pessoa  Projeto  PlanoDeSprint  HistoriaDeUsuario  │
├─────────────────────────────────────────────────────┤
│              CAMADA DE DOMÍNIO                      │
│  Codigo Data Email Estado Nome                      │
│  Papel Prioridade Senha Tempo Texto                 │
└─────────────────────────────────────────────────────┘
```
