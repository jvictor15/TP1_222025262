/**
 * @file dominios.hpp
 * @brief Declaração das classes de Domínio do Sistema de Gerenciamento Scrum.
 *
 * @details Este arquivo define as 10 classes de domínio que encapsulam
 *          os dados primitivos do sistema com regras de validação rigorosas.
 *          Cada domínio lança std::invalid_argument se o valor fornecido
 *          violar as regras de formato ou semântica.
 *
 *          Domínios implementados:
 *          - Codigo, Data, Email, Estado, Nome, Papel, Prioridade, Senha, Tempo, Texto
 *
 * @author TP1 – Técnicas de Programação 1
 * @version 1.0
 */

// dominios.hpp
#ifndef DOMINIOS_HPP
#define DOMINIOS_HPP

#include <string>
#include <stdexcept>
#include <cctype>

// ============================================================================
// DOMÍNIO: Codigo
// ============================================================================

/**
 * @brief Representa um código identificador único no sistema.
 *
 * @details O código segue o formato: 2 letras maiúsculas seguidas de 3 dígitos.
 *          É utilizado como chave primária (PK) de Projeto, PlanoDeSprint
 *          e HistoriaDeUsuario.
 *
 * @note Exemplos válidos: "AB123", "PR001", "SP099"
 * @note Exemplos inválidos: "ab123" (minúsculas), "A1234" (só 1 letra), "ABCDE" (sem dígitos)
 */
class Codigo {
private:
    std::string valor; ///< Armazena internamente o código validado.
    /**
     * @brief Valida o formato do código.
     * @param valor String a ser validada.
     * @throw std::invalid_argument Se o formato for inválido.
     */
    void validar(const std::string& valor) const;

public:
    /**
     * @brief Define o valor do Codigo após validação.
     * @param valor String no formato "XX000" (2 maiúsculas + 3 dígitos).
     * @throw std::invalid_argument Se a string não seguir as regras de formato.
     */
    void setValor(const std::string& valor);

    /**
     * @brief Retorna o valor atual do Codigo.
     * @return const std::string& Referência constante ao valor armazenado.
     */
    const std::string& getValor() const { return valor; }
};

// ============================================================================
// DOMÍNIO: Data
// ============================================================================

/**
 * @brief Representa uma data no formato DD/MM/AAAA.
 *
 * @details Valida o formato completo incluindo:
 *          - Separadores '/' nas posições corretas
 *          - Mês entre 01 e 12
 *          - Dia válido para o mês e ano (incluindo anos bissextos)
 *          - Ano entre 2000 e 2999
 *
 * @note Exemplos válidos: "01/01/2026", "29/02/2024" (2024 é bissexto)
 * @note Exemplos inválidos: "29/02/2023" (2023 não é bissexto), "32/01/2026"
 */
class Data {
private:
    std::string valor; ///< Armazena internamente a data validada.
    /**
     * @brief Valida o formato e a semântica da data.
     * @param valor String a ser validada.
     * @throw std::invalid_argument Se a data for inválida.
     */
    void validar(const std::string& valor) const;

public:
    /**
     * @brief Define o valor da Data após validação.
     * @param valor String no formato "DD/MM/AAAA".
     * @throw std::invalid_argument Se a data for inválida, com formato incorreto ou ano fora do limite.
     */
    void setValor(const std::string& valor);

    /**
     * @brief Retorna o valor atual da Data.
     * @return const std::string& Referência constante ao valor armazenado.
     */
    const std::string& getValor() const { return valor; }
};

// ============================================================================
// DOMÍNIO: Email
// ============================================================================

/**
 * @brief Representa um endereço de e-mail válido.
 *
 * @details Formato: local\@dominio, onde:
 *          - A parte local tem no máximo 64 caracteres
 *          - A parte domínio tem no máximo 255 caracteres
 *          - Caracteres permitidos na parte local: alfanuméricos, '.', '_', '-'
 *          - Caracteres permitidos no domínio: alfanuméricos, '.', '-'
 *          - Deve existir exatamente um '@'
 *
 * @note É utilizado como chave primária (PK) da entidade Pessoa.
 * @note Exemplos válidos: "joao@email.com", "admin@admin"
 * @note Exemplos inválidos: "sem-arroba", "duplo@@arroba.com"
 */
class Email {
private:
    std::string valor; ///< Armazena internamente o email validado.
    /**
     * @brief Valida o formato do email.
     * @param valor String a ser validada.
     * @throw std::invalid_argument Se o email for inválido.
     */
    void validar(const std::string& valor) const;

public:
    /**
     * @brief Define o valor do Email após validação.
     * @param valor String representando o endereço de email.
     * @throw std::invalid_argument Se o email tiver mais de um '@', partes excederem limites ou possuir caracteres inválidos.
     */
    void setValor(const std::string& valor);

