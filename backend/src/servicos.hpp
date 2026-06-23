/**
 * @file servicos.hpp
 * @brief Declaração das classes de Serviço (implementações das interfaces).
 *
 * @details Este arquivo declara as classes concretas que implementam as
 *          interfaces de serviço. Cada classe gerencia um banco de dados
 *          simulado em memória (através do namespace BD em servicos.cpp)
 *          e aplica as regras de negócio do sistema Scrum.
 *
 *          Regras de Negócio implementadas:
 *          - Regra 1: Projeto criado apenas por Mestre Scrum
 *          - Regra 2: História nasce com Estado "A FAZER" e associada a Projeto
 *          - Regra 3: Sprint obrigatoriamente associada a Projeto existente
 *          - Regra 4: Soma das capacidades dos Sprints ≤ duração do Projeto
 *          - Regra 5: Soma das estimativas das Histórias ≤ capacidade do Sprint
 *
 * @author TP1 – Técnicas de Programação 1
 * @version 1.0
 */

// servicos.hpp
#ifndef SERVICOS_HPP
#define SERVICOS_HPP

#include "interfaces.hpp"

// ============================================================================
// SERVIÇO: ServicoPessoa
// ============================================================================

/**
 * @brief Implementação concreta do serviço de gerenciamento de Pessoa.
 *
 * @details Realiza operações CRUD sobre o container de Pessoas em memória,
 *          utilizando o Email como chave primária para indexação.
 */
class ServicoPessoa : public IServicoPessoa {
public:
    /**
     * @brief Cria uma nova Pessoa, verificando unicidade do Email.
     * @param pessoa Dados completos da nova Pessoa.
     * @return true Cadastro realizado.
     * @return false Email já existente.
     */
    bool criar(const Pessoa& pessoa) override;

    /**
     * @brief Busca uma Pessoa pelo Email.
     * @param email Email de busca (PK).
     * @param pessoa Objeto populado em caso de sucesso.
     * @return true Pessoa encontrada.
     * @return false Email não cadastrado.
     */
    bool ler(const Email& email, Pessoa& pessoa) override;

    /**
     * @brief Atualiza nome, senha e papel de uma Pessoa existente.
     * @param pessoa Objeto com novos dados (Email deve existir).
     * @return true Atualização realizada.
     * @return false Pessoa não encontrada.
     */
    bool atualizar(const Pessoa& pessoa) override;

    /**
     * @brief Remove uma Pessoa pelo Email.
     * @param email Email da Pessoa a remover.
     * @return true Remoção realizada.
     * @return false Pessoa não encontrada.
     */
    bool deletar(const Email& email) override;

    std::vector<Projeto> obterProjetosResponsavel(const Email& email) override;
    std::vector<HistoriaDeUsuario> obterHistoriasAlocadas(const Email& email) override;
};

// ============================================================================
// SERVIÇO: ServicoProjeto
// ============================================================================

/**
 * @brief Implementação concreta do serviço de gerenciamento de Projeto.
 *
 * @details Aplica a Regra 1 (criação apenas por Mestre Scrum) e a Regra 4
 *          (soma das capacidades dos Sprints ≤ duração do Projeto) nas
 *          operações de criação e atualização.
 */
class ServicoProjeto : public IServicoProjeto {
public:
    /**
     * @brief Cria um Projeto verificando papel do criador (Regra 1).
     */
    bool criar(const Projeto& projeto, const Email& mestreScrum) override;

    /**
     * @brief Busca um Projeto pelo Codigo.
     */
    bool ler(const Codigo& codigo, Projeto& projeto) override;

    /**
     * @brief Atualiza um Projeto verificando Regra 4.
     */
    bool atualizar(const Projeto& projeto) override;

    /**
     * @brief Remove um Projeto pelo Codigo.
     */
    bool deletar(const Codigo& codigo) override;

    std::vector<PlanoDeSprint> obterSprints(const Codigo& codigoProjeto) override;
    std::vector<HistoriaDeUsuario> obterHistorias(const Codigo& codigoProjeto) override;
};

// ============================================================================
// SERVIÇO: ServicoPlanoDeSprint
// ============================================================================

/**
 * @brief Implementação concreta do serviço de gerenciamento de PlanoDeSprint.
 *
 * @details Aplica as Regras 3 (associação obrigatória ao Projeto), 4 (capacidade
 *          total respeita duração do Projeto) e 5 (capacidade acomoda as Histórias).
 */
class ServicoPlanoDeSprint : public IServicoPlanoDeSprint {
public:
    /**
     * @brief Cria um Sprint verificando Regras 3 e 4.
     */
    bool criar(const PlanoDeSprint& plano, const Codigo& codigoProjeto) override;

    /**
     * @brief Busca um Sprint pelo Codigo.
     */
    bool ler(const Codigo& codigo, PlanoDeSprint& plano) override;

    /**
     * @brief Atualiza um Sprint verificando Regras 4 e 5.
     */
    bool atualizar(const PlanoDeSprint& plano) override;

    /**
     * @brief Remove um Sprint pelo Codigo.
     */
    bool deletar(const Codigo& codigo) override;

    std::vector<HistoriaDeUsuario> obterHistorias(const Codigo& codigoSprint) override;
};

// ============================================================================
// SERVIÇO: ServicoHistoriaDeUsuario
// ============================================================================

/**
 * @brief Implementação concreta do serviço de gerenciamento de HistoriaDeUsuario.
 *
 * @details Aplica as Regras 2a (Estado inicial = "A FAZER"), 2b (associação
 *          obrigatória ao Projeto) e 5 (estimativa respeitando capacidade do Sprint).
 */
class ServicoHistoriaDeUsuario : public IServicoHistoriaDeUsuario {
public:
    /**
     * @brief Cria uma História forçando Estado "A FAZER" (Regra 2).
     */
    bool criar(const HistoriaDeUsuario& historia, const Codigo& codigoProjeto) override;

    /**
     * @brief Busca uma História pelo Codigo.
     */
    bool ler(const Codigo& codigo, HistoriaDeUsuario& historia) override;

    /**
     * @brief Atualiza uma História verificando Regra 5.
     */
    bool atualizar(const HistoriaDeUsuario& historia) override;

    /**
     * @brief Remove uma História e seus vínculos.
     */
    bool deletar(const Codigo& codigo) override;

    /**
     * @brief Associa uma História a um Sprint verificando Regra 5.
     */
    bool associarAoSprint(const Codigo& codigoHistoria, const Codigo& codigoSprint) override;

    /**
     * @brief Associa uma História a um Desenvolvedor.
     */
    bool associarAoDesenvolvedor(const Codigo& codigoHistoria, const Email& emailDev) override;

    /**
     * @brief Remove a associação de uma História com seu Desenvolvedor.
     */
    bool desassociarDoDesenvolvedor(const Codigo& codigoHistoria) override;

    /**
     * @brief Obtém o e-mail do Desenvolvedor associado a uma História.
     */
    bool obterDesenvolvedor(const Codigo& codigoHistoria, Email& emailDev) override;
};

#endif // SERVICOS_HPP
