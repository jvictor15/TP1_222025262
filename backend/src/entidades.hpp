/**
 * @file entidades.hpp
 * @brief Declaração das classes de Entidade do Sistema de Gerenciamento Scrum.
 *
 * @details Este arquivo define as 4 entidades do sistema. Cada entidade
 *          utiliza exclusivamente objetos de domínio como atributos, garantindo
 *          que os dados armazenados sejam sempre válidos.
 *
 *          Entidades implementadas:
 *          - Pessoa    (PK: Email)
 *          - Projeto   (PK: Codigo)
 *          - PlanoDeSprint (PK: Codigo)
 *          - HistoriaDeUsuario (PK: Codigo)
 *
 * @author TP1 – Técnicas de Programação 1
 * @version 1.0
 */

// entidades.hpp
#ifndef ENTIDADES_HPP
#define ENTIDADES_HPP

#include "dominios.hpp"

// ============================================================================
// ENTIDADE: Pessoa
// ============================================================================

/**
 * @brief Representa um usuário do sistema de gerenciamento Scrum.
 *
 * @details Uma Pessoa é identificada pelo seu Email (chave primária) e
 *          possui um papel que define suas permissões no sistema:
 *          - DESENVOLVEDOR: visualização e edição de histórias
 *          - MESTRE SCRUM: gerenciamento de projetos e sprints
 *          - PROPRIETARIO DE PRODUTO: criação e exclusão de histórias
 *
 * @invariant O email é imutável após a criação (chave primária).
 * @invariant Todos os atributos devem conter valores validados pelos domínios.
 */
class Pessoa {
private:
    Email email;  ///< Endereço de email – chave primária (PK) da entidade.
    Nome  nome;   ///< Nome do usuário (até 10 caracteres).
    Senha senha;  ///< Senha de acesso (6 caracteres com complexidade).
    Papel papel;  ///< Papel/função no sistema Scrum.

public:
    /**
     * @brief Define o email da Pessoa (chave primária).
     * @param email Objeto Email já validado.
     */
    void setEmail(const Email& email);

    /**
     * @brief Retorna o email da Pessoa.
     * @return Email Cópia do objeto Email armazenado.
     */
    Email getEmail() const;

    /**
     * @brief Define o nome da Pessoa.
     * @param nome Objeto Nome já validado.
     */
    void setNome(const Nome& nome);

    /**
     * @brief Retorna o nome da Pessoa.
     * @return Nome Cópia do objeto Nome armazenado.
     */
    Nome getNome() const;

    /**
     * @brief Define a senha da Pessoa.
     * @param senha Objeto Senha já validado.
     */
    void setSenha(const Senha& senha);

    /**
     * @brief Retorna a senha da Pessoa.
     * @return Senha Cópia do objeto Senha armazenado.
     */
    Senha getSenha() const;

    /**
     * @brief Define o papel da Pessoa no sistema Scrum.
     * @param papel Objeto Papel já validado.
     */
    void setPapel(const Papel& papel);

    /**
     * @brief Retorna o papel da Pessoa.
     * @return Papel Cópia do objeto Papel armazenado.
     */
    Papel getPapel() const;
};

// ============================================================================
// ENTIDADE: Projeto
// ============================================================================

/**
 * @brief Representa um projeto gerenciado com a metodologia Scrum.
 *
 * @details Um Projeto é identificado pelo seu Codigo (chave primária) e
 *          contém período de execução definido por datas de início e término.
 *          A duração do projeto limita a soma das capacidades dos Sprints (Regra 4).
 *
 * @invariant O código é imutável após a criação (chave primária).
 * @invariant A data de término deve ser posterior à data de início.
 * @invariant A soma das capacidades de todos os Planos de Sprint associados
 *            não pode exceder a duração do projeto em dias.
 */
class Projeto {
private:
    Codigo codigo;  ///< Código identificador – chave primária (PK).
    Nome   nome;    ///< Nome descritivo do projeto.
    Data   inicio;  ///< Data de início do projeto (DD/MM/AAAA).
    Data   termino; ///< Data de término do projeto (DD/MM/AAAA).

public:
    /**
     * @brief Define o código do Projeto (chave primária).
     * @param codigo Objeto Codigo já validado.
     */
    void setCodigo(const Codigo& codigo);

    /**
     * @brief Retorna o código do Projeto.
     * @return Codigo Cópia do objeto Codigo armazenado.
     */
    Codigo getCodigo() const;

    /**
     * @brief Define o nome do Projeto.
     * @param nome Objeto Nome já validado.
     */
    void setNome(const Nome& nome);

    /**
     * @brief Retorna o nome do Projeto.
     * @return Nome Cópia do objeto Nome armazenado.
     */
    Nome getNome() const;

    /**
     * @brief Define a data de início do Projeto.
     * @param inicio Objeto Data já validado.
     */
    void setInicio(const Data& inicio);

    /**
     * @brief Retorna a data de início do Projeto.
     * @return Data Cópia do objeto Data armazenado.
     */
    Data getInicio() const;

    /**
     * @brief Define a data de término do Projeto.
     * @param termino Objeto Data já validado.
     */
    void setTermino(const Data& termino);

    /**
     * @brief Retorna a data de término do Projeto.
     * @return Data Cópia do objeto Data armazenado.
     */
    Data getTermino() const;
};

// ============================================================================
// ENTIDADE: PlanoDeSprint
// ============================================================================

