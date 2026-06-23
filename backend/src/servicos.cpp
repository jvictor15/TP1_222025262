// servicos.cpp
#include "servicos.hpp"
#include <unordered_map>
#include <ctime>
#include <cstring>
#include <vector>

// ============================================================================
// CONTAINERS EM MEMÓRIA (BANCO DE DADOS SIMULADO)
// ============================================================================
namespace BD {
    std::unordered_map<std::string, Pessoa> pessoas;
    std::unordered_map<std::string, Projeto> projetos;
    std::unordered_map<std::string, PlanoDeSprint> planos;
    std::unordered_map<std::string, HistoriaDeUsuario> historias;

    // Associações
    std::unordered_map<std::string, std::string> projToScrumMaster; // CodigoProj -> EmailMestre
    std::unordered_map<std::string, std::string> planoToProj;       // CodigoPlano -> CodigoProj
    std::unordered_map<std::string, std::string> histToProj;        // CodigoHist -> CodigoProj
    std::unordered_map<std::string, std::string> histToSprint;      // CodigoHist -> CodigoSprint
    std::unordered_map<std::string, std::string> histToDev;         // CodigoHist -> EmailDev
}

// ============================================================================
// AUXILIARES
// ============================================================================
int calcularDuracaoProjeto(const Projeto& proj) {
    std::tm tIn, tOut;
    std::memset(&tIn,  0, sizeof(tIn));
    std::memset(&tOut, 0, sizeof(tOut));

    auto parseDate = [](std::string s, std::tm& t) {
        t.tm_mday = std::stoi(s.substr(0, 2));
        t.tm_mon = std::stoi(s.substr(3, 2)) - 1;    // tm_mon vai de 0 a 11
        t.tm_year = std::stoi(s.substr(6, 4)) - 1900;
    };
    
    parseDate(proj.getInicio().getValor(), tIn);
    parseDate(proj.getTermino().getValor(), tOut);

    std::time_t time1 = std::mktime(&tIn);
    std::time_t time2 = std::mktime(&tOut);
    
    // Devolve duracao em dias (diferença em segundos dividido por 86400)
    return static_cast<int>(std::difftime(time2, time1) / (60 * 60 * 24));
}

// ============================================================================
// SERVICO PESSOA
// ============================================================================
bool ServicoPessoa::criar(const Pessoa& pessoa) {
    std::string email = pessoa.getEmail().getValor();
    if (BD::pessoas.count(email)) return false;
    BD::pessoas[email] = pessoa;
    return true;
}

bool ServicoPessoa::ler(const Email& email, Pessoa& pessoa) {
    if (!BD::pessoas.count(email.getValor())) return false;
    pessoa = BD::pessoas[email.getValor()];
    return true;
}

bool ServicoPessoa::atualizar(const Pessoa& pessoa) {
    std::string email = pessoa.getEmail().getValor();
    if (!BD::pessoas.count(email)) return false; // Nao edita PK (Email) - tem que existir e mantem
    BD::pessoas[email] = pessoa;
    return true;
}

bool ServicoPessoa::deletar(const Email& email) {
    std::string emailStr = email.getValor();
    if (BD::pessoas.erase(emailStr) == 0) return false;

    // Desvincular de histórias
    for (auto it = BD::histToDev.begin(); it != BD::histToDev.end(); ) {
        if (it->second == emailStr) {
            it = BD::histToDev.erase(it);
        } else {
            ++it;
        }
    }

    // Excluir projetos onde era Scrum Master (cascateamento completo)
    std::vector<std::string> projsParaDeletar;
    for (const auto& par : BD::projToScrumMaster) {
        if (par.second == emailStr) {
            projsParaDeletar.push_back(par.first);
        }
    }

    for (const auto& codProj : projsParaDeletar) {
        Codigo c;
        c.setValor(codProj);
        ServicoProjeto().deletar(c); // Deleta projeto e filhos recursivamente
    }

    return true;
}