    /**
     * @brief Retorna o valor atual do Email.
     * @return const std::string& Referência constante ao valor armazenado.
     */
    const std::string& getValor() const { return valor; }
};

// ============================================================================
// DOMÍNIO: Estado
// ============================================================================

/**
 * @brief Representa o estado de andamento de uma História de Usuário.
 *
 * @details Tipo enumerado com exatamente três valores possíveis, representando
 *          as colunas do quadro Kanban/Scrum.
 *
 * @note Valores válidos: "A FAZER", "FAZENDO", "FEITO"
 * @note Uma História nasce obrigatoriamente com o estado "A FAZER" (Regra 2).
 */
class Estado {
private:
    std::string valor; ///< Armazena internamente o estado validado.
    /**
     * @brief Valida se o estado é um dos três valores permitidos.
     * @param valor String a ser validada.
     * @throw std::invalid_argument Se o estado não for válido.
     */
    void validar(const std::string& valor) const;

public:
    /**
     * @brief Define o valor do Estado após validação.
     * @param valor String representando o estado ("A FAZER", "FAZENDO" ou "FEITO").
     * @throw std::invalid_argument Se o estado não for um dos valores permitidos.
     */
    void setValor(const std::string& valor);

    /**
     * @brief Retorna o valor atual do Estado.
     * @return const std::string& Referência constante ao valor armazenado.
     */
    const std::string& getValor() const { return valor; }
};

// ============================================================================
// DOMÍNIO: Nome
// ============================================================================

/**
 * @brief Representa um nome de pessoa ou projeto.
 *
 * @details Regras de validação:
 *          - Tamanho: de 1 a 10 caracteres
 *          - Apenas letras (A-Z, a-z) e espaços são permitidos
 *          - Não pode iniciar nem terminar com espaço
 *
 * @note Exemplos válidos: "Joao", "Ana Paula", "Sistema X"
 * @note Exemplos inválidos: "" (vazio), "Nome Muito Longo" (>10), "123abc" (dígitos)
 */
class Nome {
private:
    std::string valor; ///< Armazena internamente o nome validado.
    /**
     * @brief Valida o formato do nome.
     * @param valor String a ser validada.
     * @throw std::invalid_argument Se o nome for inválido.
     */
    void validar(const std::string& valor) const;

public:
    /**
     * @brief Define o valor do Nome após validação.
     * @param valor String representando o nome.
     * @throw std::invalid_argument Se o nome for maior que 10 caracteres, contiver caractere inválido ou iniciar/terminar com espaço.
     */
    void setValor(const std::string& valor);

    /**
     * @brief Retorna o valor atual do Nome.
     * @return const std::string& Referência constante ao valor armazenado.
     */
    const std::string& getValor() const { return valor; }
};

// ============================================================================
// DOMÍNIO: Papel
// ============================================================================

/**
 * @brief Representa o papel/função de um usuário na equipe Scrum.
 *
 * @details Define o nível de acesso e as operações que o usuário pode realizar:
 *          - "DESENVOLVEDOR": pode visualizar tudo e editar histórias
 *          - "MESTRE SCRUM": gerencia projetos e sprints
 *          - "PROPRIETARIO DE PRODUTO": cria e exclui histórias de usuário
 *
 * @note Valores válidos: "DESENVOLVEDOR", "MESTRE SCRUM", "PROPRIETARIO DE PRODUTO"
 */
class Papel {
private:
    std::string valor; ///< Armazena internamente o papel validado.
    /**
     * @brief Valida se o papel é um dos três valores permitidos.
     * @param valor String a ser validada.
     * @throw std::invalid_argument Se o papel não for válido.
     */
    void validar(const std::string& valor) const;

public:
    /**
     * @brief Define o valor do Papel após validação.
     * @param valor String representando o papel no sistema Scrum.
     * @throw std::invalid_argument Se o papel não for um dos valores permitidos.
     */
    void setValor(const std::string& valor);

    /**
     * @brief Retorna o valor atual do Papel.
     * @return const std::string& Referência constante ao valor armazenado.
     */
    const std::string& getValor() const { return valor; }
};

// ============================================================================
// DOMÍNIO: Prioridade
// ============================================================================

/**
 * @brief Representa a prioridade de uma História de Usuário.
 *
 * @details Define a urgência relativa da história no backlog do produto.
 *
 * @note Valores válidos: "ALTA", "MEDIA", "BAIXA"
 */
class Prioridade {
private:
    std::string valor; ///< Armazena internamente a prioridade validada.
    /**
     * @brief Valida se a prioridade é um dos três valores permitidos.
     * @param valor String a ser validada.
     * @throw std::invalid_argument Se a prioridade não for válida.
     */
    void validar(const std::string& valor) const;

public:
    /**
     * @brief Define o valor da Prioridade após validação.
     * @param valor String representando a prioridade ("ALTA", "MEDIA" ou "BAIXA").
     * @throw std::invalid_argument Se a prioridade não for uma das permitidas.
     */
    void setValor(const std::string& valor);

