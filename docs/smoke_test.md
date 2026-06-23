# Plano de Teste Fumaça – Sistema Scrum TP1

**Disciplina:** Técnicas de Programação 1  
**Matrícula:** 222025262

---

## Objetivo

Verificar que todas as 25 funcionalidades do sistema funcionam corretamente
em pelo menos um caso de sucesso cada, de forma sequencial e reproduzível.

---

## Pré-condições

- Sistema compilado e executável disponível (`app.exe`)
- Sistema iniciado; usuário admin pré-cadastrado automaticamente:
  - Email: `admin@admin` | Senha: `Admin1` | Papel: `MESTRE SCRUM`

---

## Roteiro de Execução

### PARTE 1 – Autenticação e Cadastro (RF01, RF02)

| # | Caso de Teste | Entrada | Resultado Esperado |
|---|---------------|---------|-------------------|
| CT01 | **RF02 – Cadastrar usuário** | Na tela inicial, escolha `2`. Email: `po@scrum`, Nome: `Ana`, Senha: `Ab1Cd2`, Papel: `PROPRIETARIO DE PRODUTO` | "Usuario cadastrado com sucesso!" |
| CT02 | **RF01 – Login com Mestre Scrum** | Na tela inicial, escolha `1`. Email: `admin@admin`, Senha: `Admin1` | "Login realizado com sucesso! Bem-vindo, Admin." |

---

### PARTE 2 – Gerenciamento de Projeto (RF06–RF09)

| # | Caso de Teste | Entrada | Resultado Esperado |
|---|---------------|---------|-------------------|
| CT03 | **RF06 – Criar Projeto** | Menu `2` → `1`. Código: `PR001`, Nome: `Sistema X`, Início: `01/01/2026`, Término: `30/01/2026` | "Projeto criado com sucesso! (Regra 1)" |
| CT04 | **RF07 – Visualizar Projeto** | Menu `2` → `2`. Código: `PR001` | Exibe nome, datas de início e término |
| CT05 | **RF08 – Editar Projeto** | Menu `2` → `3`. Código: `PR001`, Nome: `Sistema Y`, Início: `01/01/2026`, Término: `30/01/2026` | "Projeto atualizado com sucesso!" |

---

### PARTE 3 – Gerenciamento de Sprint (RF10–RF13)

| # | Caso de Teste | Entrada | Resultado Esperado |
|---|---------------|---------|-------------------|
| CT06 | **RF10 – Criar Sprint** | Menu `3` → `1`. Código: `SP001`, Projeto Pai: `PR001`, Objetivo: `Fase inicial`, Capacidade: `15` | "Plano de Sprint criado com sucesso! (Regras 3 e 4)" |
| CT07 | **RF11 – Visualizar Sprint** | Menu `3` → `2`. Código: `SP001` | Exibe objetivo e capacidade |
| CT08 | **RF12 – Editar Sprint** | Menu `3` → `3`. Código: `SP001`, Objetivo: `Refatoracao`, Capacidade: `20` | "Plano de Sprint atualizado com sucesso!" |
| CT09 | **Validar Regra 4 – Sprint excede duração** | Menu `3` → `1`. Código: `SP002`, Projeto: `PR001`, Capacidade: `100` | "[ERRO] Capacidade excede duração do projeto" |

---

### PARTE 4 – Logout e Login como P.O. (RF01)

| # | Caso de Teste | Entrada | Resultado Esperado |
|---|---------------|---------|-------------------|
| CT10 | **Logout e Login como P.O.** | Menu → `5` (Logout). Tela inicial → `1`, Email: `po@scrum`, Senha: `Ab1Cd2` | "Login realizado com sucesso! Bem-vindo, Ana." |

---

### PARTE 5 – Gerenciamento de Histórias (RF14–RF18)

| # | Caso de Teste | Entrada | Resultado Esperado |
|---|---------------|---------|-------------------|
| CT11 | **RF14 – Criar História** | Menu `4` → `1`. Código: `HU001`, Projeto: `PR001`, Título: `Tela Login`, Papel: `Cliente`, Ação: `Autenticar`, Valor: `Seguranca`, Estimativa: `10`, Prioridade: `ALTA` | "Historia criada... Estado: 'A FAZER'. (Regra 2)" |
| CT12 | **RF15 – Visualizar História** | Menu `4` → `2`. Código: `HU001` | Exibe todos os dados; Estado = "A FAZER" |
| CT13 | **RF16 – Editar História** | Menu `4` → `4`. Código: `HU001`, mesmo dados, Prioridade: `MEDIA`, Estado: `FAZENDO` | "Historia atualizada com sucesso!" |
| CT14 | **RF18 – Associar a Sprint** | Menu `4` → `5`. História: `HU001`, Sprint: `SP001` | "Historia associada ao Sprint com sucesso! (Regras 4 e 5)" |
| CT15 | **Validar Regra 5 – Estimativa excede capacidade** | Editar `HU001` com estimativa `25` (SP001 tem 20 dias) | "[ERRO] Estimativa excede capacidade do Sprint (Regra 5)" |
| CT16 | **RF17 – Excluir História** | Menu `4` → `3`. Código: `HU001` | "Historia excluida com sucesso." |

