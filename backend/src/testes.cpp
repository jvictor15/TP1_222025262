/**
 * @file testes.cpp
 * @brief Testes unitários das classes de Domínio do Sistema Scrum.
 *
 * @details Este arquivo implementa testes unitários para todos os 10 domínios
 *          do sistema. Para cada domínio, são testados:
 *          - Casos de **sucesso**: valores válidos devem ser aceitos sem exceção.
 *          - Casos de **falha**: valores inválidos devem lançar std::invalid_argument.
 *
 *          Para executar: compile separadamente e rode o executável gerado.
 *          Compilação: g++ -std=c++14 -o testes.exe testes.cpp dominios.cpp entidades.cpp
 *
 * @author TP1 – Técnicas de Programação 1
 * @version 1.0
 */

#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>
#include "dominios.hpp"
#include "entidades.hpp"

using namespace std;

// ============================================================================
// INFRAESTRUTURA DE TESTES
// ============================================================================

/// Contador de testes executados
static int totalTestes  = 0;
/// Contador de testes aprovados
static int testesOk     = 0;
/// Contador de testes reprovados
static int testesFalhou = 0;

/// Arquivo de log para os testes
static ofstream logFile;

/**
 * @brief Tenta abrir o arquivo de log em diferentes caminhos relativos prováveis.
 */
static void abrirLog() {
    logFile.open("../logs/testes.log");
    if (!logFile.is_open()) {
        logFile.open("logs/testes.log");
    }
    if (!logFile.is_open()) {
        logFile.open("../../logs/testes.log");
    }
}

/**
 * @brief Imprime uma mensagem na saída padrão e grava no arquivo de log.
 */
static void print(const string& msg) {
    cout << msg;
    if (logFile.is_open()) {
        logFile << msg;
    }
}

/**
 * @brief Reporta o resultado de um teste unitário.
 * @param nome     Nome descritivo do teste.
 * @param passou   true se o teste passou, false se falhou.
 */
static void reportar(const string& nome, bool passou) {
    totalTestes++;
    if (passou) {
        testesOk++;
        print("  [PASS] " + nome + "\n");
    } else {
        testesFalhou++;
        print("  [FAIL] " + nome + "\n");
    }
}

/**
 * @brief Testa se um valor de domínio (string) é aceito sem exceção.
 * @tparam T   Tipo do domínio com método setValor(const string&).
 * @param nome Nome descritivo do teste.
 * @param val  Valor a ser testado.
 */
template<typename T>
static void testarSucesso(const string& nome, const string& val) {
    T dom;
    bool passou = false;
    try {
        dom.setValor(val);
        passou = true;
    } catch (...) {
        passou = false;
    }
    reportar(nome, passou);
}

/**
 * @brief Testa se um valor de domínio (string) lança std::invalid_argument.
 * @tparam T   Tipo do domínio com método setValor(const string&).
 * @param nome Nome descritivo do teste.
 * @param val  Valor que deve ser rejeitado.
 */
template<typename T>
static void testarFalha(const string& nome, const string& val) {
    T dom;
    bool passou = false;
    try {
        dom.setValor(val);
        passou = false; // Deveria ter lançado exceção
    } catch (const invalid_argument&) {
        passou = true;  // Exceção esperada
    } catch (...) {
        passou = false;
    }
    reportar(nome, passou);
}

// ============================================================================
// TESTES: Codigo
// ============================================================================

/**
 * @brief Executa todos os testes do domínio Codigo.
 *
 * @details Regra: Exatamente 5 chars; primeiras 2 = maiúsculas; últimas 3 = dígitos.
 */
static void testarCodigo() {
    print("\n--- DOMINIO: Codigo ---\n");
    testarSucesso<Codigo>("Codigo valido: AB123",             "AB123");
    testarSucesso<Codigo>("Codigo valido: PR001",             "PR001");
    testarSucesso<Codigo>("Codigo valido: SP099",             "SP099");
    testarFalha<Codigo>  ("Codigo invalido: minusculas ab123","ab123");
    testarFalha<Codigo>  ("Codigo invalido: curto AB12",      "AB12");
    testarFalha<Codigo>  ("Codigo invalido: longo AB1234",    "AB1234");
    testarFalha<Codigo>  ("Codigo invalido: sem letras 12345","12345");
    testarFalha<Codigo>  ("Codigo invalido: so letras ABCDE", "ABCDE");
    testarFalha<Codigo>  ("Codigo invalido: especial AB1!3",  "AB1!3");
    testarFalha<Codigo>  ("Codigo invalido: vazio",           "");
}