    /**
     * @brief Retorna o valor atual da Prioridade.
     * @return const std::string& Referência constante ao valor armazenado.
     */
    const std::string& getValor() const { return valor; }
};

// ============================================================================
// DOMÍNIO: Senha
// ============================================================================

/**
 * @brief Representa a senha de acesso de um usuário.
 *
 * @details Regras de validação:
 *          - Exatamente 6 caracteres
 *          - Pelo menos uma letra maiúscula
 *          - Pelo menos uma letra minúscula
 *          - Pelo menos um dígito
 *          - Sem duas letras iguais (mesmo case) consecutivas
 *          - Sem dois dígitos consecutivos
 *
 * @note Exemplos válidos: "Admin1", "Po1234" (aguarda revisão – "12" é consecutivo, mas "Po1234" passa pois "1" e "2" são dígitos em sequência – INVÁLIDO!)
 * @note Exemplos válidos corretos: "Aa1Bb2", "Ab1Cd2"
 * @note Exemplos inválidos: "admin1" (sem maiúscula), "ADMIN1" (sem minúscula), "Admin!" (caractere especial), "Aab123" (letras repetidas)
 */
class Senha {
private:
    std::string valor; ///< Armazena internamente a senha validada.
    /**
     * @brief Valida o formato e as regras de complexidade da senha.
     * @param valor String a ser validada.
     * @throw std::invalid_argument Se a senha não respeitar as regras.
     */
    void validar(const std::string& valor) const;

public:
    /**
     * @brief Define o valor da Senha após validação.
     * @param valor String representando a senha.
     * @throw std::invalid_argument Se não respeitar o padrão de caracteres, comprimento e repetições em sequência.
     */
    void setValor(const std::string& valor);

    /**
     * @brief Retorna o valor atual da Senha.
     * @return const std::string& Referência constante ao valor armazenado.
     */
    const std::string& getValor() const { return valor; }
};

// ============================================================================
// DOMÍNIO: Tempo
// ============================================================================

/**
 * @brief Representa uma duração em dias.
 *
 * @details Utilizado para representar a capacidade de um Sprint e
 *          a estimativa de uma História de Usuário.
 *
 * @note Intervalo válido: inteiro de 1 a 365 (inclusive).
 * @note Exemplos válidos: 1, 15, 30, 365
 * @note Exemplos inválidos: 0, 366, -1
 */
class Tempo {
private:
    int valor; ///< Armazena internamente o tempo validado.
    /**
     * @brief Valida se o tempo está no intervalo permitido.
     * @param valor Inteiro a ser validado.
     * @throw std::invalid_argument Se o valor estiver fora do intervalo [1, 365].
     */
    void validar(int valor) const;

public:
    /**
     * @brief Define o valor do Tempo após validação.
     * @param valor Inteiro representando o tempo em dias.
     * @throw std::invalid_argument Se o número for menor que 1 ou maior que 365.
     */
    void setValor(int valor);

    /**
     * @brief Retorna o valor atual do Tempo.
     * @return int Valor do tempo em dias.
     */
    int getValor() const { return valor; }
};

// ============================================================================
// DOMÍNIO: Texto
// ============================================================================

/**
 * @brief Representa um texto descritivo curto.
 *
 * @details Utilizado para campos como título, objetivo, papel textual,
 *          ação e valor das Histórias de Usuário.
 *
 *          Regras de validação:
 *          - Tamanho: de 1 a 40 caracteres
 *          - Caracteres permitidos: letras, dígitos, vírgula, ponto e espaço
 *          - Não pode iniciar nem terminar com pontuação ou espaço
 *          - Não pode ter dois caracteres especiais/espaços consecutivos
 *
 * @note Exemplos válidos: "Tela de Login", "Refatoracao do modulo"
 * @note Exemplos inválidos: " inicio espaco" (espaço no início), "duplo..ponto" (pontuação dupla)
 */
class Texto {
private:
    std::string valor; ///< Armazena internamente o texto validado.
    /**
     * @brief Valida o formato e as regras do texto.
     * @param valor String a ser validada.
     * @throw std::invalid_argument Se o texto violar as regras.
     */
    void validar(const std::string& valor) const;

public:
    /**
     * @brief Define o valor do Texto após validação.
     * @param valor String representando o texto descritivo.
     * @throw std::invalid_argument Se a string exceder a capacidade máxima ou violar regras de pontuação e espaços.
     */
    void setValor(const std::string& valor);

    /**
     * @brief Retorna o valor atual do Texto.
     * @return const std::string& Referência constante ao valor armazenado.
     */
    const std::string& getValor() const { return valor; }
};

#endif // DOMINIOS_HPP