// ============================================================================
// SERVICO PROJETO
// ============================================================================
bool ServicoProjeto::criar(const Projeto& projeto, const Email& mestreScrum) {
    std::string cod = projeto.getCodigo().getValor();
    std::string emailMS = mestreScrum.getValor();
    
    if (BD::projetos.count(cod)) return false; 
    
    // Regra 1: Deve ser associado a um Mestre Scrum válido.
    if (!BD::pessoas.count(emailMS)) return false;
    if (BD::pessoas[emailMS].getPapel().getValor() != "MESTRE SCRUM") return false;

    // A data de termino precisa ser apos o inicio
    if (calcularDuracaoProjeto(projeto) < 0) return false;

    BD::projetos[cod] = projeto;
    BD::projToScrumMaster[cod] = emailMS;
    return true;
}

bool ServicoProjeto::ler(const Codigo& codigo, Projeto& projeto) {
    if (!BD::projetos.count(codigo.getValor())) return false;
    projeto = BD::projetos[codigo.getValor()];
    return true;
}

bool ServicoProjeto::atualizar(const Projeto& projeto) {
    std::string cod = projeto.getCodigo().getValor();
    if (!BD::projetos.count(cod)) return false;

    int novaDuracao = calcularDuracaoProjeto(projeto);
    if (novaDuracao < 0) return false;

    // Avaliacao de impacto da Regra 4
    int somaCapacidades = 0;
    for (const auto& par : BD::planoToProj) {
        if (par.second == cod) {
            somaCapacidades += BD::planos[par.first].getCapacidade().getValor();
        }
    }
    if (somaCapacidades > novaDuracao) return false;

    BD::projetos[cod] = projeto;
    return true;
}

bool ServicoProjeto::deletar(const Codigo& codigo) {
    std::string cod = codigo.getValor();
    if (!BD::projetos.count(cod)) return false;

    // 1. Identificar e apagar todas as Sprints associadas
    std::vector<std::string> sprintsParaDeletar;
    for (const auto& par : BD::planoToProj) {
        if (par.second == cod) {
            sprintsParaDeletar.push_back(par.first);
        }
    }
    for (const auto& sCod : sprintsParaDeletar) {
        BD::planos.erase(sCod);
        BD::planoToProj.erase(sCod);
    }

    // 2. Identificar e apagar todas as Histórias associadas
    std::vector<std::string> historiasParaDeletar;
    for (const auto& par : BD::histToProj) {
        if (par.second == cod) {
            historiasParaDeletar.push_back(par.first);
        }
    }
    for (const auto& hCod : historiasParaDeletar) {
        BD::historias.erase(hCod);
        BD::histToProj.erase(hCod);
        BD::histToSprint.erase(hCod);
        BD::histToDev.erase(hCod);
    }

    // 3. Apagar o próprio projeto
    BD::projetos.erase(cod);
    BD::projToScrumMaster.erase(cod);
    return true;
}

// ============================================================================
// SERVICO PLANO DE SPRINT
// ============================================================================
bool ServicoPlanoDeSprint::criar(const PlanoDeSprint& plano, const Codigo& codigoProjeto) {
    std::string codPlano = plano.getCodigo().getValor();
    std::string codProj = codigoProjeto.getValor();

    if (BD::planos.count(codPlano)) return false;
    if (!BD::projetos.count(codProj)) return false; // Regra 3 (Associa a um Projeto ja existente)

    // Regra 4: A soma das capacidades dos planos <= duracao do projeto.
    int duracaoProj = calcularDuracaoProjeto(BD::projetos[codProj]);
    int somaCapacidades = plano.getCapacidade().getValor();
    
    for (const auto& par : BD::planoToProj) {
        if (par.second == codProj) {
            somaCapacidades += BD::planos[par.first].getCapacidade().getValor();
        }
    }

    if (somaCapacidades > duracaoProj) return false;

    BD::planos[codPlano] = plano;
    BD::planoToProj[codPlano] = codProj;
    return true;
}

bool ServicoPlanoDeSprint::ler(const Codigo& codigo, PlanoDeSprint& plano) {
    if (!BD::planos.count(codigo.getValor())) return false;
    plano = BD::planos[codigo.getValor()];
    return true;
}