/**
 * @brief Representa um Plano de Sprint dentro de um Projeto Scrum.
 *
 * @details Um Plano de Sprint é identificado pelo Codigo (chave primária)
 *          e deve estar obrigatoriamente associado a um Projeto existente (Regra 3).
 *          A capacidade em dias não pode exceder a parte restante da duração
 *          do projeto (Regra 4).
 *
 * @invariant O código é imutável após a criação (chave primária).
 * @invariant A capacidade deve ser compatível com a duração do projeto pai.
 * @invariant A soma das estimativas das Histórias associadas não pode
 *            exceder a capacidade do Sprint (Regra 5).
 */
class PlanoDeSprint {
private:
    Codigo codigo;     ///< Código identificador – chave primária (PK).
    Texto  objetivo;   ///< Objetivo descritivo do Sprint (até 40 chars).
    Tempo  capacidade; ///< Capacidade em dias do Sprint (1–365).

public:
    /**
     * @brief Define o código do Plano de Sprint (chave primária).
     * @param codigo Objeto Codigo já validado.
     */
    void setCodigo(const Codigo& codigo);

    /**
     * @brief Retorna o código do Plano de Sprint.
     * @return Codigo Cópia do objeto Codigo armazenado.
     */
    Codigo getCodigo() const;

    /**
     * @brief Define o objetivo do Plano de Sprint.
     * @param objetivo Objeto Texto já validado.
     */
    void setObjetivo(const Texto& objetivo);

    /**
     * @brief Retorna o objetivo do Plano de Sprint.
     * @return Texto Cópia do objeto Texto armazenado.
     */
    Texto getObjetivo() const;

    /**
     * @brief Define a capacidade em dias do Plano de Sprint.
     * @param capacidade Objeto Tempo já validado.
     */
    void setCapacidade(const Tempo& capacidade);

    /**
     * @brief Retorna a capacidade em dias do Plano de Sprint.
     * @return Tempo Cópia do objeto Tempo armazenado.
     */
    Tempo getCapacidade() const;
};

// ============================================================================
// ENTIDADE: HistoriaDeUsuario
// ============================================================================

/**
 * @brief Representa uma História de Usuário no backlog do produto.
 *
 * @details Uma História de Usuário descreve uma funcionalidade do ponto de
 *          vista do usuário final, seguindo o formato:
 *          "Como [papel], quero [ação], para [valor]."
 *
 *          É identificada pelo Codigo (chave primária) e deve obrigatoriamente
 *          estar associada a um Projeto (Regra 2). Nasce com Estado "A FAZER".
 *
 * @invariant O código é imutável após a criação (chave primária).
 * @invariant O estado inicial é sempre "A FAZER" (Regra 2a).
 * @invariant Se associada a um Sprint, a estimativa deve respeitar
 *            a capacidade disponível (Regra 5).
 */
class HistoriaDeUsuario {
private:
    Codigo    codigo;     ///< Código identificador – chave primária (PK).
    Texto     titulo;     ///< Título resumido da história.
    Texto     papel;      ///< Descrição textual do papel (quem usa).
    Texto     acao;       ///< Descrição textual da ação desejada.
    Texto     valor;      ///< Benefício/valor gerado pela história.
    Tempo     estimativa; ///< Estimativa de esforço em dias.
    Prioridade prioridade;///< Prioridade relativa no backlog.
    Estado    estado;     ///< Estado atual no quadro Kanban.

public:
    /**
     * @brief Define o código da História (chave primária).
     * @param codigo Objeto Codigo já validado.
     */
    void setCodigo(const Codigo& codigo);

    /**
     * @brief Retorna o código da História.
     * @return Codigo Cópia do objeto Codigo armazenado.
     */
    Codigo getCodigo() const;

    /**
     * @brief Define o título da História.
     * @param titulo Objeto Texto já validado.
     */
    void setTitulo(const Texto& titulo);

    /**
     * @brief Retorna o título da História.
     * @return Texto Cópia do objeto Texto armazenado.
     */
    Texto getTitulo() const;

    /**
     * @brief Define o papel textual da História (quem utiliza a funcionalidade).
     * @param papel Objeto Texto já validado.
     */
    void setPapel(const Texto& papel);

    /**
     * @brief Retorna o papel textual da História.
     * @return Texto Cópia do objeto Texto armazenado.
     */
    Texto getPapel() const;

    /**
     * @brief Define a ação desejada na História.
     * @param acao Objeto Texto já validado.
     */
    void setAcao(const Texto& acao);

    /**
     * @brief Retorna a ação desejada na História.
     * @return Texto Cópia do objeto Texto armazenado.
     */
    Texto getAcao() const;

    /**
     * @brief Define o valor agregado pela História.
     * @param valor Objeto Texto já validado.
     */
    void setValor(const Texto& valor);

    /**
     * @brief Retorna o valor agregado pela História.
     * @return Texto Cópia do objeto Texto armazenado.
     */
    Texto getValor() const;

    /**
     * @brief Define a estimativa de esforço em dias.
     * @param estimativa Objeto Tempo já validado.
     */
    void setEstimativa(const Tempo& estimativa);

    /**
     * @brief Retorna a estimativa de esforço em dias.
     * @return Tempo Cópia do objeto Tempo armazenado.
     */
    Tempo getEstimativa() const;

    /**
     * @brief Define a prioridade da História.
     * @param prioridade Objeto Prioridade já validado.
     */
    void setPrioridade(const Prioridade& prioridade);

    /**
     * @brief Retorna a prioridade da História.
     * @return Prioridade Cópia do objeto Prioridade armazenado.
     */
    Prioridade getPrioridade() const;

    /**
     * @brief Define o estado atual da História no quadro Kanban.
     * @param estado Objeto Estado já validado.
     */
    void setEstado(const Estado& estado);

    /**
     * @brief Retorna o estado atual da História.
     * @return Estado Cópia do objeto Estado armazenado.
     */
    Estado getEstado() const;
};

#endif // ENTIDADES_HPP
