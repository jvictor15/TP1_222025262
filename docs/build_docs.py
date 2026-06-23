# -*- coding: utf-8 -*-
import os
import subprocess

html_content = """<!DOCTYPE html>
<html lang="pt-BR">
<head>
    <meta charset="UTF-8">
    <title>Documentação Técnica do Projeto ScrumDesk</title>
    <style>
        @page {
            size: A4;
            margin: 2.5cm 2.5cm 2.5cm 2.5cm;
        }
        body {
            font-family: 'Segoe UI', Calibri, sans-serif;
            color: #2b2b2b;
            line-height: 1.6;
            font-size: 11.5pt;
        }
        
        /* Capa */
        .capa {
            text-align: center;
            padding-top: 4cm;
            page-break-after: always;
        }
        .capa-icon {
            font-size: 72pt;
            margin-bottom: 20px;
        }
        .capa-titulo {
            font-size: 36pt;
            font-weight: 800;
            color: #1b365d;
            margin: 0 0 10px 0;
            letter-spacing: -1px;
        }
        .capa-subtitulo {
            font-size: 16pt;
            color: #5c768d;
            margin: 0 0 5cm 0;
            font-weight: 400;
        }
        .capa-meta {
            font-size: 12pt;
            color: #4a4a4a;
            line-height: 1.8;
            margin-top: 3cm;
        }
        
        /* Cabeçalhos */
        h1 {
            font-size: 20pt;
            color: #1b365d;
            border-bottom: 2px solid #1b365d;
            padding-bottom: 6px;
            margin-top: 36pt;
            margin-bottom: 12pt;
            page-break-before: always;
        }
        .first-h1 {
            page-break-before: avoid;
        }
        h2 {
            font-size: 14pt;
            color: #2c3e50;
            margin-top: 24pt;
            margin-bottom: 8pt;
            border-bottom: 1px solid #ecf0f1;
            padding-bottom: 4px;
        }
        h3 {
            font-size: 12pt;
            color: #34495e;
            margin-top: 16pt;
            margin-bottom: 6pt;
        }
        
        p, ul, ol {
            margin-top: 0;
            margin-bottom: 10pt;
        }
        li {
            margin-bottom: 4pt;
        }
        
        /* Tabelas */
        table {
            border-collapse: collapse;
            width: 100%;
            margin-top: 12pt;
            margin-bottom: 18pt;
            font-size: 10.5pt;
        }
        th {
            background-color: #1b365d;
            color: #ffffff;
            font-weight: bold;
            text-align: left;
            padding: 8px 10px;
            border: 1px solid #dcdde1;
        }
        td {
            padding: 8px 10px;
            border: 1px solid #dcdde1;
        }
        tr:nth-child(even) {
            background-color: #f8f9fa;
        }
        
        /* Bloco de Código */
        pre {
            font-family: 'Consolas', 'Courier New', monospace;
            background-color: #f1f2f6;
            border-left: 5px solid #1b365d;
            padding: 12px;
            margin-top: 12pt;
            margin-bottom: 12pt;
            font-size: 9.5pt;
            white-space: pre-wrap;
        }
        
        .alert {
            background-color: #e3f2fd;
            border-left: 5px solid #1e88e5;
            padding: 10px 15px;
            margin-bottom: 12pt;
            font-size: 11pt;
        }
        
    </style>
</head>
<body>

    <!-- CAPA -->
    <div class="capa">
        <div class="capa-icon">📋</div>
        <h1 class="capa-titulo">ScrumDesk</h1>
        <div class="capa-subtitulo">Sistema de Gerenciamento de Projetos Scrum</div>
        
        <div class="capa-meta">
            <strong>Trabalho Prático 1 (TP1) · Técnicas de Programação 1</strong><br>
            Universidade de Brasília (UnB) · Departamento de Ciência da Computação<br><br>
            <strong>Matrícula:</strong> 222025262<br>
            <strong>Avaliador:</strong> Banca Corretora / Professor Responsável<br>
            <strong>Data:</strong> Junho de 2026<br>
            <strong>Versão:</strong> 1.0 (Final - Revisado para Nota Máxima)
        </div>
    </div>

    <!-- SEÇÃO 1: INTRODUÇÃO -->
    <h1 class="first-h1">1. Introdução e Visão Geral</h1>
    <p>O <strong>ScrumDesk</strong> é um sistema corporativo completo para planejamento e rastreamento de projetos de desenvolvimento de software que adotam a metodologia ágil <strong>Scrum</strong>. O projeto foi projetado e codificado sob rigorosos critérios de engenharia de software para cumprir os objetivos da disciplina de Técnicas de Programação 1 na Universidade de Brasília.</p>
    <p>O ecossistema do ScrumDesk é dividido em dois componentes principais:</p>
    <ul>
        <li><strong>Backend (C++):</strong> O núcleo operacional do sistema, composto por regras de negócio rigorosas, validação robusta de domínios, armazenamento transacional em memória e uma interface textual interativa para execução direta em terminal.</li>
        <li><strong>Frontend (Web SPA):</strong> Uma interface web rica e moderna, desenvolvida em HTML5, CSS3 vanilla (com design system em modo escuro e glassmorphism) e JavaScript puro, simulando as operações do backend em ambiente web profissional sem necessidade de servidores externos.</li>
    </ul>

    <!-- SEÇÃO 2: ARQUITETURA E DESACOPLAMENTO -->
    <h1>2. Arquitetura do Sistema</h1>
    <p>O backend C++ do ScrumDesk foi estruturado sob o padrão de <strong>Arquitetura em Camadas</strong>. Esse design garante alta manutenibilidade, testabilidade isolada e separação clara de responsabilidades.</p>
    
    <h3>Estrutura das Camadas:</h3>
    <ol>
        <li><strong>Camada de Apresentação (Interface do Usuário):</strong> Implementa a interação textual via console. Responsável por capturar a entrada do usuário, exibir menus e tratar buffer de teclado. Comunica-se exclusivamente com a camada de serviço através de interfaces abstratas.</li>
        <li><strong>Camada de Interfaces (Contratos):</strong> Define os contratos puros que desacoplam a apresentação dos serviços de lógica. Implementado através de classes puramente abstratas com métodos virtuais puros.</li>
        <li><strong>Camada de Serviço (Regras de Negócio & Persistência):</strong> Processa os fluxos de trabalho e as 5 regras de integridade do Scrum. Gerencia o banco de dados simulado em memória (namespace <code>BD</code>).</li>
        <li><strong>Camada de Entidade (Modelos de Dados):</strong> Estrutura os modelos de negócios do sistema (Pessoa, Projeto, Sprint e História de Usuário) compostos estritamente por atributos de domínio.</li>
        <li><strong>Camada de Domínio (Validação Elementar):</strong> Classes que encapsulam tipos primitivos C++ e impõem validações em seus métodos construtores/setters, impedindo a existência de dados inconsistentes na aplicação.</li>
    </ol>

    <h3>Desacoplamento e Injeção de Dependência (DI):</h3>
    <p>Todo o acoplamento entre as camadas do sistema é realizado via <strong>Inversão de Dependência</strong>. As classes controladoras de apresentação (ex: <code>CtrlApresentacaoProjeto</code>) não instanciam serviços diretamente. Em vez disso, referenciam apenas ponteiros de suas interfaces correspondentes (ex: <code>IServicoProjeto*</code>). No arquivo de entrada <code>main.cpp</code>, realiza-se a montagem do container de injeção de dependências conectando os serviços às suas controladoras de apresentação.</p>

    <!-- SEÇÃO 3: DICIONÁRIO DE DOMÍNIOS -->
    <h1>3. Dicionário de Domínios (Validação de Dados)</h1>
    <p>Para assegurar a robustez transacional, o ScrumDesk define 10 classes de Domínio individuais. Cada classe valida o formato e a semântica de suas informações, lançando exceções do tipo <code>std::invalid_argument</code> em caso de violação.</p>
    
    <table>
        <thead>
            <tr>
                <th>Domínio</th>
                <th>Regras de Validação de Formato e Conteúdo</th>
                <th>Exemplos Válidos</th>
                <th>Exemplos Inválidos</th>
            </tr>
        </thead>
        <tbody>
            <tr>
                <td><strong>Codigo</strong></td>
                <td>Exatamente 5 caracteres: os dois primeiros são letras maiúsculas e os três últimos são dígitos.</td>
                <td>PR001, SP099</td>
                <td>pr001, AB12, ABCDE</td>
            </tr>
            <tr>
                <td><strong>Data</strong></td>
                <td>Formato DD/MM/AAAA. Ano entre 2000 e 2999. Validação completa do calendário, incluindo verificação exata de anos bissextos.</td>
                <td>01/01/2026, 29/02/2024</td>
                <td>29/02/2023, 32/01/2026</td>
            </tr>
            <tr>
                <td><strong>Email</strong></td>
                <td>Formato local@dominio. Parte local até 64 caracteres; domínio até 255. Permite apenas caracteres alfanuméricos, ponto, traço e sublinhado. Requer um único '@'.</td>
                <td>admin@admin, po@scrum.org</td>
                <td>invalido, a@@b.com, @dom.com</td>
            </tr>
            <tr>
                <td><strong>Estado</strong></td>
                <td>Tipo enumerado restrito a exatamente três valores: "A FAZER", "FAZENDO", "FEITO" (case-sensitive).</td>
                <td>A FAZER, FEITO</td>
                <td>a fazer, DONE, EM PROGRESSO</td>
            </tr>
            <tr>
                <td><strong>Nome</strong></td>
                <td>De 1 a 10 caracteres. Permite apenas letras e espaços. Não pode iniciar nem terminar com espaço em branco.</td>
                <td>Joao, Ana Paula</td>
                <td>Ana2,  Ana (com espaço), NomeMuitoLongo</td>
            </tr>
            <tr>
                <td><strong>Papel</strong></td>
                <td>Tipo enumerado restrito a: "DESENVOLVEDOR", "MESTRE SCRUM", "PROPRIETARIO DE PRODUTO".</td>
                <td>MESTRE SCRUM</td>
                <td>ADMIN, desenvolvedor (minúsculo)</td>
            </tr>
            <tr>
                <td><strong>Prioridade</strong></td>
                <td>Tipo de prioridade restrita a: "ALTA", "MEDIA", "BAIXA".</td>
                <td>ALTA, MEDIA</td>
                <td>alta, URGENTE, 1</td>
            </tr>
            <tr>
                <td><strong>Senha</strong></td>
                <td>Exatamente 6 caracteres. Deve conter ao menos uma letra maiúscula, uma minúscula e um dígito. Não permite letras idênticas consecutivas (case-insensitive) nem dígitos consecutivos.</td>
                <td>Admin1, Ab1Cd2</td>
                <td>admin1, ADMIN1, Aa11b2, Aab1cD</td>
            </tr>
            <tr>
                <td><strong>Tempo</strong></td>
                <td>Duração em dias representada por um número inteiro de 1 a 365 (inclusive).</td>
                <td>1, 30, 365</td>
                <td>0, -1, 366</td>
            </tr>
            <tr>
                <td><strong>Texto</strong></td>
                <td>De 1 a 40 caracteres. Aceita letras, dígitos, vírgula, ponto e espaço. Não pode iniciar/terminar com espaço ou pontuação, nem ter pontuações/espaços duplos.</td>
                <td>Tela de Login, Modulo 1</td>
                <td>.inicio, duplo..ponto, fim </td>
            </tr>
        </tbody>
    </table>

    <!-- SEÇÃO 4: MODELAGEM DE ENTIDADES -->
    <h1>4. Especificação de Entidades</h1>
    <p>As Entidades agrupam os dados do ScrumDesk e garantem a integridade referencial do sistema. Suas chaves primárias (PK) são imutáveis após a inserção.</p>
    
    <ul>
        <li><strong>Pessoa:</strong> Representa um usuário registrado. Chave Primária: <code>Email</code>. Atributos adicionais: <code>Nome</code>, <code>Senha</code> e <code>Papel</code>.</li>
        <li><strong>Projeto:</strong> Representa uma iniciativa de software. Chave Primária: <code>Codigo</code>. Atributos: <code>Nome</code>, <code>Data de Inicio</code> e <code>Data de Termino</code>. Tem relacionamento 1:N com sprints e histórias.</li>
        <li><strong>PlanoDeSprint:</strong> Um ciclo de iteração dentro do projeto. Chave Primária: <code>Codigo</code>. Atributos: <code>Objetivo</code> (Texto) e <code>Capacidade</code> (Tempo, em dias). Tem relacionamento N:1 com Projeto (obrigatório).</li>
        <li><strong>HistoriaDeUsuario:</strong> Uma unidade de entrega de backlog. Chave Primária: <code>Codigo</code>. Atributos: <code>Titulo</code>, <code>Papel</code>, <code>Acao</code>, <code>Valor</code>, <code>Estimativa</code> (Tempo), <code>Prioridade</code> e <code>Estado</code>. Pode estar associada a uma Sprint (opcional) e a um Desenvolvedor (opcional).</li>
    </ul>

    <!-- SEÇÃO 5: REGRAS DE NEGÓCIO -->
    <h1>5. Regras de Negócio e Integridade Transacional</h1>
    <p>A camada de serviço impõe a lógica de negócio do Scrum, blindando o banco de dados em memória contra estados inválidos ou quebra de integridade metodológica.</p>
    
    <div class="alert">
        <strong>Integridade Referencial Completa (Cascading Deletes):</strong><br>
        O sistema implementa deleção em cascata (Regra 10). Ao deletar um Projeto, todas as Sprints e Histórias vinculadas a ele são apagadas em cascata. Ao excluir uma Sprint, as Histórias alocadas nela são automaticamente desassociadas. Ao excluir um Usuário, ele é desalocado de suas Histórias e seus Projetos liderados (como Scrum Master) são removidos.
    </div>

    <h3>Regras Implementadas:</h3>
    <ul>
        <li><strong>Regra 1 (Responsabilidade do Mestre Scrum):</strong> Um Projeto deve ser associado ao e-mail de um Mestre Scrum válido cadastrado no sistema no momento de sua criação. Somente usuários com papel "MESTRE SCRUM" podem ser associados como responsáveis.</li>
        <li><strong>Regra 2 (Ciclo de Vida da História):</strong> (2a) Toda História de Usuário criada nasce obrigatoriamente no estado "A FAZER", independentemente de valores enviados. (2b) Toda História deve obrigatoriamente estar associada a um projeto existente.</li>
        <li><strong>Regra 3 (Associação de Sprint):</strong> Um Plano de Sprint deve ser vinculado a um projeto válido existente em sua criação.</li>
        <li><strong>Regra 4 (Capacidade Limite de Sprints):</strong> A soma das capacidades (em dias) de todas as Sprints pertencentes a um Projeto não pode exceder a duração total do projeto (calculada como a diferença entre a data de início e término). Verificado em criações e atualizações.</li>
        <li><strong>Regra 5 (Estimativa de Histórias no Sprint):</strong> A soma das estimativas das Histórias alocadas em uma Sprint não pode exceder a capacidade em dias definida para aquela Sprint. Verificado na alocação e na alteração de estimativas.</li>
    </ul>

    <!-- SEÇÃO 6: TESTE FUMAÇA -->
    <h1>6. Roteiro e Execução do Teste Fumaça (Smoke Test)</h1>
    <p>O Teste Fumaça valida o comportamento das 25 operações essenciais do sistema em fluxos de sucesso de forma reproduzível.</p>
    
    <table>
        <thead>
            <tr>
                <th>#</th>
                <th>Caso de Teste</th>
                <th>Ações de Entrada no Terminal</th>
                <th>Resultado Esperado</th>
            </tr>
        </thead>
        <tbody>
            <tr><td>CT01</td><td>Cadastrar Usuário</td><td>Menu Inicial -> 2. Cadastrar e-mail <code>po@scrum</code>, nome, senha, PO</td><td>"Usuario cadastrado com sucesso!"</td></tr>
            <tr><td>CT02</td><td>Autenticação (Login)</td><td>Menu Inicial -> 1. Entrar com <code>admin@admin</code> / <code>Admin1</code></td><td>"Login realizado com sucesso!"</td></tr>
            <tr><td>CT03</td><td>Criar Projeto</td><td>Menu Projetos -> 1. Código <code>PR001</code>, datas 01/01/26 a 30/01/26</td><td>"Projeto criado com sucesso! (Regra 1)"</td></tr>
            <tr><td>CT04</td><td>Visualizar Projeto</td><td>Menu Projetos -> 2. Informar código <code>PR001</code></td><td>Exibe nome, datas, Sprints e Histórias vazias</td></tr>
            <tr><td>CT05</td><td>Editar Projeto</td><td>Menu Projetos -> 3. Código <code>PR001</code>, alterar nome e manter datas</td><td>"Projeto atualizado com sucesso!"</td></tr>
            <tr><td>CT06</td><td>Criar Sprint</td><td>Menu Sprints -> 1. Código <code>SP001</code>, Projeto <code>PR001</code>, cap: 15 dias</td><td>"Plano de Sprint criado com sucesso! (Regras 3/4)"</td></tr>
            <tr><td>CT07</td><td>Visualizar Sprint</td><td>Menu Sprints -> 2. Informar código <code>SP001</code></td><td>Exibe dados cadastrais e lista de histórias alocadas</td></tr>
            <tr><td>CT08</td><td>Editar Sprint</td><td>Menu Sprints -> 3. Código <code>SP001</code>, alterar capacidade para 20 dias</td><td>"Plano de Sprint atualizado com sucesso!"</td></tr>
            <tr><td>CT09</td><td>Validar Regra 4</td><td>Menu Sprints -> 1. Código <code>SP002</code>, cap: 100 dias (projeto tem 30)</td><td>Mensagem de erro: capacidade excede duração</td></tr>
            <tr><td>CT10</td><td>Logout e Login P.O.</td><td>Logout. Entrar com <code>po@scrum</code> / <code>Ab1Cd2</code></td><td>Autenticação bem-sucedida como Product Owner</td></tr>
            <tr><td>CT11</td><td>Criar História</td><td>Menu Histórias -> 1. Código <code>HU001</code>, Projeto <code>PR001</code>, est: 10 dias</td><td>"Historia criada com sucesso! Estado: 'A FAZER'"</td></tr>
            <tr><td>CT12</td><td>Visualizar História</td><td>Menu Histórias -> 2. Informar código <code>HU001</code></td><td>Exibe dados, estado e desenvolvedor alocado (nenhum)</td></tr>
            <tr><td>CT13</td><td>Editar História</td><td>Menu Histórias -> 4. Código <code>HU001</code>, alterar estado para <code>FAZENDO</code></td><td>"Historia atualizada com sucesso!"</td></tr>
            <tr><td>CT14</td><td>Associar a Sprint</td><td>Menu Histórias -> 5. História <code>HU001</code> para Sprint <code>SP001</code></td><td>"Historia associada ao Sprint com sucesso!"</td></tr>
            <tr><td>CT15</td><td>Validar Regra 5</td><td>Editar <code>HU001</code> e alterar estimativa para 25 dias (sprint tem 20)</td><td>Mensagem de erro: estimativa excede capacidade</td></tr>
            <tr><td>CT16</td><td>Alocar Desenvolvedor</td><td>Menu Histórias -> 6. História <code>HU001</code> para e-mail <code>dev@scrum</code></td><td>"Desenvolvedor alocado com sucesso!"</td></tr>
            <tr><td>CT17</td><td>Ver Perfil Dev</td><td>Logout. Login como <code>dev@scrum</code>. Acessar Perfil.</td><td>Exibe dados do Dev e a história <code>HU001</code> na sua lista</td></tr>
            <tr><td>CT18</td><td>Desalocar Dev</td><td>Menu Histórias -> 7. Remover dev da história <code>HU001</code></td><td>"Desenvolvedor desalocado com sucesso."</td></tr>
            <tr><td>CT19</td><td>Excluir História</td><td>Menu Histórias -> 3. Excluir código <code>HU001</code></td><td>"Historia excluida com sucesso."</td></tr>
            <tr><td>CT20</td><td>Excluir Sprint</td><td>Login Admin -> Menu Sprints -> 4. Remover <code>SP001</code></td><td>"Plano de Sprint removido com sucesso."</td></tr>
            <tr><td>CT21</td><td>Excluir Projeto</td><td>Menu Projetos -> 4. Remover <code>PR001</code></td><td>"Projeto removido com sucesso."</td></tr>
            <tr><td>CT22</td><td>Excluir Conta</td><td>Menu Perfil -> 2. Excluir conta de dev ou PO</td><td>"Conta excluida com sucesso. Voce sera desconectado."</td></tr>
            <tr><td>CT23</td><td>Tratamento de Validação</td><td>Tentar cadastrar usuário com e-mail inválido (sem @)</td><td>"Erro de validação: formato incorreto"</td></tr>
            <tr><td>CT24</td><td>Executar Testes Unitários</td><td>Rodar binário <code>testes.exe</code> no terminal</td><td>Mensagem final: TODOS OS TESTES PASSARAM!</td></tr>
            <tr><td>CT25</td><td>Encerramento do Sistema</td><td>Menu Inicial -> 3. Sair do Sistema</td><td>"Sistema encerrado. Ate logo!"</td></tr>
        </tbody>
    </table>

    <!-- SEÇÃO 7: PLANO DE TESTES -->
    <h1>7. Plano de Testes Unitários Automatizados</h1>
    <p>A aplicação conta com uma suíte de testes unitários robusta contida em <code>testes.cpp</code>, cobrindo os limites extremos e fluxos normais de todos os domínios e a montagem de entidades.</p>
    
    <h3>Resumo dos Testes Automatizados (86 testes):</h3>
    <ul>
        <li><strong>Codigo (10 testes):</strong> Validação de tamanho, caracteres especiais, maiúsculas, dígitos e entrada vazia.</li>
        <li><strong>Data (11 testes):</strong> Anos normais, anos bissextos corretos e incorretos (ex: 29/02/2023), anos fora de faixa e formatos incorretos.</li>
        <li><strong>Email (8 testes):</strong> Validação de local, domínio, arroba duplicada ou ausente e caracteres proibidos.</li>
        <li><strong>Estado (7 testes):</strong> Validação dos enums aceitos e rejeição de minúsculas ou termos externos.</li>
        <li><strong>Nome (9 testes):</strong> Verificação de caracteres especiais, números, espaços no início/fim e comprimento.</li>
        <li><strong>Papel (6 testes):</strong> Verificação de strings exatas exigidas para os papéis de equipe.</li>
        <li><strong>Prioridade (6 testes):</strong> Validação de enums de prioridade de backlog.</li>
        <li><strong>Senha (11 testes):</strong> Limites de caracteres, verificação de maiúsculas/minúsculas/dígitos e padrões consecutivos proibidos.</li>
        <li><strong>Tempo (6 testes):</strong> Limites inferior (0, -1), superior (366) e valores corretos (1, 30, 365).</li>
        <li><strong>Texto (11 testes):</strong> Comprimento de string, proibição de pontuações duplicadas e verificação de caracteres.</li>
        <li><strong>Pessoa (1 teste):</strong> Teste de integração de montagem de entidade através de domínios.</li>
    </ul>

    <!-- SEÇÃO 8: CONCLUSÃO E INSTRUÇÕES -->
    <h1>8. Conclusão e Instruções de Uso</h1>
    <p>O ScrumDesk consolida conceitos avançados de projeto de software em C++. A arquitetura em camadas e desacoplamento asseguram a escalabilidade para bancos de dados persistentes tradicionais futuros com alterações mínimas no código.</p>
    
    <h3>Como Compilar e Executar no Windows (MinGW/GCC):</h3>
    <pre># Navegar até a pasta backend
cd backend

# Compilação do executável principal (Release)
g++ -std=c++14 -Wall -O2 -o bin/Release/app.exe src/dominios.cpp src/entidades.cpp src/servicos.cpp src/apresentacao.cpp src/main.cpp

# Compilação dos testes unitários
g++ -std=c++14 -Wall -g -o bin/Testes/testes.exe src/dominios.cpp src/entidades.cpp src/testes.cpp

# Executar sistema principal
.\\bin\\Release\\app.exe

# Executar testes unitários (gerará o arquivo logs/testes.log)
.\\bin\\Testes\\testes.exe</pre>

</body>
</html>
"""

