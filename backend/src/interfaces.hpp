/**
 * @file interfaces.hpp
 * @brief Declaração das interfaces abstratas da Camada de Serviço.
 *
 * @details Define os contratos (interfaces) que a camada de serviço deve
 *          implementar. Utiliza classes abstratas com métodos virtuais puros
 *          para garantir o desacoplamento entre as camadas de apresentação
 *          e de serviço.
 *
 *          Interfaces declaradas:
 *          - IServicoPessoa
 *          - IServicoProjeto
 *          - IServicoPlanoDeSprint
 *          - IServicoHistoriaDeUsuario
 *
 * @note Toda a comunicação entre a camada de apresentação e a camada
 *       de serviço ocorre exclusivamente através destas interfaces,
 *       permitindo injeção de dependência e fácil substituição de implementações.
 *
 * @author TP1 – Técnicas de Programação 1
 * @version 1.0
 */

// interfaces.hpp
#ifndef INTERFACES_HPP
#define INTERFACES_HPP

#include <vector>
#include "entidades.hpp"

// ============================================================================
// INTERFACE: IServicoPessoa
// ============================================================================

/**
 * @brief Interface de serviço para operações CRUD da entidade Pessoa.
 *
 * @details Define o contrato para criação, leitura, atualização e remoção
 *          de usuários do sistema. A chave primária (Email) é imutável —
 *          não é permitido alterar o email após o cadastro.
 */
class IServicoPessoa {
public:
    /// @brief Destrutor virtual para suporte a polimorfismo.
    virtual ~IServicoPessoa() {}

    /**
     * @brief Cria uma nova Pessoa no sistema.
     * @param pessoa Objeto Pessoa com todos os dados preenchidos.
     * @return true Se a Pessoa foi criada com sucesso.
     * @return false Se o email (PK) já existir no sistema.
     */
    virtual bool criar(const Pessoa& pessoa) = 0;

    /**
     * @brief Recupera uma Pessoa pelo seu Email (chave primária).
     * @param email Email da Pessoa a ser buscada.
     * @param pessoa Objeto a ser preenchido com os dados encontrados.
     * @return true Se a Pessoa foi encontrada.
     * @return false Se nenhuma Pessoa com esse email existir.
     */
    virtual bool ler(const Email& email, Pessoa& pessoa) = 0;

    /**
     * @brief Atualiza os dados de uma Pessoa existente.
     *
     * @details O Email (PK) é usado para localizar o registro e não pode
     *          ser alterado por esta operação.
     * @param pessoa Objeto com os novos dados (o Email deve já existir).
     * @return true Se a atualização foi realizada com sucesso.
     * @return false Se a Pessoa com esse email não for encontrada.
     */
    virtual bool atualizar(const Pessoa& pessoa) = 0;

    /**
     * @brief Remove uma Pessoa do sistema pelo seu Email.
     * @param email Email da Pessoa a ser removida.
     * @return true Se a remoção foi realizada com sucesso.
     * @return false Se nenhuma Pessoa com esse email existir.
     */
    virtual bool deletar(const Email& email) = 0;

    /**
     * @brief Retorna a lista de Projetos sob responsabilidade de um Mestre Scrum.
     */
    virtual std::vector<Projeto> obterProjetosResponsavel(const Email& email) = 0;

    /**
     * @brief Retorna a lista de Histórias alocadas a um Desenvolvedor.
     */
    virtual std::vector<HistoriaDeUsuario> obterHistoriasAlocadas(const Email& email) = 0;
};

// ============================================================================
// INTERFACE: IServicoProjeto
// ============================================================================

/**
 * @brief Interface de serviço para operações CRUD da entidade Projeto.
 *
 * @details Define o contrato para gerenciamento de projetos. Apenas o
 *          Mestre Scrum pode criar, editar e remover projetos (Regra 1).
 *          A integridade com os Planos de Sprint associados é verificada
 *          nas operações de atualização e remoção.
 */
class IServicoProjeto {
public:
    /// @brief Destrutor virtual para suporte a polimorfismo.
    virtual ~IServicoProjeto() {}

    /**
     * @brief Cria um novo Projeto associado a um Mestre Scrum.
     *
     * @details Implementa a Regra 1: o projeto deve ser obrigatoriamente
     *          criado por um usuário com papel "MESTRE SCRUM".
     * @param projeto Dados do Projeto (Codigo como PK).
     * @param mestreScrum Email do Mestre Scrum responsável pelo projeto.
     * @return true Se o Projeto foi criado com sucesso.
     * @return false Se o código já existir, se o email não pertencer a um Mestre Scrum,
     *               ou se a data de término for anterior à de início.
     */
    virtual bool criar(const Projeto& projeto, const Email& mestreScrum) = 0;

