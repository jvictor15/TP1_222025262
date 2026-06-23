// dominios.cpp
#include "dominios.hpp"

// -----------------------------------------------------------------------------
// Codigo
// -----------------------------------------------------------------------------
void Codigo::validar(const std::string& valor) const {
    if (valor.length() != 5) {
        throw std::invalid_argument("Codigo com tamanho invalido.");
    }
    for (int i = 0; i < 2; ++i) {
        if (!isupper(valor[i])) {
            throw std::invalid_argument("Duas primeiras posicoes devem ser letras maiusculas.");
        }
    }
    for (int i = 2; i < 5; ++i) {
        if (!isdigit(valor[i])) {
            throw std::invalid_argument("Tres ultimas posicoes devem ser digitos.");
        }
    }
}

void Codigo::setValor(const std::string& valor) {
    validar(valor);
    this->valor = valor;
}

// -----------------------------------------------------------------------------
// Data
// -----------------------------------------------------------------------------
void Data::validar(const std::string& valor) const {
    if (valor.length() != 10) throw std::invalid_argument("Tamanho de data incorreto.");
    if (valor[2] != '/' || valor[5] != '/') throw std::invalid_argument("Formato de data deve ser DD/MM/AAAA.");
    
    for (int i = 0; i < 10; ++i) {
        if (i == 2 || i == 5) continue;
        if (!isdigit(valor[i])) throw std::invalid_argument("Data deve conter apenas digitos e barras.");
    }

    int dia = std::stoi(valor.substr(0, 2));
    int mes = std::stoi(valor.substr(3, 2));
    int ano = std::stoi(valor.substr(6, 4));

    if (ano < 2000 || ano > 2999) throw std::invalid_argument("Ano fora da faixa permitida.");
    if (mes < 1 || mes > 12) throw std::invalid_argument("Mes invalido.");

    int diasPorMes[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if ((ano % 4 == 0 && ano % 100 != 0) || (ano % 400 == 0)) {
        diasPorMes[2] = 29;
    }

    if (dia < 1 || dia > diasPorMes[mes]) {
        throw std::invalid_argument("Dia invalido para o mes e ano.");
    }
}

void Data::setValor(const std::string& valor) {
    validar(valor);
    this->valor = valor;
}

// -----------------------------------------------------------------------------
// Email
// -----------------------------------------------------------------------------
void Email::validar(const std::string& valor) const {
    size_t posArroba = valor.find('@');
    if (posArroba == std::string::npos || posArroba == 0 || posArroba == valor.length() - 1) {
        throw std::invalid_argument("Email requer um unico '@' dividindo local e dominio.");
    }
    if (valor.find('@', posArroba + 1) != std::string::npos) {
        throw std::invalid_argument("Email nao pode ter multiplos '@'.");
    }

    std::string local = valor.substr(0, posArroba);
    std::string dominio = valor.substr(posArroba + 1);

    if (local.length() > 64) throw std::invalid_argument("Parte local excede 64 caracteres.");
    if (dominio.length() > 255) throw std::invalid_argument("Dominio excede 255 caracteres.");

    for (char c : local) {
        if (!isalnum(c) && c != '.' && c != '_' && c != '-') {
            throw std::invalid_argument("Parte local contem caracteres invalidos.");
        }
    }
    for (char c : dominio) {
        if (!isalnum(c) && c != '.' && c != '-') {
            throw std::invalid_argument("Dominio contem caracteres invalidos.");
        }
    }
}

void Email::setValor(const std::string& valor) {
    validar(valor);
    this->valor = valor;
}

// -----------------------------------------------------------------------------
// Estado
// -----------------------------------------------------------------------------
void Estado::validar(const std::string& valor) const {
    if (valor != "A FAZER" && valor != "FAZENDO" && valor != "FEITO") {
        throw std::invalid_argument("Estado invalido.");
    }
}

void Estado::setValor(const std::string& valor) {
    validar(valor);
    this->valor = valor;
}

// -----------------------------------------------------------------------------
// Nome
// -----------------------------------------------------------------------------
void Nome::validar(const std::string& valor) const {
    if (valor.empty() || valor.length() > 10) {
        throw std::invalid_argument("Nome deve possuir de 1 a 10 caracteres.");
    }
    if (valor.front() == ' ' || valor.back() == ' ') {
        throw std::invalid_argument("Nome nao pode iniciar ou terminar com espaco.");
    }
    for (char c : valor) {
        if (!isalpha(c) && c != ' ') {
            throw std::invalid_argument("Nome deve possuir apenas letras e espacos.");
        }
    }
}

void Nome::setValor(const std::string& valor) {
    validar(valor);
    this->valor = valor;
}

// -----------------------------------------------------------------------------
// Papel
// -----------------------------------------------------------------------------
void Papel::validar(const std::string& valor) const {
    if (valor != "DESENVOLVEDOR" && valor != "MESTRE SCRUM" && valor != "PROPRIETARIO DE PRODUTO") {
        throw std::invalid_argument("Papel invalido.");
    }
}

void Papel::setValor(const std::string& valor) {
    validar(valor);
    this->valor = valor;
}

// -----------------------------------------------------------------------------
// Prioridade
// -----------------------------------------------------------------------------
void Prioridade::validar(const std::string& valor) const {
    if (valor != "ALTA" && valor != "MEDIA" && valor != "BAIXA") {
        throw std::invalid_argument("Prioridade invalida.");
    }
}

void Prioridade::setValor(const std::string& valor) {
    validar(valor);
    this->valor = valor;
}

// -----------------------------------------------------------------------------
// Senha
// -----------------------------------------------------------------------------
void Senha::validar(const std::string& valor) const {
    if (valor.length() != 6) {
        throw std::invalid_argument("Senha deve ter exatamente 6 caracteres.");
    }

    bool temMaiuscula = false;
    bool temMinuscula = false;
    bool temDigito = false;

    for (size_t i = 0; i < valor.length(); ++i) {
        char c = valor[i];
        if (isupper(c)) temMaiuscula = true;
        else if (islower(c)) temMinuscula = true;
        else if (isdigit(c)) temDigito = true;
        else throw std::invalid_argument("Senha deve conter apenas letras e digitos.");

        if (i > 0) {
            char prev = valor[i - 1];
            if (isalpha(c) && isalpha(prev) && std::tolower(c) == std::tolower(prev)) {
                throw std::invalid_argument("Senha com letras repetidas em sequencia.");
            }
            if (isdigit(c) && isdigit(prev)) {
                throw std::invalid_argument("Senha com digitos em sequencia.");
            }
        }
    }

    if (!temMaiuscula || !temMinuscula || !temDigito) {
        throw std::invalid_argument("Senha deve conter maiuscula, minuscula e digito.");
    }
}

void Senha::setValor(const std::string& valor) {
    validar(valor);
    this->valor = valor;
}

// -----------------------------------------------------------------------------
// Tempo
// -----------------------------------------------------------------------------
void Tempo::validar(int valor) const {
    if (valor < 1 || valor > 365) {
        throw std::invalid_argument("Tempo invalido, deve ser de 1 a 365.");
    }
}

void Tempo::setValor(int valor) {
    validar(valor);
    this->valor = valor;
}

// -----------------------------------------------------------------------------
// Texto
// -----------------------------------------------------------------------------
void Texto::validar(const std::string& valor) const {
    if (valor.empty() || valor.length() > 40) {
        throw std::invalid_argument("Texto invalido: deve ter de 1 a 40 caracteres.");
    }
    
    auto isPontoOuEspaco = [](char c) {
        return c == '.' || c == ',' || c == ' ';
    };

    if (isPontoOuEspaco(valor.front()) || isPontoOuEspaco(valor.back())) {
        throw std::invalid_argument("Texto invalido: nao pode iniciar ou terminar com pontuacao/espaco.");
    }
    
    for (size_t i = 0; i < valor.length(); ++i) {
        char c = valor[i];
        if (!isalnum(c) && !isPontoOuEspaco(c)) {
            throw std::invalid_argument("Texto possui caractere nao permitido.");
        }
        
        if (i > 0) {
            if (isPontoOuEspaco(c) && isPontoOuEspaco(valor[i-1])) {
                throw std::invalid_argument("Texto invalido: presenca de pontuacoes/espacos duplos.");
            }
        }
    }
}

void Texto::setValor(const std::string& valor) {
    validar(valor);
    this->valor = valor;
}
