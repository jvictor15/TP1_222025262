// entidades.cpp
#include "entidades.hpp"

// ============================================================================
// Pessoa
// ============================================================================
void Pessoa::setEmail(const Email& email) { this->email = email; }
Email Pessoa::getEmail() const { return email; }

void Pessoa::setNome(const Nome& nome) { this->nome = nome; }
Nome Pessoa::getNome() const { return nome; }

void Pessoa::setSenha(const Senha& senha) { this->senha = senha; }
Senha Pessoa::getSenha() const { return senha; }

void Pessoa::setPapel(const Papel& papel) { this->papel = papel; }
Papel Pessoa::getPapel() const { return papel; }

// ============================================================================
// Projeto
// ============================================================================
void Projeto::setCodigo(const Codigo& codigo) { this->codigo = codigo; }
Codigo Projeto::getCodigo() const { return codigo; }

void Projeto::setNome(const Nome& nome) { this->nome = nome; }
Nome Projeto::getNome() const { return nome; }

void Projeto::setInicio(const Data& inicio) { this->inicio = inicio; }
Data Projeto::getInicio() const { return inicio; }

void Projeto::setTermino(const Data& termino) { this->termino = termino; }
Data Projeto::getTermino() const { return termino; }

// ============================================================================
// PlanoDeSprint
// ============================================================================
void PlanoDeSprint::setCodigo(const Codigo& codigo) { this->codigo = codigo; }
Codigo PlanoDeSprint::getCodigo() const { return codigo; }

void PlanoDeSprint::setObjetivo(const Texto& objetivo) { this->objetivo = objetivo; }
Texto PlanoDeSprint::getObjetivo() const { return objetivo; }

void PlanoDeSprint::setCapacidade(const Tempo& capacidade) { this->capacidade = capacidade; }
Tempo PlanoDeSprint::getCapacidade() const { return capacidade; }

// ============================================================================
// HistoriaDeUsuario
// ============================================================================
void HistoriaDeUsuario::setCodigo(const Codigo& codigo) { this->codigo = codigo; }
Codigo HistoriaDeUsuario::getCodigo() const { return codigo; }

void HistoriaDeUsuario::setTitulo(const Texto& titulo) { this->titulo = titulo; }
Texto HistoriaDeUsuario::getTitulo() const { return titulo; }

void HistoriaDeUsuario::setPapel(const Texto& papel) { this->papel = papel; }
Texto HistoriaDeUsuario::getPapel() const { return papel; }

void HistoriaDeUsuario::setAcao(const Texto& acao) { this->acao = acao; }
Texto HistoriaDeUsuario::getAcao() const { return acao; }

void HistoriaDeUsuario::setValor(const Texto& valor) { this->valor = valor; }
Texto HistoriaDeUsuario::getValor() const { return valor; }

void HistoriaDeUsuario::setEstimativa(const Tempo& estimativa) { this->estimativa = estimativa; }
Tempo HistoriaDeUsuario::getEstimativa() const { return estimativa; }

void HistoriaDeUsuario::setPrioridade(const Prioridade& prioridade) { this->prioridade = prioridade; }
Prioridade HistoriaDeUsuario::getPrioridade() const { return prioridade; }

void HistoriaDeUsuario::setEstado(const Estado& estado) { this->estado = estado; }
Estado HistoriaDeUsuario::getEstado() const { return estado; }