    /**
     * @brief Recupera um Projeto pelo seu Codigo (chave primária).
     * @param codigo Codigo do Projeto a ser buscado.
     * @param projeto Objeto a ser preenchido com os dados encontrados.
     * @return true Se o Projeto foi encontrado.
     * @return false Se nenhum Projeto com esse código existir.
     */
    virtual bool ler(const Codigo& codigo, Projeto& projeto) = 0;

    /**
     * @brief Atualiza os dados de um Projeto existente.
     *
     * @details Verifica a Regra 4: a nova duração não pode ser inferior
     *          à soma atual das capacidades dos Sprints associados.
     * @param projeto Objeto com os novos dados (o Codigo deve já existir).
     * @return true Se a atualização foi realizada com sucesso.
     * @return false Se o Projeto não for encontrado ou a Regra 4 for violada.
     */
    virtual bool atualizar(const Projeto& projeto) = 0;

    /**
     * @brief Remove um Projeto do sistema pelo seu Codigo.
     * @param codigo Codigo do Projeto a ser removido.
     * @return true Se a remoção foi realizada com sucesso.
     * @return false Se nenhum Projeto com esse código existir.
     */
    virtual bool deletar(const Codigo& codigo) = 0;

    /**
     * @brief Retorna todos os Planos de Sprint vinculados a um Projeto.
     */
    virtual std::vector<PlanoDeSprint> obterSprints(const Codigo& codigoProjeto) = 0;

    /**
     * @brief Retorna todas as Histórias de Usuário vinculadas a um Projeto.
     */
    virtual std::vector<HistoriaDeUsuario> obterHistorias(const Codigo& codigoProjeto) = 0;
};

// ============================================================================
// INTERFACE: IServicoPlanoDeSprint
// ============================================================================

/**
 * @brief Interface de serviço para operações CRUD da entidade PlanoDeSprint.
 *
 * @details Define o contrato para gerenciamento de Planos de Sprint.
 *          Implementa as Regras 3, 4 e 5:
 *          - Regra 3: Sprint deve estar associada a um Projeto existente.
 *          - Regra 4: Soma das capacidades dos Sprints ≤ duração do Projeto.
 *          - Regra 5: Soma das estimativas das Histórias ≤ capacidade do Sprint.
 */
class IServicoPlanoDeSprint {
public:
    /// @brief Destrutor virtual para suporte a polimorfismo.
    virtual ~IServicoPlanoDeSprint() {}

    /**
     * @brief Cria um novo Plano de Sprint associado a um Projeto.
     *
     * @details Implementa as Regras 3 e 4:
     *          - O Projeto referenciado deve existir (Regra 3).
     *          - A nova capacidade somada às capacidades existentes
     *            não pode exceder a duração do Projeto (Regra 4).
     * @param plano Dados do Plano de Sprint.
     * @param codigoProjeto Código do Projeto pai ao qual o Sprint pertence.
     * @return true Se o Sprint foi criado com sucesso.
     * @return false Se o código já existir, o Projeto pai não for encontrado,
     *               ou a Regra 4 for violada.
     */
    virtual bool criar(const PlanoDeSprint& plano, const Codigo& codigoProjeto) = 0;

    /**
     * @brief Recupera um Plano de Sprint pelo seu Codigo.
     * @param codigo Codigo do Plano de Sprint a ser buscado.
     * @param plano Objeto a ser preenchido com os dados encontrados.
     * @return true Se o Plano foi encontrado.
     * @return false Se nenhum Plano com esse código existir.
     */
    virtual bool ler(const Codigo& codigo, PlanoDeSprint& plano) = 0;

    /**
     * @brief Atualiza os dados de um Plano de Sprint existente.
     *
     * @details Verifica as Regras 4 e 5:
     *          - A nova capacidade não pode violar o limite do Projeto (Regra 4).
     *          - A nova capacidade deve acomodar as Histórias já alocadas (Regra 5).
     * @param plano Objeto com os novos dados.
     * @return true Se a atualização foi realizada com sucesso.
     * @return false Se as Regras 4 ou 5 forem violadas, ou o Plano não for encontrado.
     */
    virtual bool atualizar(const PlanoDeSprint& plano) = 0;

    /**
     * @brief Remove um Plano de Sprint do sistema pelo seu Codigo.
     * @param codigo Codigo do Plano de Sprint a ser removido.
     * @return true Se a remoção foi realizada com sucesso.
     * @return false Se nenhum Plano com esse código existir.
     */
    virtual bool deletar(const Codigo& codigo) = 0;

    /**
     * @brief Retorna todas as Histórias de Usuário alocadas a um Sprint.
     */
    virtual std::vector<HistoriaDeUsuario> obterHistorias(const Codigo& codigoSprint) = 0;
};

