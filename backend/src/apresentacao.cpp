/**
 * @file apresentacao.cpp
 * @brief Implementação da Camada de Apresentação do Sistema Scrum.
 *
 * @details Contém as implementações das controladoras de apresentação,
 *          responsáveis pela interface textual com o usuário via cin/cout,
 *          incluindo autenticação, menus e chamadas para a camada de serviço.
 *
 * @author TP1 – Técnicas de Programação 1
 * @version 1.0
 */

// apresentacao.cpp
#include "apresentacao.hpp"
#include <iostream>
#include <limits>
#include <string>

using namespace std;

// ============================================================================
// FUNÇÕES AUXILIARES INTERNAS
// ============================================================================

/**
 * @brief Pausa a execução e aguarda o usuário pressionar ENTER.
 */
static void pausar() {
    cout << "\n  Pressione ENTER para continuar...";
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

/**
 * @brief Exibe um separador visual de seção.
 * @param titulo Título da seção a ser exibido.
 */
static void cabecalho(const string& titulo) {
    cout << "\n========================================\n";
    cout << "  " << titulo << "\n";
    cout << "========================================\n";
}

/**
 * @brief Lê um valor de domínio do tipo string a partir da entrada do usuário.
 * @tparam T Tipo de domínio que possui método setValor(const string&).
 * @param msg Mensagem de prompt exibida ao usuário.
 * @param dom Objeto de domínio a ser populado.
 * @return true se a leitura e validação foram bem-sucedidas.
 * @return false se o formato for inválido (exceção capturada e mensagem exibida).
 */
template<typename T>
static bool lerDominio(const string& msg, T& dom) {
    cout << "  " << msg << ": ";
    string entrada;
    getline(cin, entrada);
    try {
        dom.setValor(entrada);
        return true;
    } catch (const invalid_argument& e) {
        cout << "  [ERRO DE VALIDACAO] " << e.what() << "\n";
        return false;
    }
}

/**
 * @brief Lê um valor de domínio Tempo (inteiro) a partir da entrada do usuário.
 * @param msg Mensagem de prompt exibida ao usuário.
 * @param tempo Objeto Tempo a ser populado.
 * @return true se a leitura e validação foram bem-sucedidas.
 * @return false se o formato for inválido.
 */
static bool lerTempo(const string& msg, Tempo& tempo) {
    cout << "  " << msg << " (numero inteiro de 1 a 365): ";
    string entrada;
    getline(cin, entrada);
    try {
        tempo.setValor(stoi(entrada));
        return true;
    } catch (...) {
        cout << "  [ERRO DE VALIDACAO] Valor de tempo invalido. Informe um inteiro entre 1 e 365.\n";
        return false;
    }
}

// ============================================================================
// CONTROLADORA PRINCIPAL – CtrlApresentacaoControle
// ============================================================================

/**
 * @brief Executa o loop principal do sistema (menu inicial).
 *
 * @details Apresenta o menu de entrada (login, cadastro, saída)
 *          e direciona para as sub-controladoras de apresentação.
 */
void CtrlApresentacaoControle::executar() {
    while (true) {
        cout << "\n========================================\n";
        cout << "   SISTEMA DE GERENCIAMENTO SCRUM\n";
        cout << "========================================\n";
        cout << "  1. Entrar (Login)\n";
        cout << "  2. Cadastrar Novo Usuario\n";
        cout << "  3. Sair do Sistema\n";
        cout << "----------------------------------------\n";
        cout << "  Sua opcao: ";
        string opcao;
        getline(cin, opcao);

        if (opcao == "1") {
            Email email;
            if (ctrlAutenticacao->autenticar(&email)) {
                menuLogado(email);
            }
        } else if (opcao == "2") {
            ctrlPessoa->cadastrar();
        } else if (opcao == "3") {
            cout << "\n  Sistema encerrado. Ate logo!\n\n";
            break;
        } else {
            cout << "  [AVISO] Opcao invalida. Tente novamente.\n";
        }
    }
}

/**
 * @brief Exibe o menu principal para um usuário autenticado.
 * @param emailLogado Email do usuário que está logado na sessão.
 */
void CtrlApresentacaoControle::menuLogado(const Email& emailLogado) {
    while (true) {
        cout << "\n========================================\n";
        cout << "  SESSAO ATIVA: " << emailLogado.getValor() << "\n";
        cout << "========================================\n";
        cout << "  1. Meu Perfil\n";
        cout << "  2. Gerenciar Projetos\n";
        cout << "  3. Gerenciar Planos de Sprint\n";
        cout << "  4. Gerenciar Historias de Usuario\n";
        cout << "  5. Encerrar Sessao (Logout)\n";
        cout << "----------------------------------------\n";
        cout << "  Sua opcao: ";
        string opcao;
        getline(cin, opcao);

        if      (opcao == "1") ctrlPessoa->executar(emailLogado);
        else if (opcao == "2") ctrlProjeto->executar(emailLogado);
        else if (opcao == "3") ctrlPlano->executar(emailLogado);
        else if (opcao == "4") ctrlHistoria->executar(emailLogado);
        else if (opcao == "5") {
            cout << "  Sessao encerrada com sucesso.\n";
            break;
        } else {
            cout << "  [AVISO] Opcao invalida. Tente novamente.\n";
        }
    }
}

// ============================================================================
// AUTENTICAÇÃO – CtrlApresentacaoAutenticacao
// ============================================================================

/**
 * @brief Realiza o processo de autenticação do usuário.
 * @param email Ponteiro para o Email que será preenchido em caso de sucesso.
 * @return true Se as credenciais forem válidas e o usuário for encontrado.
 * @return false Se o email não existir ou a senha for incorreta.
 */
bool CtrlApresentacaoAutenticacao::autenticar(Email* email) {
    cabecalho("AUTENTICACAO");
    Email e;
    Senha s;

    if (!lerDominio("Email", e)) {
        pausar();
        return false;
    }
    if (!lerDominio("Senha", s)) {
        pausar();
        return false;
    }

    Pessoa p;
    if (servicoPessoa->ler(e, p)) {
        if (p.getSenha().getValor() == s.getValor()) {
            cout << "  Login realizado com sucesso! Bem-vindo, "
                 << p.getNome().getValor() << ".\n";
            *email = e;
            return true;
        }
    }
    cout << "  [ERRO] Credenciais invalidas. Verifique o email e a senha.\n";
    pausar();
    return false;
}

// ============================================================================
// PESSOA – CtrlApresentacaoPessoa
// ============================================================================

/**
 * @brief Realiza o cadastro de um novo usuário no sistema.
 *
 * @details Solicita email, nome, senha e papel. Valida cada campo
 *          usando os domínios correspondentes antes de persistir.
 */
void CtrlApresentacaoPessoa::cadastrar() {
    cabecalho("CADASTRO DE USUARIO");
    Email e;
    Nome n;
    Senha s;
    Papel p;

    cout << "  Papeis disponiveis: DESENVOLVEDOR | MESTRE SCRUM | PROPRIETARIO DE PRODUTO\n\n";

    if (!lerDominio("Email", e) ||
        !lerDominio("Nome (ate 10 letras)", n) ||
        !lerDominio("Senha (6 chars: maiuscula, minuscula e digito)", s) ||
        !lerDominio("Papel", p)) {
        pausar();
        return;
    }

    Pessoa pes;
    pes.setEmail(e);
    pes.setNome(n);
    pes.setSenha(s);
    pes.setPapel(p);

    if (servicoPessoa->criar(pes)) {
        cout << "  Usuario cadastrado com sucesso!\n";
    } else {
        cout << "  [ERRO] Este email ja esta cadastrado no sistema.\n";
    }
    pausar();
}

/**
 * @brief Exibe o menu de gerenciamento do perfil do usuário logado.
 * @param emailLogado Email do usuário autenticado na sessão atual.
 */
void CtrlApresentacaoPessoa::executar(const Email& emailLogado) {
    while (true) {
        cabecalho("MEU PERFIL");
        Pessoa p;
        servicoPessoa->ler(emailLogado, p);
        cout << "  Nome  : " << p.getNome().getValor() << "\n";
        cout << "  Email : " << p.getEmail().getValor() << "\n";
        cout << "  Papel : " << p.getPapel().getValor() << "\n";

        if (p.getPapel().getValor() == "MESTRE SCRUM") {
            auto projs = servicoPessoa->obterProjetosResponsavel(emailLogado);
            cout << "\n  -- Projetos sob sua responsabilidade (Mestre Scrum) --\n";
            if (projs.empty()) {
                cout << "  Nenhum projeto encontrado.\n";
            } else {
                for (const auto& proj : projs) {
                    cout << "  - [" << proj.getCodigo().getValor() << "] " << proj.getNome().getValor() << "\n";
                }
            }
        } else if (p.getPapel().getValor() == "DESENVOLVEDOR") {
            auto hist = servicoPessoa->obterHistoriasAlocadas(emailLogado);
            cout << "\n  -- Historias de Usuario sob sua responsabilidade --\n";
            if (hist.empty()) {
                cout << "  Nenhuma historia de usuario alocada.\n";
            } else {
                for (const auto& h : hist) {
                    cout << "  - [" << h.getCodigo().getValor() << "] " << h.getTitulo().getValor() << " (" << h.getEstado().getValor() << ")\n";
                }
            }
        }
        cout << "\n----------------------------------------\n";
        cout << "  1. Editar Meus Dados\n";
        cout << "  2. Excluir Minha Conta\n";
        cout << "  3. Voltar\n";
        cout << "  Sua opcao: ";
        string opcao;
        getline(cin, opcao);

        if (opcao == "3") break;

        if (opcao == "1") {
            Pessoa pEdit;
            servicoPessoa->ler(emailLogado, pEdit);
            cout << "  Dados atuais – Nome: " << pEdit.getNome().getValor()
                 << " | Papel: " << pEdit.getPapel().getValor() << "\n";
            cout << "  (Reescreva os campos que deseja alterar ou mantenha os atuais)\n\n";

            Nome n;
            Senha s;
            Papel ro;
            if (!lerDominio("Novo Nome", n) ||
                !lerDominio("Nova Senha", s) ||
                !lerDominio("Novo Papel", ro)) {
                pausar();
                continue;
            }
            pEdit.setNome(n);
            pEdit.setSenha(s);
            pEdit.setPapel(ro);

            if (servicoPessoa->atualizar(pEdit)) {
                cout << "  Dados atualizados com sucesso!\n";
            } else {
                cout << "  [ERRO] Nao foi possivel atualizar os dados.\n";
            }
            pausar();

        } else if (opcao == "2") {
            cout << "  ATENCAO: Esta acao e permanente e nao pode ser desfeita.\n";
            cout << "  Confirma a exclusao da sua conta? (S/N): ";
            string confirmacao;
            getline(cin, confirmacao);
            if (confirmacao == "S" || confirmacao == "s") {
                servicoPessoa->deletar(emailLogado);
                cout << "  Conta excluida com sucesso. Voce sera desconectado.\n";
                pausar();
                break;
            } else {
                cout << "  Operacao cancelada.\n";
                pausar();
            }
        } else {
            cout << "  [AVISO] Opcao invalida.\n";
        }
    }
}

// ============================================================================
// PROJETO – CtrlApresentacaoProjeto
// ============================================================================

/**
 * @brief Exibe o menu de gerenciamento de projetos.
 *
 * @details Somente o Mestre Scrum pode criar, editar e remover projetos.
 *          Todos os usuários logados podem visualizar.
 * @param emailLogado Email do usuário autenticado.
 */
void CtrlApresentacaoProjeto::executar(const Email& emailLogado) {
    Pessoa usr;
    servicoPessoa->ler(emailLogado, usr);
    bool isMestreScrum = (usr.getPapel().getValor() == "MESTRE SCRUM");

    while (true) {
        cabecalho("GERENCIAMENTO DE PROJETOS");
        if (isMestreScrum) {
            cout << "  1. Criar Novo Projeto\n";
            cout << "  3. Editar Projeto\n";
            cout << "  4. Remover Projeto\n";
        }
        cout << "  2. Visualizar Projeto\n";
        cout << "  5. Voltar ao Menu Principal\n";
        cout << "  Sua opcao: ";
        string opcao;
        getline(cin, opcao);

        if (opcao == "5") break;

        if (opcao == "1" && isMestreScrum) {
            cabecalho("CRIAR PROJETO");
            Codigo c;
            Nome n;
            Data d1, d2;
            cout << "  Formato do Codigo: 2 letras maiusculas + 3 digitos (ex: PR001)\n\n";
            if (!lerDominio("Codigo do Projeto", c) ||
                !lerDominio("Nome do Projeto (ate 10 letras)", n) ||
                !lerDominio("Data de Inicio (DD/MM/AAAA)", d1) ||
                !lerDominio("Data de Termino (DD/MM/AAAA)", d2)) {
                pausar();
                continue;
            }
            Projeto proj;
            proj.setCodigo(c);
            proj.setNome(n);
            proj.setInicio(d1);
            proj.setTermino(d2);

            if (servicoProjeto->criar(proj, emailLogado)) {
                cout << "  Projeto criado com sucesso! Voce e o Mestre Scrum responsavel. (Regra 1)\n";
            } else {
                cout << "  [ERRO] Codigo ja existente, data de termino anterior ao inicio ou usuario sem permissao.\n";
            }
            pausar();

        } else if (opcao == "2") {
            cabecalho("VISUALIZAR PROJETO");
            Codigo c;
            if (!lerDominio("Codigo do Projeto", c)) { pausar(); continue; }
            Projeto p;
            if (servicoProjeto->ler(c, p)) {
                cout << "\n  -- Dados do Projeto --\n";
                cout << "  Codigo  : " << p.getCodigo().getValor() << "\n";
                cout << "  Nome    : " << p.getNome().getValor() << "\n";
                cout << "  Inicio  : " << p.getInicio().getValor() << "\n";
                cout << "  Termino : " << p.getTermino().getValor() << "\n";

                // Listar Sprints do projeto
                auto sprints = servicoProjeto->obterSprints(c);
                cout << "\n  -- Sprints Vinculados --\n";
                if (sprints.empty()) {
                    cout << "  Nenhum sprint encontrado.\n";
                } else {
                    for (const auto& sp : sprints) {
                        cout << "  - [" << sp.getCodigo().getValor() << "] " << sp.getObjetivo().getValor() << " (" << sp.getCapacidade().getValor() << " dias)\n";
                    }
                }

                // Listar Histórias do projeto
                auto historias = servicoProjeto->obterHistorias(c);
                cout << "\n  -- Historias de Usuario Vinculadas --\n";
                if (historias.empty()) {
                    cout << "  Nenhuma historia de usuario encontrada.\n";
                } else {
                    for (const auto& h : historias) {
                        cout << "  - [" << h.getCodigo().getValor() << "] " << h.getTitulo().getValor() << " (" << h.getEstado().getValor() << ", " << h.getEstimativa().getValor() << " dias)\n";
                    }
                }
            } else {
                cout << "  [AVISO] Projeto nao encontrado.\n";
            }
            pausar();

        } else if (opcao == "3" && isMestreScrum) {
            cabecalho("EDITAR PROJETO");
            Codigo c;
            Nome n;
            Data d1, d2;
            if (!lerDominio("Codigo do Projeto a editar", c) ||
                !lerDominio("Novo Nome", n) ||
                !lerDominio("Nova Data de Inicio (DD/MM/AAAA)", d1) ||
                !lerDominio("Nova Data de Termino (DD/MM/AAAA)", d2)) {
                pausar();
                continue;
            }
            Projeto p;
            p.setCodigo(c);
            p.setNome(n);
            p.setInicio(d1);
            p.setTermino(d2);
            if (servicoProjeto->atualizar(p)) {
                cout << "  Projeto atualizado com sucesso!\n";
            } else {
                cout << "  [ERRO] A nova duracao e menor que a soma das capacidades dos Sprints (Regra 4), ou projeto nao encontrado.\n";
            }
            pausar();

        } else if (opcao == "4" && isMestreScrum) {
            cabecalho("REMOVER PROJETO");
            Codigo c;
            if (!lerDominio("Codigo do Projeto a remover", c)) { pausar(); continue; }
            if (servicoProjeto->deletar(c)) {
                cout << "  Projeto removido com sucesso.\n";
            } else {
                cout << "  [ERRO] Projeto nao encontrado.\n";
            }
            pausar();

        } else {
            cout << "  [AVISO] Opcao invalida ou sem permissao para esta acao.\n";
            pausar();
        }
    }
}

// ============================================================================
// PLANO DE SPRINT – CtrlApresentacaoPlanoDeSprint
// ============================================================================

/**
 * @brief Exibe o menu de gerenciamento de Planos de Sprint.
 *
 * @details Somente o Mestre Scrum pode criar, editar e remover sprints.
 *          Todos os usuários logados podem visualizar.
 * @param emailLogado Email do usuário autenticado.
 */
void CtrlApresentacaoPlanoDeSprint::executar(const Email& emailLogado) {
    Pessoa usr;
    servicoPessoa->ler(emailLogado, usr);
    bool isMestreScrum = (usr.getPapel().getValor() == "MESTRE SCRUM");

    while (true) {
        cabecalho("GERENCIAMENTO DE PLANOS DE SPRINT");
        if (isMestreScrum) {
            cout << "  1. Criar Novo Plano de Sprint\n";
            cout << "  3. Editar Plano de Sprint\n";
            cout << "  4. Remover Plano de Sprint\n";
        }
        cout << "  2. Visualizar Plano de Sprint\n";
        cout << "  5. Voltar ao Menu Principal\n";
        cout << "  Sua opcao: ";
        string opcao;
        getline(cin, opcao);

        if (opcao == "5") break;

        if (opcao == "1" && isMestreScrum) {
            cabecalho("CRIAR PLANO DE SPRINT");
            Codigo codSprint, codProjeto;
            Texto objetivo;
            Tempo capacidade;
            if (!lerDominio("Codigo do Plano de Sprint", codSprint) ||
                !lerDominio("Codigo do Projeto Pai", codProjeto) ||
                !lerDominio("Objetivo do Sprint (ate 40 chars)", objetivo) ||
                !lerTempo("Capacidade (dias)", capacidade)) {
                pausar();
                continue;
            }
            PlanoDeSprint sp;
            sp.setCodigo(codSprint);
            sp.setObjetivo(objetivo);
            sp.setCapacidade(capacidade);

            if (servicoPlano->criar(sp, codProjeto)) {
                cout << "  Plano de Sprint criado com sucesso! (Regras 3 e 4 verificadas)\n";
            } else {
                cout << "  [ERRO] Projeto pai nao encontrado, capacidade excede duracao do projeto ou codigo ja existe. (Regra 4)\n";
            }
            pausar();

        } else if (opcao == "2") {
            cabecalho("VISUALIZAR PLANO DE SPRINT");
            Codigo c;
            if (!lerDominio("Codigo do Plano de Sprint", c)) { pausar(); continue; }
            PlanoDeSprint sp;
            if (servicoPlano->ler(c, sp)) {
                cout << "\n  -- Dados do Plano de Sprint --\n";
                cout << "  Codigo     : " << sp.getCodigo().getValor() << "\n";
                cout << "  Objetivo   : " << sp.getObjetivo().getValor() << "\n";
                cout << "  Capacidade : " << sp.getCapacidade().getValor() << " dias\n";

                // Listar histórias alocadas a este Sprint
                auto historias = servicoPlano->obterHistorias(c);
                cout << "\n  -- Historias de Usuario Alocadas --\n";
                if (historias.empty()) {
                    cout << "  Nenhuma historia de usuario alocada a este sprint.\n";
                } else {
                    int somaEstimativas = 0;
                    for (const auto& h : historias) {
                        cout << "  - [" << h.getCodigo().getValor() << "] " << h.getTitulo().getValor() << " (" << h.getEstado().getValor() << ", " << h.getEstimativa().getValor() << " dias)\n";
                        somaEstimativas += h.getEstimativa().getValor();
                    }
                    cout << "  Total estimado: " << somaEstimativas << " / " << sp.getCapacidade().getValor() << " dias ocupados.\n";
                }
            } else {
                cout << "  [AVISO] Plano de Sprint nao encontrado.\n";
            }
            pausar();

        } else if (opcao == "3" && isMestreScrum) {
            cabecalho("EDITAR PLANO DE SPRINT");
            Codigo c;
            Texto objetivo;
            Tempo capacidade;
            if (!lerDominio("Codigo do Sprint a editar", c) ||
                !lerDominio("Novo Objetivo", objetivo) ||
                !lerTempo("Nova Capacidade (dias)", capacidade)) {
                pausar();
                continue;
            }
            PlanoDeSprint sp;
            sp.setCodigo(c);
            sp.setObjetivo(objetivo);
            sp.setCapacidade(capacidade);
            if (servicoPlano->atualizar(sp)) {
                cout << "  Plano de Sprint atualizado com sucesso!\n";
            } else {
                cout << "  [ERRO] Capacidade insuficiente para as Historias ja alocadas (Regra 5) ou excede duracao do projeto (Regra 4).\n";
            }
            pausar();

        } else if (opcao == "4" && isMestreScrum) {
            cabecalho("REMOVER PLANO DE SPRINT");
            Codigo c;
            if (!lerDominio("Codigo do Sprint a remover", c)) { pausar(); continue; }
            if (servicoPlano->deletar(c)) {
                cout << "  Plano de Sprint removido com sucesso.\n";
            } else {
                cout << "  [ERRO] Plano de Sprint nao encontrado.\n";
            }
            pausar();

        } else {
            cout << "  [AVISO] Opcao invalida ou sem permissao para esta acao.\n";
            pausar();
        }
    }
}

// ============================================================================
// HISTORIA DE USUARIO – CtrlApresentacaoHistoriaDeUsuario
// ============================================================================

/**
 * @brief Exibe o menu de gerenciamento de Histórias de Usuário.
 *
 * @details O Proprietário de Produto pode criar e excluir histórias.
 *          Todos os usuários logados podem visualizar, editar e associar.
 * @param emailLogado Email do usuário autenticado.
 */
void CtrlApresentacaoHistoriaDeUsuario::executar(const Email& emailLogado) {
    Pessoa usr;
    servicoPessoa->ler(emailLogado, usr);
    bool isProprietario = (usr.getPapel().getValor() == "PROPRIETARIO DE PRODUTO");

    while (true) {
        cabecalho("GERENCIAMENTO DE HISTORIAS DE USUARIO");
        if (isProprietario) {
            cout << "  1. Criar Nova Historia\n";
            cout << "  3. Excluir Historia\n";
        }
        cout << "  2. Visualizar Historia\n";
        cout << "  4. Editar Historia (Atualizar)\n";
        cout << "  5. Associar Historia a um Plano de Sprint\n";
        cout << "  6. Alocar Desenvolvedor a Historia\n";
        cout << "  7. Desalocar Desenvolvedor da Historia\n";
        cout << "  8. Voltar ao Menu Principal\n";
        cout << "  Sua opcao: ";
        string opcao;
        getline(cin, opcao);

        if (opcao == "8") break;

        if (opcao == "1" && isProprietario) {
            cabecalho("CRIAR HISTORIA DE USUARIO");
            Codigo hId, pId;
            Texto titulo, papelTxt, acao, valorTxt;
            Tempo estimativa;
            Prioridade prioridade;
            cout << "  Prioridades validas: ALTA | MEDIA | BAIXA\n\n";
            if (!lerDominio("Codigo da Historia", hId) ||
                !lerDominio("Codigo do Projeto (host)", pId) ||
                !lerDominio("Titulo", titulo) ||
                !lerDominio("Papel (quem usa? ex: Cliente)", papelTxt) ||
                !lerDominio("Acao (o que faz? ex: Clicar no botao)", acao) ||
                !lerDominio("Valor (beneficio gerado? ex: Agilidade)", valorTxt) ||
                !lerTempo("Estimativa de tempo (dias)", estimativa) ||
                !lerDominio("Prioridade", prioridade)) {
                pausar();
                continue;
            }
            HistoriaDeUsuario h;
            h.setCodigo(hId);
            h.setTitulo(titulo);
            h.setPapel(papelTxt);
            h.setAcao(acao);
            h.setValor(valorTxt);
            h.setEstimativa(estimativa);
            h.setPrioridade(prioridade);

            if (servicoHistoria->criar(h, pId)) {
                cout << "  Historia criada com sucesso! Estado inicial: 'A FAZER'. (Regra 2)\n";
            } else {
                cout << "  [ERRO] Projeto nao encontrado ou codigo de historia ja existente.\n";
            }
            pausar();

        } else if (opcao == "2") {
            cabecalho("VISUALIZAR HISTORIA DE USUARIO");
            Codigo ch;
            if (!lerDominio("Codigo da Historia", ch)) { pausar(); continue; }
            HistoriaDeUsuario h;
            if (servicoHistoria->ler(ch, h)) {
                cout << "\n  -- Dados da Historia de Usuario --\n";
                cout << "  Codigo     : " << h.getCodigo().getValor() << "\n";
                cout << "  Titulo     : " << h.getTitulo().getValor() << "\n";
                cout << "  Papel      : " << h.getPapel().getValor() << "\n";
                cout << "  Acao       : " << h.getAcao().getValor() << "\n";
                cout << "  Valor      : " << h.getValor().getValor() << "\n";
                cout << "  Estimativa : " << h.getEstimativa().getValor() << " dias\n";
                cout << "  Prioridade : " << h.getPrioridade().getValor() << "\n";
                cout << "  Estado     : " << h.getEstado().getValor() << "\n";

                // Exibir desenvolvedor alocado (se houver)
                Email emailDev;
                if (servicoHistoria->obterDesenvolvedor(ch, emailDev)) {
                    Pessoa dev;
                    servicoPessoa->ler(emailDev, dev);
                    cout << "  Dev Alocado: " << dev.getNome().getValor() << " (" << emailDev.getValor() << ")\n";
                } else {
                    cout << "  Dev Alocado: Nenhum desenvolvedor alocado.\n";
                }
            } else {
                cout << "  [AVISO] Historia nao encontrada.\n";
            }
            pausar();

        } else if (opcao == "3" && isProprietario) {
            cabecalho("EXCLUIR HISTORIA DE USUARIO");
            Codigo c;
            if (!lerDominio("Codigo da Historia a excluir", c)) { pausar(); continue; }
            if (servicoHistoria->deletar(c)) {
                cout << "  Historia excluida com sucesso.\n";
            } else {
                cout << "  [ERRO] Historia nao encontrada.\n";
            }
            pausar();

        } else if (opcao == "4") {
            cabecalho("EDITAR HISTORIA DE USUARIO");
            Codigo hId;
            Texto titulo, papelTxt, acao, valorTxt;
            Tempo estimativa;
            Prioridade prioridade;
            Estado estado;
            cout << "  Estados validos: A FAZER | FAZENDO | FEITO\n\n";
            if (!lerDominio("Codigo da Historia a editar", hId) ||
                !lerDominio("Novo Titulo", titulo) ||
                !lerDominio("Novo Papel", papelTxt) ||
                !lerDominio("Nova Acao", acao) ||
                !lerDominio("Novo Valor", valorTxt) ||
                !lerTempo("Nova Estimativa (dias)", estimativa) ||
                !lerDominio("Nova Prioridade", prioridade) ||
                !lerDominio("Novo Estado", estado)) {
                pausar();
                continue;
            }
            HistoriaDeUsuario h;
            h.setCodigo(hId);
            h.setTitulo(titulo);
            h.setPapel(papelTxt);
            h.setAcao(acao);
            h.setValor(valorTxt);
            h.setEstimativa(estimativa);
            h.setPrioridade(prioridade);
            h.setEstado(estado);

            if (servicoHistoria->atualizar(h)) {
                cout << "  Historia atualizada com sucesso!\n";
            } else {
                cout << "  [ERRO] A nova estimativa excede a capacidade do Sprint ao qual esta Historia esta associada. (Regra 5)\n";
            }
            pausar();

        } else if (opcao == "5") {
            cabecalho("ASSOCIAR HISTORIA A PLANO DE SPRINT");
            Codigo ch, cs;
            if (!lerDominio("Codigo da Historia", ch) ||
                !lerDominio("Codigo do Plano de Sprint", cs)) {
                pausar();
                continue;
            }
            if (servicoHistoria->associarAoSprint(ch, cs)) {
                cout << "  Historia associada ao Sprint com sucesso! (Regras 4 e 5 verificadas)\n";
            } else {
                cout << "  [ERRO] A soma das estimativas das Historias excederia a capacidade do Sprint, ou a Historia e o Sprint pertencem a projetos diferentes. (Regra 5)\n";
            }
            pausar();

        } else if (opcao == "6") {
            cabecalho("ALOCAR DESENVOLVEDOR A HISTORIA");
            Codigo ch;
            Email ed;
            if (!lerDominio("Codigo da Historia", ch) ||
                !lerDominio("Email do Desenvolvedor", ed)) {
                pausar();
                continue;
            }
            if (servicoHistoria->associarAoDesenvolvedor(ch, ed)) {
                cout << "  Desenvolvedor alocado com sucesso!\n";
            } else {
                cout << "  [ERRO] Historia/Desenvolvedor nao encontrado, ou papel da pessoa nao e DESENVOLVEDOR.\n";
            }
            pausar();

        } else if (opcao == "7") {
            cabecalho("DESALOCAR DESENVOLVEDOR DA HISTORIA");
            Codigo ch;
            if (!lerDominio("Codigo da Historia", ch)) { pausar(); continue; }
            if (servicoHistoria->desassociarDoDesenvolvedor(ch)) {
                cout << "  Desenvolvedor desalocado com sucesso.\n";
            } else {
                cout << "  [ERRO] Historia nao encontrada ou sem desenvolvedor alocado.\n";
            }
            pausar();

        } else {
            cout << "  [AVISO] Opcao invalida ou sem permissao para esta acao.\n";
            pausar();
        }
    }
}