bool ServicoPlanoDeSprint::atualizar(const PlanoDeSprint& plano) {
    std::string codPlano = plano.getCodigo().getValor();
    if (!BD::planos.count(codPlano)) return false;

    std::string codProj = BD::planoToProj[codPlano];
    
    int duracaoProj = calcularDuracaoProjeto(BD::projetos[codProj]);
    int somaCapacidades = plano.getCapacidade().getValor();
    
    // Impacto de alteracao na soma do pai (Regra 4)
    for (const auto& par : BD::planoToProj) {
        if (par.second == codProj && par.first != codPlano) {
            somaCapacidades += BD::planos[par.first].getCapacidade().getValor();
        }
    }

    if (somaCapacidades > duracaoProj) return false;

    // Regra 5: Deve ser capaz de abrigar as historias ja contidas
    int somaEstimativasHistorias = 0;
    for(const auto& par : BD::histToSprint){
        if(par.second == codPlano){
            somaEstimativasHistorias += BD::historias[par.first].getEstimativa().getValor();
        }
    }
    
    if (somaEstimativasHistorias > plano.getCapacidade().getValor()) return false;

    BD::planos[codPlano] = plano;
    return true;
}

bool ServicoPlanoDeSprint::deletar(const Codigo& codigo) {
    std::string cod = codigo.getValor();
    if (!BD::planos.count(cod)) return false;

    // Desassociar todas as Histórias vinculadas a este Sprint
    for (auto it = BD::histToSprint.begin(); it != BD::histToSprint.end(); ) {
        if (it->second == cod) {
            it = BD::histToSprint.erase(it);
        } else {
            ++it;
        }
    }
    
    BD::planos.erase(cod);
    BD::planoToProj.erase(cod);
    return true;
}

// ============================================================================
// SERVICO HISTORIA DE USUARIO
// ============================================================================
bool ServicoHistoriaDeUsuario::criar(const HistoriaDeUsuario& historia, const Codigo& codigoProjeto) {
    std::string codHist = historia.getCodigo().getValor();
    std::string codProj = codigoProjeto.getValor();

    if (BD::historias.count(codHist)) return false;
    if (!BD::projetos.count(codProj)) return false; // Regra 2 b (deve ser associada a um projeto)

    // Regra 2 a (Nasce com estado 'A FAZER')
    HistoriaDeUsuario novaHistoria = historia;
    Estado estInicial;
    estInicial.setValor("A FAZER");
    novaHistoria.setEstado(estInicial);

    BD::historias[codHist] = novaHistoria;
    BD::histToProj[codHist] = codProj;
    return true;
}

bool ServicoHistoriaDeUsuario::ler(const Codigo& codigo, HistoriaDeUsuario& historia) {
    if (!BD::historias.count(codigo.getValor())) return false;
    historia = BD::historias[codigo.getValor()];
    return true;
}

bool ServicoHistoriaDeUsuario::atualizar(const HistoriaDeUsuario& historia) {
    std::string codHist = historia.getCodigo().getValor();
    if (!BD::historias.count(codHist)) return false;

    if (BD::histToSprint.count(codHist)) {
        std::string codSprint = BD::histToSprint[codHist];
        int somaEstimativas = historia.getEstimativa().getValor();
        
        for (const auto& par : BD::histToSprint) {
            if (par.second == codSprint && par.first != codHist) {
                somaEstimativas += BD::historias[par.first].getEstimativa().getValor();
            }
        }
        
        if (somaEstimativas > BD::planos[codSprint].getCapacidade().getValor()) return false;
    }

    BD::historias[codHist] = historia;
    return true;
}

bool ServicoHistoriaDeUsuario::deletar(const Codigo& codigo) {
    std::string cod = codigo.getValor();
    if (!BD::historias.count(cod)) return false;

    BD::historias.erase(cod);
    BD::histToProj.erase(cod);
    BD::histToSprint.erase(cod);
    BD::histToDev.erase(cod);
    return true;
}