// ============================================================================
// TESTES: Data
// ============================================================================

/**
 * @brief Executa todos os testes do domínio Data.
 *
 * @details Regra: DD/MM/AAAA válido com ano entre 2000 e 2999, incluindo bissextos.
 */
static void testarData() {
    print("\n--- DOMINIO: Data ---\n");
    testarSucesso<Data>("Data valida: 01/01/2026",               "01/01/2026");
    testarSucesso<Data>("Data valida: 29/02/2024 (bissexto)",    "29/02/2024");
    testarSucesso<Data>("Data valida: 31/12/2999",               "31/12/2999");
    testarSucesso<Data>("Data valida: 01/01/2000",               "01/01/2000");
    testarFalha<Data>  ("Data invalida: 29/02/2023 (n bissexto)","29/02/2023");
    testarFalha<Data>  ("Data invalida: 32/01/2026",             "32/01/2026");
    testarFalha<Data>  ("Data invalida: 00/01/2026",             "00/01/2026");
    testarFalha<Data>  ("Data invalida: 01/13/2026",             "01/13/2026");
    testarFalha<Data>  ("Data invalida: ano 1999",               "01/01/1999");
    testarFalha<Data>  ("Data invalida: ano 3000",               "01/01/3000");
    testarFalha<Data>  ("Data invalida: formato errado",         "2026-01-01");
}

// ============================================================================
// TESTES: Email
// ============================================================================

/**
 * @brief Executa todos os testes do domínio Email.
 *
 * @details Regra: local@domínio; local ≤ 64 chars; domínio ≤ 255 chars.
 */
static void testarEmail() {
    print("\n--- DOMINIO: Email ---\n");
    testarSucesso<Email>("Email valido: joao@email.com",     "joao@email.com");
    testarSucesso<Email>("Email valido: admin@admin",        "admin@admin");
    testarSucesso<Email>("Email valido: po@scrum.org",       "po@scrum.org");
    testarFalha<Email>  ("Email invalido: sem arroba",       "semArroba");
    testarFalha<Email>  ("Email invalido: duplo arroba",     "a@@b.com");
    testarFalha<Email>  ("Email invalido: local vazio",      "@dominio.com");
    testarFalha<Email>  ("Email invalido: dominio vazio",    "local@");
    testarFalha<Email>  ("Email invalido: char especial",    "lo!cal@dom.com");
}

// ============================================================================
// TESTES: Estado
// ============================================================================

/**
 * @brief Executa todos os testes do domínio Estado.
 *
 * @details Regra: Somente "A FAZER", "FAZENDO" ou "FEITO".
 */
static void testarEstado() {
    print("\n--- DOMINIO: Estado ---\n");
    testarSucesso<Estado>("Estado valido: A FAZER",           "A FAZER");
    testarSucesso<Estado>("Estado valido: FAZENDO",           "FAZENDO");
    testarSucesso<Estado>("Estado valido: FEITO",             "FEITO");
    testarFalha<Estado>  ("Estado invalido: a fazer (lower)", "a fazer");
    testarFalha<Estado>  ("Estado invalido: DONE",            "DONE");
    testarFalha<Estado>  ("Estado invalido: vazio",           "");
    testarFalha<Estado>  ("Estado invalido: EM PROGRESSO",    "EM PROGRESSO");
}

// ============================================================================
// TESTES: Nome
// ============================================================================

/**
 * @brief Executa todos os testes do domínio Nome.
 *
 * @details Regra: 1 a 10 chars; apenas letras e espaços; sem espaço no início/fim.
 */
static void testarNome() {
    print("\n--- DOMINIO: Nome ---\n");
    testarSucesso<Nome>("Nome valido: Joao",             "Joao");
    testarSucesso<Nome>("Nome valido: Ana Paula",        "Ana Paula");
    testarSucesso<Nome>("Nome valido: Admin",            "Admin");
    testarFalha<Nome>  ("Nome invalido: vazio",          "");
    testarFalha<Nome>  ("Nome invalido: mais de 10",     "NomeMuitoLong");
    testarFalha<Nome>  ("Nome invalido: com digito",     "Ana2");
    testarFalha<Nome>  ("Nome invalido: espaco inicio",  " Ana");
    testarFalha<Nome>  ("Nome invalido: espaco fim",     "Ana ");
    testarFalha<Nome>  ("Nome invalido: char especial",  "Jo@o");
}

