// apresentacao.hpp
#ifndef APRESENTACAO_HPP
#define APRESENTACAO_HPP

#include "interfaces.hpp"

// ============================================================================
// INTERFACES DE APRESENTAÇÃO
// ============================================================================
class IApresentacaoAutenticacao {
public:
    virtual ~IApresentacaoAutenticacao() {}
    virtual bool autenticar(Email* email) = 0;
    virtual void setServicoPessoa(IServicoPessoa* servico) = 0;
};

class IApresentacaoPessoa {
public:
    virtual ~IApresentacaoPessoa() {}
    virtual void cadastrar() = 0;
    virtual void executar(const Email& emailLogado) = 0;
    virtual void setServicoPessoa(IServicoPessoa* servico) = 0;
};

class IApresentacaoProjeto {
public:
    virtual ~IApresentacaoProjeto() {}
    virtual void executar(const Email& emailLogado) = 0;
    virtual void setServicoProjeto(IServicoProjeto* servico) = 0;
    virtual void setServicoPessoa(IServicoPessoa* servico) = 0;
};

class IApresentacaoPlanoDeSprint {
public:
    virtual ~IApresentacaoPlanoDeSprint() {}
    virtual void executar(const Email& emailLogado) = 0;
    virtual void setServicoPlanoDeSprint(IServicoPlanoDeSprint* servico) = 0;
    virtual void setServicoPessoa(IServicoPessoa* servico) = 0;
};

class IApresentacaoHistoriaDeUsuario {
public:
    virtual ~IApresentacaoHistoriaDeUsuario() {}
    virtual void executar(const Email& emailLogado) = 0;
    virtual void setServicoHistoriaDeUsuario(IServicoHistoriaDeUsuario* servico) = 0;
    virtual void setServicoPessoa(IServicoPessoa* servico) = 0;
};


// ============================================================================
// CONTROLADORAS DE APRESENTAÇÃO (IMPLEMENTAÇÕES)
// ============================================================================
class CtrlApresentacaoAutenticacao : public IApresentacaoAutenticacao {
private:
    IServicoPessoa* servicoPessoa;
public:
    bool autenticar(Email* email) override;
    void setServicoPessoa(IServicoPessoa* servico) override { servicoPessoa = servico; }
};

class CtrlApresentacaoPessoa : public IApresentacaoPessoa {
private:
    IServicoPessoa* servicoPessoa;
public:
    void cadastrar() override;
    void executar(const Email& emailLogado) override;
    void setServicoPessoa(IServicoPessoa* servico) override { servicoPessoa = servico; }
};

class CtrlApresentacaoProjeto : public IApresentacaoProjeto {
private:
    IServicoProjeto* servicoProjeto;
    IServicoPessoa* servicoPessoa;
public:
    void executar(const Email& emailLogado) override;
    void setServicoProjeto(IServicoProjeto* servico) override { servicoProjeto = servico; }
    void setServicoPessoa(IServicoPessoa* servico) override { servicoPessoa = servico; }
};

class CtrlApresentacaoPlanoDeSprint : public IApresentacaoPlanoDeSprint {
private:
    IServicoPlanoDeSprint* servicoPlano;
    IServicoPessoa* servicoPessoa;
public:
    void executar(const Email& emailLogado) override;
    void setServicoPlanoDeSprint(IServicoPlanoDeSprint* servico) override { servicoPlano = servico; }
    void setServicoPessoa(IServicoPessoa* servico) override { servicoPessoa = servico; }
};

class CtrlApresentacaoHistoriaDeUsuario : public IApresentacaoHistoriaDeUsuario {
private:
    IServicoHistoriaDeUsuario* servicoHistoria;
    IServicoPessoa* servicoPessoa;
public:
    void executar(const Email& emailLogado) override;
    void setServicoHistoriaDeUsuario(IServicoHistoriaDeUsuario* servico) override { servicoHistoria = servico; }
    void setServicoPessoa(IServicoPessoa* servico) override { servicoPessoa = servico; }
};


// ============================================================================
// CONTROLADORA PRINCIPAL
// ============================================================================
class CtrlApresentacaoControle {
private:
    IApresentacaoAutenticacao* ctrlAutenticacao;
    IApresentacaoPessoa* ctrlPessoa;
    IApresentacaoProjeto* ctrlProjeto;
    IApresentacaoPlanoDeSprint* ctrlPlano;
    IApresentacaoHistoriaDeUsuario* ctrlHistoria;

    void menuLogado(const Email& emailLogado);
public:
    void executar();
    
    void setCtrlApresentacaoAutenticacao(IApresentacaoAutenticacao* c) { ctrlAutenticacao = c; }
    void setCtrlApresentacaoPessoa(IApresentacaoPessoa* c) { ctrlPessoa = c; }
    void setCtrlApresentacaoProjeto(IApresentacaoProjeto* c) { ctrlProjeto = c; }
    void setCtrlApresentacaoPlanoDeSprint(IApresentacaoPlanoDeSprint* c) { ctrlPlano = c; }
    void setCtrlApresentacaoHistoriaDeUsuario(IApresentacaoHistoriaDeUsuario* c) { ctrlHistoria = c; }
};

#endif // APRESENTACAO_HPP
