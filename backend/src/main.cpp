/**
 * @file main.cpp
 * @brief Ponto de entrada do Sistema de Gerenciamento Scrum.
 *
 * @mainpage Sistema de Gerenciamento de Projetos Scrum – TP1
 *
 * @section intro_sec Introdução
 * Sistema desenvolvido em C++ para gerenciamento de projetos utilizando
 * a metodologia Scrum. Implementa arquitetura em camadas com separação clara
 * entre apresentação, serviço, entidades e domínios.
 *
 * @section arch_sec Arquitetura
 * O sistema segue a arquitetura em 4 camadas:
 * - **Domínio**: Classes com validação rigorosa de dados (10 domínios)
 * - **Entidade**: Classes compostas por domínios (4 entidades)
 * - **Serviço**: Regras de negócio e persistência em memória (4 serviços)
 * - **Apresentação**: Interface textual via cin/cout (5 controladoras)
 *
 * @section rules_sec Regras de Negócio
 * - **Regra 1**: Projetos só podem ser criados por Mestre Scrum
 * - **Regra 2**: Histórias nascem com Estado "A FAZER" e ligadas a um Projeto
 * - **Regra 3**: Sprints devem estar associadas a um Projeto existente
 * - **Regra 4**: Soma das capacidades dos Sprints ≤ duração do Projeto
 * - **Regra 5**: Soma das estimativas das Histórias ≤ capacidade do Sprint
 *
 * @section usage_sec Usuário Padrão (para testes)
 * - Email: admin@admin
 * - Senha: Admin1
 * - Papel: MESTRE SCRUM
 *
 * @section smoke_sec Roteiro do Teste Fumaça (25 operações)
 * Consulte o arquivo docs/smoke_test.md para o roteiro completo.
 *
 * @author TP1 – Técnicas de Programação 1
 * @version 1.0
 */

// main.cpp
#include <iostream>
#include "apresentacao.hpp"
#include "servicos.hpp"

int main() {
    // -------------------------------------------------------------------------
    // 1. Instanciação das implementações de serviço (banco de dados em memória)
    // -------------------------------------------------------------------------
    ServicoPessoa          servicoPessoa;
    ServicoProjeto         servicoProjeto;
    ServicoPlanoDeSprint   servicoSprint;
    ServicoHistoriaDeUsuario servicoHistoria;

    // -------------------------------------------------------------------------
    // 2. Instanciação das controladoras de apresentação
    // -------------------------------------------------------------------------
    CtrlApresentacaoAutenticacao   ctrlAutenticacao;
    CtrlApresentacaoPessoa         ctrlPessoa;
    CtrlApresentacaoProjeto        ctrlProjeto;
    CtrlApresentacaoPlanoDeSprint  ctrlPlano;
    CtrlApresentacaoHistoriaDeUsuario ctrlHistoria;
    CtrlApresentacaoControle       ctrlControle;

    // -------------------------------------------------------------------------
    // 3. Injeção de Dependências (conectando apresentação ↔ serviço via interfaces)
    // -------------------------------------------------------------------------
    ctrlAutenticacao.setServicoPessoa(&servicoPessoa);

    ctrlPessoa.setServicoPessoa(&servicoPessoa);

    ctrlProjeto.setServicoPessoa(&servicoPessoa);
    ctrlProjeto.setServicoProjeto(&servicoProjeto);

    ctrlPlano.setServicoPessoa(&servicoPessoa);
    ctrlPlano.setServicoPlanoDeSprint(&servicoSprint);

    ctrlHistoria.setServicoPessoa(&servicoPessoa);
    ctrlHistoria.setServicoHistoriaDeUsuario(&servicoHistoria);

    ctrlControle.setCtrlApresentacaoAutenticacao(&ctrlAutenticacao);
    ctrlControle.setCtrlApresentacaoPessoa(&ctrlPessoa);
    ctrlControle.setCtrlApresentacaoProjeto(&ctrlProjeto);
    ctrlControle.setCtrlApresentacaoPlanoDeSprint(&ctrlPlano);
    ctrlControle.setCtrlApresentacaoHistoriaDeUsuario(&ctrlHistoria);

    // -------------------------------------------------------------------------
    // 4. População inicial: Mestre Scrum padrão para facilitar os testes
    // -------------------------------------------------------------------------
    {
        Pessoa admin;
        Email  ea; ea.setValor("admin@admin");
        Nome   na; na.setValor("Admin");
        Senha  sa; sa.setValor("Admin1");
        Papel  pa; pa.setValor("MESTRE SCRUM");
        admin.setEmail(ea);
        admin.setNome(na);
        admin.setSenha(sa);
        admin.setPapel(pa);
        servicoPessoa.criar(admin);
    }

    // -------------------------------------------------------------------------
    // 5. Exibição da tela de boas-vindas
    // -------------------------------------------------------------------------
    std::cout << "\n";
    std::cout << "  ╔══════════════════════════════════════════╗\n";
    std::cout << "  ║   SISTEMA DE GERENCIAMENTO SCRUM – TP1   ║\n";
    std::cout << "  ║   Tecnicas de Programacao 1              ║\n";
    std::cout << "  ╠══════════════════════════════════════════╣\n";
    std::cout << "  ║  Banco de dados ativado com sucesso.     ║\n";
    std::cout << "  ║  Usuario administrador pre-cadastrado:   ║\n";
    std::cout << "  ║    Email : admin@admin                   ║\n";
    std::cout << "  ║    Senha : Admin1                        ║\n";
    std::cout << "  ║    Papel : MESTRE SCRUM                  ║\n";
    std::cout << "  ╚══════════════════════════════════════════╝\n";

    // -------------------------------------------------------------------------
    // 6. Iniciar o loop de interação com o usuário
    // -------------------------------------------------------------------------
    ctrlControle.executar();

    return 0;
}