// ============================================================================
// TESTES: Papel
// ============================================================================

/**
 * @brief Executa todos os testes do domínio Papel.
 *
 * @details Regra: Somente "DESENVOLVEDOR", "MESTRE SCRUM" ou "PROPRIETARIO DE PRODUTO".
 */
static void testarPapel() {
    print("\n--- DOMINIO: Papel ---\n");
    testarSucesso<Papel>("Papel valido: DESENVOLVEDOR",          "DESENVOLVEDOR");
    testarSucesso<Papel>("Papel valido: MESTRE SCRUM",           "MESTRE SCRUM");
    testarSucesso<Papel>("Papel valido: PROPRIETARIO DE PRODUTO","PROPRIETARIO DE PRODUTO");
    testarFalha<Papel>  ("Papel invalido: desenvolvedor (lower)","desenvolvedor");
    testarFalha<Papel>  ("Papel invalido: ADMIN",                "ADMIN");
    testarFalha<Papel>  ("Papel invalido: vazio",                "");
}

// ============================================================================
// TESTES: Prioridade
// ============================================================================

/**
 * @brief Executa todos os testes do domínio Prioridade.
 *
 * @details Regra: Somente "ALTA", "MEDIA" ou "BAIXA".
 */
static void testarPrioridade() {
    print("\n--- DOMINIO: Prioridade ---\n");
    testarSucesso<Prioridade>("Prioridade valida: ALTA",      "ALTA");
    testarSucesso<Prioridade>("Prioridade valida: MEDIA",     "MEDIA");
    testarSucesso<Prioridade>("Prioridade valida: BAIXA",     "BAIXA");
    testarFalha<Prioridade>  ("Prioridade invalida: alta",    "alta");
    testarFalha<Prioridade>  ("Prioridade invalida: URGENTE", "URGENTE");
    testarFalha<Prioridade>  ("Prioridade invalida: vazio",   "");
}

// ============================================================================
// TESTES: Senha
// ============================================================================

/**
 * @brief Executa todos os testes do domínio Senha.
 *
 * @details Regra: 6 chars; pelo menos 1 maiúscula, 1 minúscula, 1 dígito;
 *          sem letras iguais consecutivas; sem dígitos consecutivos.
 */
static void testarSenha() {
    print("\n--- DOMINIO: Senha ---\n");
    testarSucesso<Senha>("Senha valida: Admin1",           "Admin1");
    testarSucesso<Senha>("Senha valida: Ab1Cd2",           "Ab1Cd2");
    testarSucesso<Senha>("Senha valida: aB1cD2",           "aB1cD2");
    testarFalha<Senha>  ("Senha invalida: sem maiuscula",  "admin1");
    testarFalha<Senha>  ("Senha invalida: sem minuscula",  "ADMIN1");
    testarFalha<Senha>  ("Senha invalida: sem digito",     "AdAdmin");
    testarFalha<Senha>  ("Senha invalida: curta 5 chars",  "Adm1n");
    testarFalha<Senha>  ("Senha invalida: longa 7 chars",  "Admin12");
    testarFalha<Senha>  ("Senha invalida: char especial",  "Admin!");
    testarFalha<Senha>  ("Senha invalida: letras seq AAb1", "AAb1cD");
    testarFalha<Senha>  ("Senha invalida: digitos seq 12", "Ab12cD");
}

// ============================================================================
// TESTES: Tempo
// ============================================================================

/**
 * @brief Executa todos os testes do domínio Tempo.
 *
 * @details Regra: Inteiro de 1 a 365.
 */
static void testarTempo() {
    print("\n--- DOMINIO: Tempo ---\n");
    // Para Tempo, usamos testes diretos pois setValor recebe int
    auto testarTempoSucesso = [](const string& nome, int val) {
        Tempo t;
        bool passou = false;
        try {
            t.setValor(val);
            passou = (t.getValor() == val);
        } catch (...) {}
        reportar(nome, passou);
    };
    auto testarTempoFalha = [](const string& nome, int val) {
        Tempo t;
        bool passou = false;
        try {
            t.setValor(val);
        } catch (const invalid_argument&) {
            passou = true;
        }
        reportar(nome, passou);
    };

    testarTempoSucesso("Tempo valido: 1",   1);
    testarTempoSucesso("Tempo valido: 30",  30);
    testarTempoSucesso("Tempo valido: 365", 365);
    testarTempoFalha  ("Tempo invalido: 0",   0);
    testarTempoFalha  ("Tempo invalido: -1", -1);
    testarTempoFalha  ("Tempo invalido: 366",366);
}