---

### PARTE 6 – Gerenciamento de Perfil (RF03–RF05)

| # | Caso de Teste | Entrada | Resultado Esperado |
|---|---------------|---------|-------------------|
| CT17 | **RF03/RF04 – Ver e Editar Perfil** | Menu `1` → `1`. Novo Nome: `Ana P`, Nova Senha: `Ab1Cd2`, Novo Papel: `PROPRIETARIO DE PRODUTO` | "Dados atualizados com sucesso!" |
| CT18 | **RF05 – Excluir Conta** | Menu `1` → `2`. Confirmar com `S` | "Conta excluída com sucesso." |

---

### PARTE 7 – Finalização (login como admin e limpeza)

| # | Caso de Teste | Entrada | Resultado Esperado |
|---|---------------|---------|-------------------|
| CT19 | **Login como admin** | Tela inicial → `1`, Email: `admin@admin`, Senha: `Admin1` | Login com sucesso |
| CT20 | **RF13 – Excluir Sprint** | Menu `3` → `4`. Código: `SP001` | "Plano de Sprint removido com sucesso." |
| CT21 | **RF09 – Excluir Projeto** | Menu `2` → `4`. Código: `PR001` | "Projeto removido com sucesso." |
| CT22 | **Logout** | Menu → `5` | "Sessao encerrada com sucesso." |
| CT23 | **Encerrar sistema** | Tela inicial → `3` | "Sistema encerrado. Ate logo!" |

---

### PARTE 8 – Validações dos Domínios (RF19–RF25)

| # | Caso de Teste | Como verificar | Resultado Esperado |
|---|---------------|----------------|-------------------|
| CT24 | **RF19–RF25 – Testes de domínio** | Executar `testes.exe` | Todos os casos exibem `[PASS]` |
| CT25 | **Validação de formato no cadastro** | Tela inicial → `2`. Email: `invalido` (sem @) | "[ERRO DE VALIDACAO] Email requer um unico '@'..." |

---

## Tabela Resumo dos Resultados

| CT | Funcionalidade | Resultado | Observação |
|----|----------------|-----------|------------|
| CT01 | RF02 – Cadastrar | ☐ PASS / ☐ FAIL | |
| CT02 | RF01 – Login | ☐ PASS / ☐ FAIL | |
| CT03 | RF06 – Criar Projeto | ☐ PASS / ☐ FAIL | |
| CT04 | RF07 – Visualizar Projeto | ☐ PASS / ☐ FAIL | |
| CT05 | RF08 – Editar Projeto | ☐ PASS / ☐ FAIL | |
| CT06 | RF10 – Criar Sprint | ☐ PASS / ☐ FAIL | |
| CT07 | RF11 – Visualizar Sprint | ☐ PASS / ☐ FAIL | |
| CT08 | RF12 – Editar Sprint | ☐ PASS / ☐ FAIL | |
| CT09 | Regra 4 (Sprint excede) | ☐ PASS / ☐ FAIL | |
| CT10 | RF01 – Login como P.O. | ☐ PASS / ☐ FAIL | |
| CT11 | RF14 – Criar História | ☐ PASS / ☐ FAIL | |
| CT12 | RF15 – Visualizar História | ☐ PASS / ☐ FAIL | |
| CT13 | RF16 – Editar História | ☐ PASS / ☐ FAIL | |
| CT14 | RF18 – Associar a Sprint | ☐ PASS / ☐ FAIL | |
| CT15 | Regra 5 (Estimativa excede) | ☐ PASS / ☐ FAIL | |
| CT16 | RF17 – Excluir História | ☐ PASS / ☐ FAIL | |
| CT17 | RF03/RF04 – Perfil | ☐ PASS / ☐ FAIL | |
| CT18 | RF05 – Excluir Conta | ☐ PASS / ☐ FAIL | |
| CT19–CT23 | Encerramento | ☐ PASS / ☐ FAIL | |
| CT24 | RF19–RF25 – Domínios | ☐ PASS / ☐ FAIL | |
| CT25 | Validação inline | ☐ PASS / ☐ FAIL | |

---

## Roteiro para Gravação do Vídeo

1. **[0:00]** Abrir terminal na pasta do projeto e executar `app.exe`
2. **[0:15]** Mostrar tela de boas-vindas e usuário admin cadastrado
3. **[0:30]** CT01 – Cadastrar usuário Proprietário de Produto
4. **[1:00]** CT02 – Login com admin (Mestre Scrum)
5. **[1:20]** CT03 a CT05 – CRUD de Projeto
6. **[2:00]** CT06 a CT09 – CRUD de Sprint + teste Regra 4
7. **[3:00]** CT10 – Logout e login como P.O.
8. **[3:20]** CT11 a CT16 – CRUD de História + testes Regras 2 e 5
9. **[4:30]** CT17 a CT18 – Perfil e exclusão de conta
10. **[5:00]** CT19 a CT23 – Limpeza e encerramento
11. **[5:30]** Abrir terminal novo e executar `testes.exe` (CT24)
12. **[6:00]** Mostrar saída com todos os [PASS]
13. **[6:15]** CT25 – Demonstrar validação de email inválido
14. **[6:30]** Encerramento e conclusão