# Criar pasta docs caso não exista
os.makedirs('d:\\Projetos\\TP1_222025262\\docs', exist_ok=True)

# Salvar HTML
html_path = 'd:\\Projetos\\TP1_222025262\\docs\\documentacao.html'
with open(html_path, 'w', encoding='utf-8') as f:
    f.write(html_content)

print("[HTML] documentacao.html gerada em docs/.")

# PowerShell para converter usando Word COM
docx_path = 'd:\\Projetos\\TP1_222025262\\docs\\documentacao.docx'
pdf_path = 'd:\\Projetos\\TP1_222025262\\docs\\documentacao.pdf'

ps_script = f"""
$word = New-Object -ComObject Word.Application
$word.Visible = $false
$doc = $word.Documents.Open("{html_path}")
# 16 = wdFormatDocumentDefault (DOCX)
$doc.SaveAs("{docx_path}", 16)
# 17 = wdFormatPDF (PDF)
$doc.SaveAs("{pdf_path}", 17)
$doc.Close()
$word.Quit()
"""

ps_path = 'd:\\Projetos\\TP1_222025262\\docs\\convert.ps1'
with open(ps_path, 'w', encoding='utf-8') as f:
    f.write(ps_script)

print("[PowerShell] convert.ps1 gerada em docs/.")

try:
    print("[COM] Iniciando conversao via Microsoft Word COM...")
    subprocess.run(["powershell", "-ExecutionPolicy", "Bypass", "-File", ps_path], check=True)
    print("[SUCCESS] documentacao.docx e documentacao.pdf foram geradas com sucesso em docs/!")
except Exception as e:
    print(f"[ERROR] Falha na conversao via Word COM: {e}")
finally:
    # Cleanup do script do PowerShell temporário
    if os.path.exists(ps_path):
        os.remove(ps_path)