// ============================================================================
// TESTES: Texto
// ============================================================================

/**
 * @brief Executa todos os testes do domínio Texto.
 *
 * @details Regra: 1 a 40 chars; letras, dígitos, vírgula, ponto, espaço;
 *          sem inicio/fim com pontuação ou espaço; sem dupla pontuação.
 */
static void testarTexto() {
    print("\n--- DOMINIO: Texto ---\n");
    testarSucesso<Texto>("Texto valido: Tela de Login",           "Tela de Login");
    testarSucesso<Texto>("Texto valido: Refatoracao modulo 1",    "Refatoracao modulo 1");
    testarSucesso<Texto>("Texto valido: A",                       "A");
    testarFalha<Texto>  ("Texto invalido: vazio",                 "");
    testarFalha<Texto>  ("Texto invalido: espaco inicio",         " inicio");
    testarFalha<Texto>  ("Texto invalido: espaco fim",            "fim ");
    testarFalha<Texto>  ("Texto invalido: ponto inicio",          ".ponto");
    testarFalha<Texto>  ("Texto invalido: duplo espaco",          "dois  espacos");
    testarFalha<Texto>  ("Texto invalido: dupla pontuacao",       "dois..pontos");
    testarFalha<Texto>  ("Texto invalido: char especial @",       "arroba@aqui");
    testarFalha<Texto>  ("Texto invalido: mais de 40 chars",
                         "Este texto tem mais de quarenta caracteres!");
}

// ============================================================================
// TESTES: Entidade Pessoa (integração domínios → entidade)
// ============================================================================

/**
 * @brief Executa testes de integração da entidade Pessoa.
 *
 * @details Verifica que a entidade Pessoa pode ser montada corretamente
 *          a partir de domínios válidos e que os getters retornam os valores corretos.
 */
static void testarPessoa() {
    print("\n--- ENTIDADE: Pessoa (integracao) ---\n");
    bool passou = false;
    try {
        Email e; e.setValor("joao@email.com");
        Nome  n; n.setValor("Joao");
        Senha s; s.setValor("Admin1");
        Papel p; p.setValor("DESENVOLVEDOR");

        Pessoa pessoa;
        pessoa.setEmail(e);
        pessoa.setNome(n);
        pessoa.setSenha(s);
        pessoa.setPapel(p);

        passou = (pessoa.getEmail().getValor() == "joao@email.com") &&
                 (pessoa.getNome().getValor()  == "Joao")           &&
                 (pessoa.getSenha().getValor() == "Admin1")         &&
                 (pessoa.getPapel().getValor() == "DESENVOLVEDOR");
    } catch (...) {
        passou = false;
    }
    reportar("Montar Pessoa com dados validos e verificar getters", passou);
}

// ============================================================================
// FUNÇÃO PRINCIPAL
// ============================================================================

/**
 * @brief Ponto de entrada do programa de testes unitários.
 * @return 0 se todos os testes passaram, 1 se houver falhas.
 */
int main() {
    abrirLog();

    print("\n");
    print("  ╔══════════════════════════════════════════╗\n");
    print("  ║   RELATORIO DE TESTES UNITARIOS – TP1    ║\n");
    print("  ║   Domínios e Entidades                   ║\n");
    print("  ╚══════════════════════════════════════════╝\n");

    // Executar todos os testes de domínio
    testarCodigo();
    testarData();
    testarEmail();
    testarEstado();
    testarNome();
    testarPapel();
    testarPrioridade();
    testarSenha();
    testarTempo();
    testarTexto();

    // Executar testes de entidade (integração)
    testarPessoa();

    // Exibir resumo
    print("\n========================================\n");
    print("  RESUMO FINAL\n");
    print("========================================\n");
    print("  Total de testes : " + to_string(totalTestes) + "\n");
    print("  Aprovados [PASS]: " + to_string(testesOk) + "\n");
    print("  Reprovados [FAIL]: " + to_string(testesFalhou) + "\n");
    print("----------------------------------------\n");

    if (testesFalhou == 0) {
        print("  Resultado: TODOS OS TESTES PASSARAM!\n");
    } else {
        print("  Resultado: ATENCAO – " + to_string(testesFalhou) + " teste(s) falharam!\n");
    }
    print("========================================\n\n");

    if (logFile.is_open()) {
        logFile.close();
    }

    return (testesFalhou == 0) ? 0 : 1;
}