bool ServicoHistoriaDeUsuario::associarAoSprint(const Codigo& codigoHistoria, const Codigo& codigoSprint) {
    std::string codHist = codigoHistoria.getValor();
    std::string codSprint = codigoSprint.getValor();

    if (!BD::historias.count(codHist) || !BD::planos.count(codSprint)) return false;

    // Extra: só faz sentido associar uma história de um projeto em um sprint DESTE MESMO projeto
    if (BD::histToProj[codHist] != BD::planoToProj[codSprint]) return false;

    // Regra 5: Soma estimativas <= capacidade
    int somaEstimativas = BD::historias[codHist].getEstimativa().getValor();
    
    for (const auto& par : BD::histToSprint) {
        if (par.second == codSprint && par.first != codHist) {
            somaEstimativas += BD::historias[par.first].getEstimativa().getValor();
        }
    }
    
    if (somaEstimativas > BD::planos[codSprint].getCapacidade().getValor()) return false;

    BD::histToSprint[codHist] = codSprint;
    return true;
}

bool ServicoHistoriaDeUsuario::associarAoDesenvolvedor(const Codigo& codigoHistoria, const Email& emailDev) {
    std::string codHist = codigoHistoria.getValor();
    std::string email = emailDev.getValor();

    if (!BD::historias.count(codHist)) return false;
    if (!BD::pessoas.count(email)) return false;

    // Apenas quem tem o papel DESENVOLVEDOR pode ser alocado a uma história
    if (BD::pessoas[email].getPapel().getValor() != "DESENVOLVEDOR") return false;

    BD::histToDev[codHist] = email;
    return true;
}

bool ServicoHistoriaDeUsuario::desassociarDoDesenvolvedor(const Codigo& codigoHistoria) {
    std::string codHist = codigoHistoria.getValor();
    if (!BD::historias.count(codHist)) return false;

    return BD::histToDev.erase(codHist) > 0;
}

bool ServicoHistoriaDeUsuario::obterDesenvolvedor(const Codigo& codigoHistoria, Email& emailDev) {
    std::string codHist = codigoHistoria.getValor();
    if (!BD::historias.count(codHist)) return false;

    if (!BD::histToDev.count(codHist)) return false;

    emailDev.setValor(BD::histToDev[codHist]);
    return true;
}

std::vector<Projeto> ServicoPessoa::obterProjetosResponsavel(const Email& email) {
    std::vector<Projeto> res;
    std::string emailStr = email.getValor();
    for (const auto& par : BD::projToScrumMaster) {
        if (par.second == emailStr) {
            if (BD::projetos.count(par.first)) {
                res.push_back(BD::projetos[par.first]);
            }
        }
    }
    return res;
}

std::vector<HistoriaDeUsuario> ServicoPessoa::obterHistoriasAlocadas(const Email& email) {
    std::vector<HistoriaDeUsuario> res;
    std::string emailStr = email.getValor();
    for (const auto& par : BD::histToDev) {
        if (par.second == emailStr) {
            if (BD::historias.count(par.first)) {
                res.push_back(BD::historias[par.first]);
            }
        }
    }
    return res;
}

std::vector<PlanoDeSprint> ServicoProjeto::obterSprints(const Codigo& codigoProjeto) {
    std::vector<PlanoDeSprint> res;
    std::string codProj = codigoProjeto.getValor();
    for (const auto& par : BD::planoToProj) {
        if (par.second == codProj) {
            if (BD::planos.count(par.first)) {
                res.push_back(BD::planos[par.first]);
            }
        }
    }
    return res;
}

std::vector<HistoriaDeUsuario> ServicoProjeto::obterHistorias(const Codigo& codigoProjeto) {
    std::vector<HistoriaDeUsuario> res;
    std::string codProj = codigoProjeto.getValor();
    for (const auto& par : BD::histToProj) {
        if (par.second == codProj) {
            if (BD::historias.count(par.first)) {
                res.push_back(BD::historias[par.first]);
            }
        }
    }
    return res;
}

std::vector<HistoriaDeUsuario> ServicoPlanoDeSprint::obterHistorias(const Codigo& codigoSprint) {
    std::vector<HistoriaDeUsuario> res;
    std::string codSprint = codigoSprint.getValor();
    for (const auto& par : BD::histToSprint) {
        if (par.second == codSprint) {
            if (BD::historias.count(par.first)) {
                res.push_back(BD::historias[par.first]);
            }
        }
    }
    return res;
}