// ============================================================================
// INTERFACE: IServicoHistoriaDeUsuario
// ============================================================================

/**
 * @brief Interface de serviço para operações CRUD da entidade HistoriaDeUsuario.
 *
 * @details Define o contrato para gerenciamento de Histórias de Usuário.
 *          Implementa as Regras 2 e 5:
 *          - Regra 2a: História nasce com Estado "A FAZER".
 *          - Regra 2b: História deve estar associada a um Projeto existente.
 *          - Regra 5: Soma das estimativas das Histórias ≤ capacidade do Sprint.
 */
class IServicoHistoriaDeUsuario {
public:
    /// @brief Destrutor virtual para suporte a polimorfismo.
    virtual ~IServicoHistoriaDeUsuario() {}

    /**
     * @brief Cria uma nova História de Usuário associada a um Projeto.
     *
     * @details Implementa as Regras 2a e 2b:
     *          - O Estado é forçado para "A FAZER" independentemente do valor
     *            fornecido (Regra 2a).
     *          - O Projeto referenciado deve existir (Regra 2b).
     * @param historia Objeto com os dados da história (o Estado será sobrescrito).
     * @param codigoProjeto Código do Projeto ao qual a história pertence.
     * @return true Se a História foi criada com sucesso.
     * @return false Se o código já existir ou o Projeto não for encontrado.
     */
    virtual bool criar(const HistoriaDeUsuario& historia, const Codigo& codigoProjeto) = 0;

    /**
     * @brief Recupera uma História de Usuário pelo seu Codigo.
     * @param codigo Codigo da História a ser buscada.
     * @param historia Objeto a ser preenchido com os dados encontrados.
     * @return true Se a História foi encontrada.
     * @return false Se nenhuma História com esse código existir.
     */
    virtual bool ler(const Codigo& codigo, HistoriaDeUsuario& historia) = 0;

    /**
     * @brief Atualiza os dados de uma História de Usuário existente.
     *
     * @details Verifica a Regra 5: se a História estiver associada a um Sprint,
     *          a nova estimativa somada às demais não pode exceder a capacidade
     *          do Sprint.
     * @param historia Objeto com os novos dados.
     * @return true Se a atualização foi realizada com sucesso.
     * @return false Se a Regra 5 for violada ou a História não for encontrada.
     */
    virtual bool atualizar(const HistoriaDeUsuario& historia) = 0;

    /**
     * @brief Remove uma História de Usuário do sistema pelo seu Codigo.
     * @param codigo Codigo da História a ser removida.
     * @return true Se a remoção foi realizada com sucesso.
     * @return false Se nenhuma História com esse código existir.
     */
    virtual bool deletar(const Codigo& codigo) = 0;

    /**
     * @brief Associa uma História de Usuário a um Plano de Sprint.
     *
     * @details Implementa a Regra 5: verifica se a soma das estimativas
     *          das Histórias já associadas ao Sprint, mais a estimativa
     *          da nova História, não excede a capacidade do Sprint.
     *          Também verifica se a História e o Sprint pertencem ao mesmo Projeto.
     *
     * @param codigoHistoria Codigo da História a ser associada.
     * @param codigoSprint Codigo do Plano de Sprint de destino.
     * @return true Se a associação foi realizada com sucesso.
     * @return false Se a Regra 5 for violada, ou se a História e o Sprint
     *               pertencerem a projetos diferentes.
     */
    virtual bool associarAoSprint(const Codigo& codigoHistoria, const Codigo& codigoSprint) = 0;

    /**
     * @brief Associa uma História de Usuário a um Desenvolvedor.
     * @param codigoHistoria Codigo da História.
     * @param emailDev Email do Desenvolvedor.
     * @return true Se a associação foi realizada com sucesso.
     * @return false Se a História ou o Desenvolvedor não existirem, ou se o papel não for DESENVOLVEDOR.
     */
    virtual bool associarAoDesenvolvedor(const Codigo& codigoHistoria, const Email& emailDev) = 0;

    /**
     * @brief Remove a associação de uma História com seu Desenvolvedor.
     * @param codigoHistoria Codigo da História.
     * @return true Se a desassociação foi realizada.
     */
    virtual bool desassociarDoDesenvolvedor(const Codigo& codigoHistoria) = 0;

    /**
     * @brief Obtém o e-mail do Desenvolvedor associado a uma História.
     * @param codigoHistoria Codigo da História.
     * @param emailDev Email a ser preenchido.
     * @return true Se houver desenvolvedor associado.
     */
    virtual bool obterDesenvolvedor(const Codigo& codigoHistoria, Email& emailDev) = 0;
};

#endif // INTERFACES_HPP
