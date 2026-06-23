/* ============================================================
   ScrumDesk · main.js
   Sistema de Gerenciamento Scrum – TP1 (Front-End SPA)
   Mirrors the C++ domain validation and business rules.
   ============================================================ */

'use strict';

// ════════════════════════════════════════════════════════════
// §1  IN-MEMORY STORE  (mirrors namespace BD in servicos.cpp)
// ════════════════════════════════════════════════════════════
const store = {
  // Entities (keyed by PK)
  pessoas:  new Map(),
  projetos: new Map(),
  sprints:  new Map(),
  historias: new Map(),

  // Relationship maps
  projetoMestre:  new Map(), // codigoProjeto  → emailMestre
  sprintProjeto:  new Map(), // codigoSprint   → codigoProjeto
  historiaProj:   new Map(), // codigoHistoria → codigoProjeto
  historiaSprint: new Map(), // codigoHistoria → codigoSprint

  // Session
  currentUser: null,
  currentPage: 'login',
};

/** Seed initial data so the dashboard looks populated on first login */
function seedData() {
  // Default users
  store.pessoas.set('admin@admin',  { email: 'admin@admin',  nome: 'Admin',  senha: 'Admin1', papel: 'MESTRE SCRUM' });
  store.pessoas.set('dev@scrum',    { email: 'dev@scrum',    nome: 'Carlos', senha: 'Cd1Ef2', papel: 'DESENVOLVEDOR' });
  store.pessoas.set('po@scrum',     { email: 'po@scrum',     nome: 'Ana',    senha: 'Ab1Cd2', papel: 'PROPRIETARIO DE PRODUTO' });

  // Project
  store.projetos.set('PR001', { codigo:'PR001', nome:'Portal do Cliente', inicio:'01/01/2026', termino:'30/06/2026' });
  store.projetoMestre.set('PR001', 'admin@admin');

  // Sprints
  store.sprints.set('SP001', { codigo:'SP001', objetivo:'Autenticacao e perfil', capacidade:30 });
  store.sprintProjeto.set('SP001', 'PR001');
  store.sprints.set('SP002', { codigo:'SP002', objetivo:'Dashboard e relatorios', capacidade:25 });
  store.sprintProjeto.set('SP002', 'PR001');

  // Stories
  const addHist = (data, proj, sprint) => {
    store.historias.set(data.codigo, data);
    store.historiaProj.set(data.codigo, proj);
    if (sprint) store.historiaSprint.set(data.codigo, sprint);
  };
  addHist({ codigo:'HU001', titulo:'Tela de Login',    papel:'Cliente',   acao:'Autenticar',        valor:'Seguranca',   estimativa:5,  prioridade:'ALTA',  estado:'FEITO'  }, 'PR001','SP001');
  addHist({ codigo:'HU002', titulo:'Recuperar Senha',  papel:'Usuario',   acao:'Redefinir acesso',  valor:'Autonomia',   estimativa:4,  prioridade:'MEDIA', estado:'FEITO'  }, 'PR001','SP001');
  addHist({ codigo:'HU003', titulo:'Perfil do Usuario',papel:'Usuario',   acao:'Editar dados',      valor:'Personalizacao', estimativa:8, prioridade:'MEDIA',estado:'FAZENDO'}, 'PR001','SP001');
  addHist({ codigo:'HU004', titulo:'Dashboard Inicial',papel:'Gerente',   acao:'Visualizar metricas',valor:'Decisao',    estimativa:10, prioridade:'ALTA',  estado:'FAZENDO'}, 'PR001','SP002');
  addHist({ codigo:'HU005', titulo:'Exportar PDF',     papel:'Diretor',   acao:'Baixar relatorio',  valor:'Registro',    estimativa:6,  prioridade:'BAIXA', estado:'A FAZER'}, 'PR001','SP002');
  addHist({ codigo:'HU006', titulo:'Notificacoes Email',papel:'Sistema',  acao:'Enviar alertas',    valor:'Proatividade',estimativa:5,  prioridade:'MEDIA', estado:'A FAZER'}, 'PR001');
}

seedData();

// ════════════════════════════════════════════════════════════
// §2  DOMAIN VALIDATION  (mirrors C++ domain classes)
// ════════════════════════════════════════════════════════════
const domain = {

  /** Codigo: exactly 5 chars; first 2 = uppercase letters; last 3 = digits */
  codigo(v) {
    if (!v || v.length !== 5)       throw new Error('Código deve ter exatamente 5 caracteres.');
    if (!/^[A-Z]{2}/.test(v))       throw new Error('Os 2 primeiros caracteres devem ser letras maiúsculas.');
    if (!/\d{3}$/.test(v))          throw new Error('Os 3 últimos caracteres devem ser dígitos.');
  },

  /** Data: DD/MM/AAAA; valid calendar date; year 2000–2999; leap years */
  data(v) {
    if (!v || v.length !== 10)         throw new Error('Data deve ter o formato DD/MM/AAAA.');
    if (v[2] !== '/' || v[5] !== '/') throw new Error('Formato inválido. Use DD/MM/AAAA.');
    const [dd, mm, yyyy] = v.split('/').map(Number);
    if (!dd || !mm || !yyyy)           throw new Error('Data contém valores inválidos.');
    if (yyyy < 2000 || yyyy > 2999)    throw new Error('Ano deve estar entre 2000 e 2999.');
    if (mm < 1 || mm > 12)             throw new Error('Mês inválido (1–12).');
    const maxDia = [0,31,28,31,30,31,30,31,31,30,31,30,31];
    const bissexto = (yyyy % 4 === 0 && yyyy % 100 !== 0) || (yyyy % 400 === 0);
    if (bissexto) maxDia[2] = 29;
    if (dd < 1 || dd > maxDia[mm])     throw new Error(`Dia inválido para ${mm}/${yyyy}.`);
  },

  /** Email: local@domain; local ≤ 64; domain ≤ 255; chars: a-z A-Z 0-9 . _ - */
  email(v) {
    if (!v) throw new Error('Email é obrigatório.');
    const at = v.indexOf('@');
    if (at <= 0 || at === v.length - 1) throw new Error('Email deve ter formato local@domínio.');
    if (v.indexOf('@', at + 1) !== -1)  throw new Error('Email não pode ter múltiplos "@".');
    const [local, dom] = [v.slice(0, at), v.slice(at + 1)];
    if (local.length > 64)              throw new Error('Parte local excede 64 caracteres.');
    if (dom.length > 255)               throw new Error('Domínio excede 255 caracteres.');
    if (!/^[a-zA-Z0-9._\-]+$/.test(local)) throw new Error('Parte local contém caracteres inválidos.');
    if (!/^[a-zA-Z0-9.\-]+$/.test(dom))    throw new Error('Domínio contém caracteres inválidos.');
  },

  /** Estado: enum "A FAZER" | "FAZENDO" | "FEITO" */
  estado(v) {
    if (!['A FAZER','FAZENDO','FEITO'].includes(v))
      throw new Error('Estado deve ser: A FAZER, FAZENDO ou FEITO.');
  },

  /** Nome: 1–10 chars; letters (incl. accented) and spaces; no leading/trailing space */
  nome(v) {
    if (!v || v.length > 10)              throw new Error('Nome deve ter de 1 a 10 caracteres.');
    if (v.startsWith(' ') || v.endsWith(' ')) throw new Error('Nome não pode começar ou terminar com espaço.');
    if (!/^[\p{L} ]+$/u.test(v))          throw new Error('Nome deve conter apenas letras e espaços.');
  },

  /** Papel: enum "DESENVOLVEDOR" | "MESTRE SCRUM" | "PROPRIETARIO DE PRODUTO" */
  papel(v) {
    if (!['DESENVOLVEDOR','MESTRE SCRUM','PROPRIETARIO DE PRODUTO'].includes(v))
      throw new Error('Papel inválido.');
  },

  /** Prioridade: enum "ALTA" | "MEDIA" | "BAIXA" */
  prioridade(v) {
    if (!['ALTA','MEDIA','BAIXA'].includes(v))
      throw new Error('Prioridade deve ser: ALTA, MEDIA ou BAIXA.');
  },

  /** Senha: exactly 6 chars; ≥1 upper; ≥1 lower; ≥1 digit; no consecutive same letters; no consecutive digits */
  senha(v) {
    if (!v || v.length !== 6)      throw new Error('Senha deve ter exatamente 6 caracteres.');
    if (!/[A-Z]/.test(v))          throw new Error('Senha deve conter ao menos uma letra maiúscula.');
    if (!/[a-z]/.test(v))          throw new Error('Senha deve conter ao menos uma letra minúscula.');
    if (!/\d/.test(v))             throw new Error('Senha deve conter ao menos um dígito.');
    if (!/^[a-zA-Z0-9]+$/.test(v)) throw new Error('Senha deve conter apenas letras e dígitos.');
    for (let i = 1; i < v.length; i++) {
      if (/[a-zA-Z]/.test(v[i]) && v[i].toLowerCase() === v[i-1].toLowerCase())
        throw new Error('Senha não pode ter letras iguais consecutivas.');
      if (/\d/.test(v[i]) && /\d/.test(v[i-1]))
        throw new Error('Senha não pode ter dígitos consecutivos.');
    }
  },

  /** Tempo: integer 1–365 */
  tempo(v) {
    const n = parseInt(v, 10);
    if (isNaN(n) || n < 1 || n > 365) throw new Error('Tempo deve ser um inteiro de 1 a 365 dias.');
  },

  /** Texto: 1–40 chars; a-z A-Z 0-9 accented , . space; no double punct/space; no leading/trailing */
  texto(v) {
    if (!v || v.length > 40) throw new Error('Texto deve ter de 1 a 40 caracteres.');
    const isPunct = c => c === '.' || c === ',' || c === ' ';
    if (isPunct(v[0]) || isPunct(v[v.length-1]))
      throw new Error('Texto não pode começar ou terminar com pontuação ou espaço.');
    for (let i = 0; i < v.length; i++) {
      if (!/[\p{L}\p{N}.,\s]/u.test(v[i])) throw new Error(`Caractere inválido: "${v[i]}".`);
      if (i > 0 && isPunct(v[i]) && isPunct(v[i-1]))
        throw new Error('Texto não pode ter pontuação/espaços duplos consecutivos.');
    }
  },
};

// ════════════════════════════════════════════════════════════
// §3  HELPER FUNCTIONS
// ════════════════════════════════════════════════════════════

/** Calculates duration in calendar days between two DD/MM/YYYY dates */
function duracao(inicio, termino) {
  const p = s => { const [d,m,y] = s.split('/').map(Number); return new Date(y, m-1, d); };
  return Math.round((p(termino) - p(inicio)) / 86400000);
}

/** Sum of all sprint capacities for a given project */
function somaCapacidades(codProjeto) {
  let t = 0;
  for (const [sc, pc] of store.sprintProjeto)
    if (pc === codProjeto) t += (store.sprints.get(sc)?.capacidade ?? 0);
  return t;
}

/** Sum of story estimates allocated to a given sprint */
function capUsada(codSprint) {
  let t = 0;
  for (const [hc, sc] of store.historiaSprint)
    if (sc === codSprint) t += (store.historias.get(hc)?.estimativa ?? 0);
  return t;
}

/** Sprints belonging to a project */
function sprintsDoProjeto(codProjeto) {
  const res = [];
  for (const [sc, pc] of store.sprintProjeto)
    if (pc === codProjeto) res.push(store.sprints.get(sc));
  return res.filter(Boolean);
}

/** Stories belonging to a project */
function historiasDoProjeto(codProjeto) {
  const res = [];
  for (const [hc, pc] of store.historiaProj)
    if (pc === codProjeto) res.push(store.historias.get(hc));
  return res.filter(Boolean);
}

/** Avatar initials from name */
function initials(nome) {
  return (nome || 'U').split(' ').map(w => w[0] ?? '').join('').toUpperCase().slice(0, 2);
}

/** Short label for papel */
function papelLabel(papel) {
  return { 'MESTRE SCRUM':'MS', 'PROPRIETARIO DE PRODUTO':'PO', 'DESENVOLVEDOR':'DEV' }[papel] ?? papel;
}

/** CSS class for papel badge */
function papelClass(papel) {
  return { 'MESTRE SCRUM':'role-ms', 'PROPRIETARIO DE PRODUTO':'role-po', 'DESENVOLVEDOR':'role-dev' }[papel] ?? '';
}

/** Render estado badge HTML */
function estadoBadge(e) {
  const map = { 'A FAZER':['badge-gray','○'], 'FAZENDO':['badge-yellow','◐'], 'FEITO':['badge-green','●'] };
  const [cls, dot] = map[e] ?? ['badge-gray','○'];
  return `<span class="badge ${cls}"><span>${dot}</span>${e}</span>`;
}

/** Render prioridade badge HTML */
function prioBadge(p) {
  const map = { 'ALTA':['badge-red','↑'], 'MEDIA':['badge-yellow','→'], 'BAIXA':['badge-gray','↓'] };
  const [cls, icon] = map[p] ?? ['badge-gray','•'];
  return `<span class="badge ${cls}"><span>${icon}</span>${p}</span>`;
}

/** Render a capacity/usage bar */
function capBar(used, total) {
  const pct = total > 0 ? Math.min(100, Math.round(used / total * 100)) : 0;
  const cls  = pct >= 100 ? 'red' : pct >= 75 ? 'yellow' : 'green';
  return { pct, cls };
}

// ════════════════════════════════════════════════════════════
// §4  BUSINESS RULE SERVICES  (mirrors C++ servicos.cpp)
// ════════════════════════════════════════════════════════════
const svc = {

  // ── Pessoa ──────────────────────────────────────────────
  pessoa: {
    criar(p) {
      if (store.pessoas.has(p.email)) throw new Error('Este e-mail já está cadastrado.');
      store.pessoas.set(p.email, { ...p });
    },
    ler(email)  { return store.pessoas.get(email) ?? null; },
    atualizar(email, delta) {
      if (!store.pessoas.has(email)) throw new Error('Usuário não encontrado.');
      store.pessoas.set(email, { ...store.pessoas.get(email), ...delta, email });
    },
    deletar(email) {
      if (!store.pessoas.has(email)) throw new Error('Usuário não encontrado.');
      store.pessoas.delete(email);
    },
  },

  // ── Projeto ─────────────────────────────────────────────
  projeto: {
    criar(p, emailMestre) {
      if (store.projetos.has(p.codigo)) throw new Error('Código de projeto já existe.');
      // Regra 1 – apenas MESTRE SCRUM pode criar
      const mestre = store.pessoas.get(emailMestre);
      if (!mestre || mestre.papel !== 'MESTRE SCRUM')
        throw new Error('Somente o Mestre Scrum pode criar projetos. (Regra 1)');
      if (duracao(p.inicio, p.termino) <= 0)
        throw new Error('A data de término deve ser posterior à de início.');
      store.projetos.set(p.codigo, { ...p });
      store.projetoMestre.set(p.codigo, emailMestre);
    },
    atualizar(p) {
      if (!store.projetos.has(p.codigo)) throw new Error('Projeto não encontrado.');
      const novaDur = duracao(p.inicio, p.termino);
      if (novaDur <= 0) throw new Error('A data de término deve ser posterior à de início.');
      // Regra 4 – duração não pode ser menor que soma das capacidades
      const soma = somaCapacidades(p.codigo);
      if (soma > novaDur)
        throw new Error(`Duração insuficiente. Sprints ocupam ${soma} dias. (Regra 4)`);
      store.projetos.set(p.codigo, { ...p });
    },
    deletar(codigo) {
      if (!store.projetos.has(codigo)) throw new Error('Projeto não encontrado.');
      store.projetos.delete(codigo);
      store.projetoMestre.delete(codigo);
    },
  },

  // ── Sprint ───────────────────────────────────────────────
  sprint: {
    criar(s, codigoProjeto) {
      if (store.sprints.has(s.codigo)) throw new Error('Código de sprint já existe.');
      // Regra 3 – projeto deve existir
      if (!store.projetos.has(codigoProjeto))
        throw new Error('Projeto pai não encontrado. (Regra 3)');
      const proj = store.projetos.get(codigoProjeto);
      const dur  = duracao(proj.inicio, proj.termino);
      // Regra 4 – soma das capacidades ≤ duração
      const soma = somaCapacidades(codigoProjeto);
      if (soma + s.capacidade > dur)
        throw new Error(`Capacidade excede duração do projeto. Disponível: ${dur - soma} dias. (Regra 4)`);
      store.sprints.set(s.codigo, { ...s });
      store.sprintProjeto.set(s.codigo, codigoProjeto);
    },
    atualizar(s) {
      if (!store.sprints.has(s.codigo)) throw new Error('Sprint não encontrado.');
      const codProjeto = store.sprintProjeto.get(s.codigo);
      const proj = store.projetos.get(codProjeto);
      const dur  = duracao(proj.inicio, proj.termino);
      // Regra 4 excluindo este sprint
      let somaOutros = 0;
      for (const [sc, pc] of store.sprintProjeto)
        if (pc === codProjeto && sc !== s.codigo) somaOutros += (store.sprints.get(sc)?.capacidade ?? 0);
      if (somaOutros + s.capacidade > dur)
        throw new Error(`Capacidade excede duração do projeto. (Regra 4)`);
      // Regra 5 – nova capacidade deve acomodar histórias alocadas
      const usado = capUsada(s.codigo);
      if (usado > s.capacidade)
        throw new Error(`Capacidade insuficiente. Histórias alocadas usam ${usado} dias. (Regra 5)`);
      store.sprints.set(s.codigo, { ...s });
    },
    deletar(codigo) {
      if (!store.sprints.has(codigo)) throw new Error('Sprint não encontrado.');
      // Desvincular histórias
      for (const [hc, sc] of store.historiaSprint) if (sc === codigo) store.historiaSprint.delete(hc);
      store.sprints.delete(codigo);
      store.sprintProjeto.delete(codigo);
    },
  },

  // ── Historia ─────────────────────────────────────────────
  historia: {
    criar(h, codProjeto) {
      if (store.historias.has(h.codigo)) throw new Error('Código de história já existe.');
      // Regra 2b – projeto deve existir
      if (!store.projetos.has(codProjeto))
        throw new Error('Projeto não encontrado. (Regra 2b)');
      // Regra 2a – nasce com "A FAZER"
      store.historias.set(h.codigo, { ...h, estado: 'A FAZER' });
      store.historiaProj.set(h.codigo, codProjeto);
    },
    atualizar(h) {
      if (!store.historias.has(h.codigo)) throw new Error('História não encontrada.');
      // Regra 5 – se estiver em sprint, nova estimativa deve caber
      const sprintCod = store.historiaSprint.get(h.codigo);
      if (sprintCod) {
        let somaOutras = 0;
        for (const [hc, sc] of store.historiaSprint)
          if (sc === sprintCod && hc !== h.codigo) somaOutras += (store.historias.get(hc)?.estimativa ?? 0);
        const sprint = store.sprints.get(sprintCod);
        if (somaOutras + h.estimativa > sprint.capacidade)
          throw new Error(`Estimativa excede capacidade do Sprint (${sprint.capacidade - somaOutras} dias livres). (Regra 5)`);
      }
      store.historias.set(h.codigo, { ...h });
    },
    deletar(codigo) {
      if (!store.historias.has(codigo)) throw new Error('História não encontrada.');
      store.historias.delete(codigo);
      store.historiaProj.delete(codigo);
      store.historiaSprint.delete(codigo);
    },
    associarSprint(codHistoria, codSprint) {
      if (!store.historias.has(codHistoria)) throw new Error('História não encontrada.');
      if (!store.sprints.has(codSprint))      throw new Error('Sprint não encontrado.');
      // Devem pertencer ao mesmo projeto
      if (store.historiaProj.get(codHistoria) !== store.sprintProjeto.get(codSprint))
        throw new Error('História e Sprint pertencem a projetos diferentes.');
      // Regra 5
      const h     = store.historias.get(codHistoria);
      const sprint = store.sprints.get(codSprint);
      const jaVinc = store.historiaSprint.get(codHistoria) === codSprint ? h.estimativa : 0;
      const usado  = capUsada(codSprint) - jaVinc;
      if (usado + h.estimativa > sprint.capacidade)
        throw new Error(`Estimativa excede capacidade do Sprint. Disponível: ${sprint.capacidade - usado} dias. (Regra 5)`);
      store.historiaSprint.set(codHistoria, codSprint);
    },
  },
};

// ════════════════════════════════════════════════════════════
// §5  TOAST SYSTEM
// ════════════════════════════════════════════════════════════
const TOAST_ICONS = { success:'✓', error:'✗', warning:'⚠', info:'ℹ' };

function toast(message, type = 'info') {
  const container = document.getElementById('toast-container');
  const el = document.createElement('div');
  el.className = `toast toast-${type}`;
  el.innerHTML = `<span class="toast-icon">${TOAST_ICONS[type] ?? 'ℹ'}</span><span>${message}</span>`;
  container.appendChild(el);
  setTimeout(() => {
    el.style.animation = 'toastIn .3s var(--ease-slow) reverse both';
    setTimeout(() => el.remove(), 320);
  }, 3600);
}

// ════════════════════════════════════════════════════════════
// §6  MODAL SYSTEM
// ════════════════════════════════════════════════════════════
let _modalResolve = null;

function modal(cfg) {
  return new Promise(resolve => {
    _modalResolve = resolve;
    const el = document.getElementById('modal-overlay');
    el.innerHTML = `
      <div class="modal" role="document">
        <div class="modal-header">
          <h3 class="modal-title">${cfg.title}</h3>
          <button class="btn btn-ghost btn-icon" onclick="closeModal(false)" aria-label="Fechar">✕</button>
        </div>
        <div class="modal-body">${cfg.body}</div>
        ${cfg.noFooter ? '' : `
        <div class="modal-footer">
          <button class="btn btn-secondary" onclick="closeModal(false)">Cancelar</button>
          <button class="btn ${cfg.danger ? 'btn-danger' : 'btn-primary'}" id="modal-ok">
            ${cfg.ok ?? 'Confirmar'}
          </button>
        </div>`}
      </div>`;
    el.classList.remove('hidden');
    setTimeout(() => el.querySelector('input, select, textarea')?.focus(), 120);

    // Wire OK button (outside modal footer, for cases we need live access)
    el.querySelector('#modal-ok')?.addEventListener('click', () => closeModal(true));
  });
}

function closeModal(ok) {
  document.getElementById('modal-overlay').classList.add('hidden');
  _modalResolve?.(ok);
  _modalResolve = null;
}

document.addEventListener('click', e => { if (e.target.id === 'modal-overlay') closeModal(false); });
document.addEventListener('keydown', e => { if (e.key === 'Escape') closeModal(false); });

// ════════════════════════════════════════════════════════════
// §7  FORM UTILITIES
// ════════════════════════════════════════════════════════════
function getForm(id) {
  const data = {};
  document.querySelectorAll(`#${id} [name]`).forEach(el => { data[el.name] = el.value.trim(); });
  return data;
}

function fieldErr(id, msg) {
  const el = document.getElementById(`${id}-err`);
  if (el) el.textContent = msg ?? '';
}

function tryDomain(fn, errId, ...args) {
  try { fn(...args); fieldErr(errId, ''); return true; }
  catch (e) { fieldErr(errId, e.message); return false; }
}

function togglePwd(id) {
  const el = document.getElementById(id);
  el.type = el.type === 'password' ? 'text' : 'password';
}

// ════════════════════════════════════════════════════════════
// §8  ROUTER
// ════════════════════════════════════════════════════════════
const router = {
  _routes: {},

  on(name, fn) { this._routes[name] = fn; },

  go(page) {
    store.currentPage = page;
    this._render();
    document.querySelectorAll('.nav-link').forEach(el =>
      el.classList.toggle('active', el.dataset.page === page));
  },

  _render() {
    const fn = this._routes[store.currentPage];
    const area = document.getElementById('page-area');
    if (fn && area) {
      area.innerHTML = fn();
      area.classList.remove('page-enter');
      void area.offsetWidth; // trigger reflow
      area.classList.add('page-enter');
    }
  },

  refresh() { this._render(); },
};

// ════════════════════════════════════════════════════════════
// §9  APP SHELL
// ════════════════════════════════════════════════════════════
function mountShell() {
  const u = store.currentUser;
  document.getElementById('app').innerHTML = `
    <div class="app-shell">

      <!-- ─ Sidebar ─ -->
      <nav class="sidebar" id="sidebar">
        <div class="sidebar-brand">
          <div class="brand-icon">📋</div>
          <div class="brand-name">
            ScrumDesk
            <span class="brand-version">v1.0 · TP1</span>
          </div>
        </div>

        <div class="sidebar-nav">
          <div class="nav-group-label">Principal</div>
          <div class="nav-link active" data-page="dashboard"  onclick="router.go('dashboard')">
            <span class="nav-icon">▦</span><span>Dashboard</span>
          </div>
          <div class="nav-link" data-page="projetos"   onclick="router.go('projetos')">
            <span class="nav-icon">📁</span><span>Projetos</span>
          </div>
          <div class="nav-link" data-page="sprints"    onclick="router.go('sprints')">
            <span class="nav-icon">⚡</span><span>Sprints</span>
          </div>
          <div class="nav-link" data-page="historias"  onclick="router.go('historias')">
            <span class="nav-icon">📝</span><span>Histórias</span>
          </div>

          <div class="nav-group-label">Gestão</div>
          <div class="nav-link" data-page="usuarios"   onclick="router.go('usuarios')">
            <span class="nav-icon">👥</span><span>Usuários</span>
          </div>
          <div class="nav-link" data-page="perfil"     onclick="router.go('perfil')">
            <span class="nav-icon">⚙</span><span>Meu Perfil</span>
          </div>
        </div>

        <div class="sidebar-footer">
          <div class="user-widget" onclick="router.go('perfil')" title="Meu Perfil">
            <div class="user-avatar">${initials(u.nome)}</div>
            <div class="user-meta">
              <div class="name truncate">${u.nome}</div>
              <div class="role">${papelLabel(u.papel)}</div>
            </div>
            <span style="color:var(--text-muted);font-size:.75rem;flex-shrink:0;">›</span>
          </div>
        </div>
      </nav>

      <!-- ─ Main ─ -->
      <div class="main-area">
        <header class="topbar">
          <div class="topbar-left">
            <div class="topbar-title"    id="tb-title">Dashboard</div>
            <div class="topbar-subtitle" id="tb-sub">Visão geral</div>
          </div>
          <div class="topbar-right">
            <span class="badge ${papelClass(u.papel)} role-badge">${u.papel}</span>
            <button class="btn btn-secondary btn-sm" onclick="doLogout()">Sair →</button>
          </div>
        </header>
        <div class="page-area" id="page-area"></div>
      </div>

    </div>`;
}

function setTopbar(title, sub) {
  const t = document.getElementById('tb-title'), s = document.getElementById('tb-sub');
  if (t) t.textContent = title;
  if (s) s.textContent = sub;
}

// ════════════════════════════════════════════════════════════
// §10  LOGIN PAGE
// ════════════════════════════════════════════════════════════
function mountLogin() {
  document.getElementById('app').innerHTML = `
    <div class="login-page">
      <div class="login-mesh"></div>
      <div class="login-grid"></div>

      <div class="login-card">
        <div class="login-brand">
          <div class="login-logo-icon">📋</div>
          <h1 class="gradient-text">ScrumDesk</h1>
          <p>Sistema de Gerenciamento de Projetos Scrum</p>
        </div>

        <form class="login-form" id="login-form" onsubmit="doLogin(event)" novalidate>
          <div class="form-group">
            <label class="form-label" for="li-email">E-mail</label>
            <input class="form-input" id="li-email" name="email"
              type="text" placeholder="seu@email.com" autocomplete="username" required />
            <div class="form-error" id="li-email-err"></div>
          </div>

          <div class="form-group">
            <label class="form-label" for="li-senha">Senha</label>
            <div class="input-wrap">
              <input class="form-input" id="li-senha" name="senha"
                type="password" placeholder="••••••" autocomplete="current-password" required />
              <button type="button" class="input-end-btn" onclick="togglePwd('li-senha')" title="Mostrar senha">👁</button>
            </div>
            <div class="form-error" id="li-senha-err"></div>
          </div>

          <div class="form-error" id="li-main-err" style="text-align:center;"></div>

          <button type="submit" class="btn btn-primary btn-lg btn-full" style="margin-top:4px;">
            Entrar
          </button>
        </form>

        <div class="divider-text">ou crie uma conta</div>

        <div class="login-footer">
          <button class="btn btn-secondary btn-full" onclick="modalCadastro()">Cadastrar novo usuário</button>
        </div>

        <div class="info-banner" style="margin-top:20px;">
          <span>ℹ</span>
          <span>
            Admin padrão: <strong>admin@admin</strong> / <strong>Admin1</strong> — Mestre Scrum<br>
            P.O.: <strong>po@scrum</strong> / <strong>Ab1Cd2</strong><br>
            Dev: <strong>dev@scrum</strong> / <strong>Cd1Ef2</strong>
          </span>
        </div>
      </div>
    </div>`;
}

function doLogin(e) {
  e.preventDefault();
  const email = document.getElementById('li-email').value.trim();
  const senha  = document.getElementById('li-senha').value.trim();
  document.getElementById('li-main-err').textContent = '';

  const p = store.pessoas.get(email);
  if (!p || p.senha !== senha) {
    document.getElementById('li-main-err').textContent = 'E-mail ou senha incorretos.';
    return;
  }
  store.currentUser = p;
  mountShell();
  router.go('dashboard');
  toast(`Bem-vindo, ${p.nome}! 👋`, 'success');
}

function doLogout() {
  store.currentUser = null;
  mountLogin();
  toast('Sessão encerrada.', 'info');
}

// ════════════════════════════════════════════════════════════
// §11  REGISTER MODAL
// ════════════════════════════════════════════════════════════
async function modalCadastro(prefill) {
  await modal({
    title: '＋ Criar conta',
    ok: 'Cadastrar',
    body: `
      <div id="reg-form" class="flex-col gap-4">
        <div class="form-group">
          <label class="form-label">E-mail <span class="req">*</span></label>
          <input class="form-input" name="email" placeholder="seu@email.com" value="${prefill?.email ?? ''}">
          <div class="form-error" id="reg-email-err"></div>
        </div>
        <div class="form-group">
          <label class="form-label">Nome <span class="req">*</span> <span class="hint">(até 10 letras)</span></label>
          <input class="form-input" name="nome" placeholder="Seu Nome" value="${prefill?.nome ?? ''}" maxlength="10">
          <div class="form-error" id="reg-nome-err"></div>
        </div>
        <div class="form-group">
          <label class="form-label">Senha <span class="req">*</span> <span class="hint">(6 chars, maiúsc+minúsc+dígito)</span></label>
          <div class="input-wrap">
            <input class="form-input" type="password" id="reg-pw" name="senha" placeholder="••••••">
            <button type="button" class="input-end-btn" onclick="togglePwd('reg-pw')">👁</button>
          </div>
          <div class="form-error" id="reg-senha-err"></div>
        </div>
        <div class="form-group">
          <label class="form-label">Papel <span class="req">*</span></label>
          <select class="form-select" name="papel">
            ${['DESENVOLVEDOR','MESTRE SCRUM','PROPRIETARIO DE PRODUTO']
               .map(p => `<option ${prefill?.papel === p ? 'selected' : ''}>${p}</option>`).join('')}
          </select>
        </div>
      </div>`,
  }).then(ok => {
    if (!ok) return;
    const d = getForm('reg-form');
    let valid = tryDomain(domain.email, 'reg-email', d.email)
              & tryDomain(domain.nome,  'reg-nome',  d.nome)
              & tryDomain(domain.senha, 'reg-senha', d.senha);
    if (!valid) { setTimeout(() => modalCadastro(d), 50); return; }
    try {
      svc.pessoa.criar({ email: d.email, nome: d.nome, senha: d.senha, papel: d.papel });
      toast('Conta criada com sucesso!', 'success');
      if (store.currentUser) router.refresh();
    } catch (e) { toast(e.message, 'error'); }
  });
}

// ════════════════════════════════════════════════════════════
// §12  DASHBOARD PAGE
// ════════════════════════════════════════════════════════════
router.on('dashboard', () => {
  setTopbar('Dashboard', 'Visão geral do sistema');
  const nP  = store.pessoas.size;
  const nPr = store.projetos.size;
  const nSp = store.sprints.size;
  const nHi = store.historias.size;
  const hs  = [...store.historias.values()];
  const nAF = hs.filter(h => h.estado === 'A FAZER').length;
  const nFZ = hs.filter(h => h.estado === 'FAZENDO').length;
  const nFT = hs.filter(h => h.estado === 'FEITO').length;
  const recPr = [...store.projetos.values()].slice(-4).reverse();
  const recHi = [...store.historias.values()].slice(-5).reverse();

  return `
    <div>
      <!-- Stats -->
      <div class="stat-grid">
        <div class="stat-card" onclick="router.go('usuarios')" style="cursor:pointer;">
          <div class="stat-icon c-purple">👥</div>
          <div><div class="stat-num">${nP}</div><div class="stat-label">Usuários</div></div>
        </div>
        <div class="stat-card" onclick="router.go('projetos')" style="cursor:pointer;">
          <div class="stat-icon c-blue">📁</div>
          <div><div class="stat-num">${nPr}</div><div class="stat-label">Projetos</div></div>
        </div>
        <div class="stat-card" onclick="router.go('sprints')" style="cursor:pointer;">
          <div class="stat-icon c-yellow">⚡</div>
          <div><div class="stat-num">${nSp}</div><div class="stat-label">Sprints</div></div>
        </div>
        <div class="stat-card" onclick="router.go('historias')" style="cursor:pointer;">
          <div class="stat-icon c-green">📝</div>
          <div><div class="stat-num">${nHi}</div><div class="stat-label">Histórias</div></div>
        </div>
      </div>

      ${nHi > 0 ? `
      <!-- Story Status -->
      <div class="card" style="margin-bottom:var(--s-6);">
        <div class="card-header">
          <h3>Progresso das Histórias</h3>
          <span class="text-secondary text-sm">${nHi} no total</span>
        </div>
        <div class="card-body">
          <div class="story-progress">
            <div class="story-progress-item">
              <div class="num" style="color:var(--text-secondary);">${nAF}</div>
              <div class="lbl">A Fazer</div>
              <div class="progress-bar">
                <div class="progress-fill" style="width:${nHi ? nAF/nHi*100 : 0}%;background:var(--text-muted);"></div>
              </div>
            </div>
            <div class="story-progress-item">
              <div class="num" style="color:var(--warning);">${nFZ}</div>
              <div class="lbl">Em Andamento</div>
              <div class="progress-bar">
                <div class="progress-fill yellow" style="width:${nHi ? nFZ/nHi*100 : 0}%;"></div>
              </div>
            </div>
            <div class="story-progress-item">
              <div class="num" style="color:var(--success);">${nFT}</div>
              <div class="lbl">Concluídas</div>
              <div class="progress-bar">
                <div class="progress-fill green" style="width:${nHi ? nFT/nHi*100 : 0}%;"></div>
              </div>
            </div>
          </div>
        </div>
      </div>` : ''}

      <!-- Recent -->
      <div class="dash-grid">
        <div class="card">
          <div class="card-header">
            <h3>Projetos Recentes</h3>
            <button class="btn btn-ghost btn-sm" onclick="router.go('projetos')">Ver todos →</button>
          </div>
          ${recPr.length === 0
            ? `<div class="empty-state"><div class="empty-icon">📁</div><h3>Nenhum projeto</h3><p>Crie o primeiro projeto.</p></div>`
            : recPr.map(p => {
                const dur = duracao(p.inicio, p.termino);
                const soma = somaCapacidades(p.codigo);
                const { pct, cls } = capBar(soma, dur);
                return `
                <div class="recent-item">
                  <div class="recent-dot" style="background:var(--purple-light);"></div>
                  <div class="flex-1">
                    <div style="font-size:.84rem;font-weight:600;">${p.nome}</div>
                    <div class="text-xs text-muted">${p.inicio} → ${p.termino} · ${dur} dias</div>
                  </div>
                  <div style="text-align:right;min-width:90px;">
                    <span class="code-tag">${p.codigo}</span>
                    <div class="progress-bar" style="margin-top:4px;">
                      <div class="progress-fill ${cls}" style="width:${pct}%;"></div>
                    </div>
                  </div>
                </div>`; }).join('')}
        </div>

        <div class="card">
          <div class="card-header">
            <h3>Histórias Recentes</h3>
            <button class="btn btn-ghost btn-sm" onclick="router.go('historias')">Quadro →</button>
          </div>
          ${recHi.length === 0
            ? `<div class="empty-state"><div class="empty-icon">📝</div><h3>Nenhuma história</h3></div>`
            : recHi.map(h => `
              <div class="recent-item">
                <div class="recent-dot" style="background:${
                  h.estado==='FEITO'?'var(--success)':h.estado==='FAZENDO'?'var(--warning)':'var(--text-muted)'};"></div>
                <div class="flex-1"><div class="truncate" style="font-size:.82rem;font-weight:600;">${h.titulo}</div>
                  <div class="text-xs text-muted">⏱ ${h.estimativa}d · ${h.prioridade}</div></div>
                ${estadoBadge(h.estado)}
              </div>`).join('')}
        </div>
      </div>
    </div>`;
});

// ════════════════════════════════════════════════════════════
// §13  PROJETOS PAGE
// ════════════════════════════════════════════════════════════
router.on('projetos', () => {
  setTopbar('Projetos', 'Gerenciamento de projetos Scrum');
  const isMS = store.currentUser.papel === 'MESTRE SCRUM';
  const ps = [...store.projetos.values()];

  return `
    <div>
      <div class="page-header">
        <div><h2>Projetos</h2><p>${ps.length} projeto(s)</p></div>
        ${isMS ? `<button class="btn btn-primary" onclick="modalProjeto()">＋ Novo Projeto</button>` : ''}
      </div>

      ${ps.length === 0
        ? `<div class="empty-state"><div class="empty-icon">📁</div>
           <h3>Nenhum projeto</h3>
           <p>${isMS ? 'Crie o primeiro projeto clicando no botão acima.' : 'Aguardando o Mestre Scrum criar um projeto.'}</p></div>`
        : `<div class="table-wrap"><table>
             <thead><tr>
               <th>Código</th><th>Nome</th><th>Início</th><th>Término</th>
               <th>Duração</th><th>Sprints / Cap.</th><th>Histórias</th>
               ${isMS ? '<th></th>' : ''}
             </tr></thead>
             <tbody>
               ${ps.map(p => {
                 const dur  = duracao(p.inicio, p.termino);
                 const soma = somaCapacidades(p.codigo);
                 const nSp  = sprintsDoProjeto(p.codigo).length;
                 const nHi  = historiasDoProjeto(p.codigo).length;
                 const { pct, cls } = capBar(soma, dur);
                 return `<tr>
                   <td><span class="code-tag">${p.codigo}</span></td>
                   <td class="primary">${p.nome}</td>
                   <td>${p.inicio}</td>
                   <td>${p.termino}</td>
                   <td>${dur} dias</td>
                   <td>
                     <div class="flex items-center gap-2" style="min-width:110px;">
                       <span class="text-sm">${nSp}</span>
                       <div class="progress-bar flex-1">
                         <div class="progress-fill ${cls}" style="width:${pct}%;"></div>
                       </div>
                       <span class="text-xs text-muted">${pct}%</span>
                     </div>
                   </td>
                   <td>${nHi}</td>
                   ${isMS ? `<td>
                     <div class="row-actions">
                       <button class="btn btn-ghost btn-icon-sm" onclick="modalProjeto('${p.codigo}')" title="Editar">✏️</button>
                       <button class="btn btn-ghost btn-icon-sm" style="color:var(--danger);" onclick="confirmarDeletar('projeto','${p.codigo}','${p.nome}')" title="Excluir">🗑️</button>
                     </div>
                   </td>` : ''}
                 </tr>`;}).join('')}
             </tbody>
           </table></div>`}
    </div>`;
});

async function modalProjeto(codigo) {
  const p = codigo ? store.projetos.get(codigo) : null;
  const title = p ? `✏️ Editar Projeto · ${codigo}` : '＋ Novo Projeto';

  await modal({
    title, ok: p ? 'Salvar' : 'Criar Projeto',
    body: `
      <div class="info-banner">
        <span>ℹ</span><span>Projetos só podem ser criados pelo Mestre Scrum. (Regra 1)</span>
      </div>
      <div id="pj-form" class="flex-col gap-4">
        <div class="form-group">
          <label class="form-label">Código <span class="req">*</span> <span class="hint">(2 letras + 3 dígitos, ex: PR001)</span></label>
          ${p ? `<input class="form-input" value="${p.codigo}" disabled style="opacity:.5;">` : `
          <input class="form-input" name="codigo" placeholder="PR001"
            oninput="this.value=this.value.toUpperCase()" maxlength="5">`}
          ${p ? '' : '<div class="form-error" id="pj-codigo-err"></div>'}
        </div>
        <div class="form-group">
          <label class="form-label">Nome <span class="req">*</span> <span class="hint">(até 10 letras)</span></label>
          <input class="form-input" name="nome" placeholder="Meu Projeto" value="${p?.nome ?? ''}" maxlength="10">
          <div class="form-error" id="pj-nome-err"></div>
        </div>
        <div class="form-grid">
          <div class="form-group">
            <label class="form-label">Data Início <span class="req">*</span></label>
            <input class="form-input" name="inicio" placeholder="DD/MM/AAAA" value="${p?.inicio ?? ''}" maxlength="10">
            <div class="form-error" id="pj-inicio-err"></div>
          </div>
          <div class="form-group">
            <label class="form-label">Data Término <span class="req">*</span></label>
            <input class="form-input" name="termino" placeholder="DD/MM/AAAA" value="${p?.termino ?? ''}" maxlength="10">
            <div class="form-error" id="pj-termino-err"></div>
          </div>
        </div>
      </div>`,
  }).then(ok => {
    if (!ok) return;
    const d = getForm('pj-form');
    if (!p) d.codigo = document.querySelector('#pj-form [name="codigo"]')?.value.trim().toUpperCase();

    let valid = true;
    if (!p) valid &= tryDomain(domain.codigo, 'pj-codigo', d.codigo);
    valid &= tryDomain(domain.nome,   'pj-nome',    d.nome);
    valid &= tryDomain(domain.data,   'pj-inicio',  d.inicio);
    valid &= tryDomain(domain.data,   'pj-termino', d.termino);
    if (!valid) { setTimeout(() => modalProjeto(codigo), 50); return; }

    try {
      if (p) svc.projeto.atualizar({ ...p, nome:d.nome, inicio:d.inicio, termino:d.termino });
      else   svc.projeto.criar({ codigo:d.codigo, nome:d.nome, inicio:d.inicio, termino:d.termino }, store.currentUser.email);
      toast(p ? 'Projeto atualizado!' : 'Projeto criado!', 'success');
      router.refresh();
    } catch (e) { toast(e.message, 'error'); }
  });
}

// ════════════════════════════════════════════════════════════
// §14  SPRINTS PAGE
// ════════════════════════════════════════════════════════════
router.on('sprints', () => {
  setTopbar('Planos de Sprint', 'Gerenciamento de sprints');
  const isMS = store.currentUser.papel === 'MESTRE SCRUM';
  const ss = [...store.sprints.values()];

  return `
    <div>
      <div class="page-header">
        <div><h2>Planos de Sprint</h2><p>${ss.length} sprint(s)</p></div>
        ${isMS ? `<button class="btn btn-primary" onclick="modalSprint()">⚡ Novo Sprint</button>` : ''}
      </div>

      ${ss.length === 0
        ? `<div class="empty-state"><div class="empty-icon">⚡</div>
           <h3>Nenhum sprint</h3>
           <p>${isMS ? 'Crie um sprint associado a um projeto.' : 'Aguardando o Mestre Scrum criar sprints.'}</p></div>`
        : `<div class="sprint-grid">
             ${ss.map(s => {
               const projCod = store.sprintProjeto.get(s.codigo);
               const proj    = projCod ? store.projetos.get(projCod) : null;
               const usado   = capUsada(s.codigo);
               const { pct, cls } = capBar(usado, s.capacidade);
               const nHi = [...store.historiaSprint.values()].filter(sc => sc === s.codigo).length;
               return `
               <div class="sprint-card">
                 <div class="flex items-start justify-between" style="margin-bottom:12px;">
                   <div class="flex gap-2 items-center flex-wrap">
                     <span class="code-tag">${s.codigo}</span>
                     ${proj ? `<span class="badge badge-purple">📁 ${proj.nome}</span>` : ''}
                   </div>
                   ${isMS ? `<div class="flex gap-1">
                     <button class="btn btn-ghost btn-icon-sm" onclick="modalSprint('${s.codigo}')" title="Editar">✏️</button>
                     <button class="btn btn-ghost btn-icon-sm" style="color:var(--danger);" onclick="confirmarDeletar('sprint','${s.codigo}','Sprint ${s.codigo}')" title="Excluir">🗑️</button>
                   </div>` : ''}
                 </div>
                 <h3 style="margin-bottom:12px;font-size:.88rem;line-height:1.35;">${s.objetivo}</h3>
                 <div class="sprint-cap-row">
                   <span>Capacidade utilizada</span>
                   <span style="font-weight:700;color:var(--${cls==='red'?'danger':cls==='yellow'?'warning':'success'});">${usado}/${s.capacidade} dias</span>
                 </div>
                 <div class="progress-bar" style="margin-bottom:12px;">
                   <div class="progress-fill ${cls}" style="width:${pct}%;"></div>
                 </div>
                 <div class="flex items-center justify-between">
                   <span class="text-xs text-muted">${nHi} histór${nHi===1?'ia':'ias'} alocada${nHi===1?'':'s'}</span>
                   <span class="badge ${pct>=100?'badge-red':pct>=75?'badge-yellow':'badge-green'}">
                     ${pct>=100?'Lotado':pct>=75?'Quase cheio':'Disponível'}
                   </span>
                 </div>
               </div>`; }).join('')}
           </div>`}
    </div>`;
});

async function modalSprint(codigo) {
  const s = codigo ? store.sprints.get(codigo) : null;
  const projetos = [...store.projetos.values()];

  if (!s && projetos.length === 0) {
    toast('Crie um projeto antes de criar sprints.', 'warning');
    return;
  }

  const title = s ? `✏️ Editar Sprint · ${codigo}` : '⚡ Novo Plano de Sprint';
  const usado  = s ? capUsada(s.codigo) : 0;
  const projCodSelect = s ? store.sprintProjeto.get(s.codigo) : '';

  await modal({
    title, ok: s ? 'Salvar' : 'Criar Sprint',
    body: `
      <div class="info-banner">
        <span>ℹ</span>
        <span>A soma das capacidades dos sprints não pode exceder a duração do projeto. (Regra 4)</span>
      </div>
      <div id="sp-form" class="flex-col gap-4">
        <div class="form-group">
          <label class="form-label">Código <span class="req">*</span></label>
          ${s ? `<input class="form-input" value="${s.codigo}" disabled style="opacity:.5;">` : `
          <input class="form-input" name="codigo" placeholder="SP001"
            oninput="this.value=this.value.toUpperCase()" maxlength="5">`}
          ${s ? '' : '<div class="form-error" id="sp-codigo-err"></div>'}
        </div>
        ${!s ? `
        <div class="form-group">
          <label class="form-label">Projeto Pai <span class="req">*</span></label>
          <select class="form-select" name="projeto" id="sp-proj-sel" onchange="spHint(this.value)">
            <option value="">Selecione um projeto</option>
            ${projetos.map(p => {
              const dur  = duracao(p.inicio, p.termino);
              const soma = somaCapacidades(p.codigo);
              return `<option value="${p.codigo}" ${p.codigo===projCodSelect?'selected':''}>${p.nome} (${p.codigo}) — ${dur-soma} dias livres</option>`;
            }).join('')}
          </select>
          <div class="form-error" id="sp-projeto-err"></div>
        </div>` : ''}
        <div class="form-group">
          <label class="form-label">Objetivo <span class="req">*</span> <span class="hint">(até 40 chars)</span></label>
          <input class="form-input" name="objetivo" placeholder="Fase de desenvolvimento inicial" value="${s?.objetivo ?? ''}" maxlength="40">
          <div class="form-error" id="sp-objetivo-err"></div>
        </div>
        <div class="form-group">
          <label class="form-label">Capacidade (dias) <span class="req">*</span></label>
          <input class="form-input" name="capacidade" type="number" min="1" max="365" placeholder="15" value="${s?.capacidade ?? ''}">
          <div class="form-error" id="sp-capacidade-err"></div>
          <div class="form-hint" id="sp-hint">${s ? `Mínimo: ${usado} dias (histórias alocadas).` : ''}</div>
        </div>
      </div>`,
  }).then(ok => {
    if (!ok) return;
    const d = getForm('sp-form');
    if (!s) {
      d.codigo  = document.querySelector('#sp-form [name="codigo"]')?.value.trim().toUpperCase();
      d.projeto = document.getElementById('sp-proj-sel')?.value;
    }

    let valid = true;
    if (!s) {
      valid &= tryDomain(domain.codigo, 'sp-codigo', d.codigo);
      if (!d.projeto) { fieldErr('sp-projeto', 'Selecione um projeto.'); valid = false; }
      else fieldErr('sp-projeto', '');
    }
    valid &= tryDomain(domain.texto, 'sp-objetivo',  d.objetivo);
    valid &= tryDomain(domain.tempo, 'sp-capacidade', d.capacidade);
    if (!valid) { setTimeout(() => modalSprint(codigo), 50); return; }

    const cap = parseInt(d.capacidade, 10);
    try {
      if (s) svc.sprint.atualizar({ ...s, objetivo:d.objetivo, capacidade:cap });
      else   svc.sprint.criar({ codigo:d.codigo, objetivo:d.objetivo, capacidade:cap }, d.projeto);
      toast(s ? 'Sprint atualizado!' : 'Sprint criado!', 'success');
      router.refresh();
    } catch (e) { toast(e.message, 'error'); }
  });
}

function spHint(projCodigo) {
  const hint = document.getElementById('sp-hint');
  if (!hint || !projCodigo) return;
  const proj = store.projetos.get(projCodigo);
  if (!proj) return;
  const dur  = duracao(proj.inicio, proj.termino);
  const soma = somaCapacidades(projCodigo);
  hint.textContent = `Disponível: ${dur - soma} de ${dur} dias totais do projeto.`;
}

// ════════════════════════════════════════════════════════════
// §15  HISTÓRIAS (KANBAN) PAGE
// ════════════════════════════════════════════════════════════
router.on('historias', () => {
  setTopbar('Histórias de Usuário', 'Quadro Kanban');
  const isPO  = store.currentUser.papel === 'PROPRIETARIO DE PRODUTO';
  const hs    = [...store.historias.values()];
  const aFazer = hs.filter(h => h.estado === 'A FAZER');
  const fazendo = hs.filter(h => h.estado === 'FAZENDO');
  const feito   = hs.filter(h => h.estado === 'FEITO');

  const card = h => {
    const spCod  = store.historiaSprint.get(h.codigo);
    const prCod  = store.historiaProj.get(h.codigo);
    const sprint = spCod ? store.sprints.get(spCod) : null;
    const proj   = prCod ? store.projetos.get(prCod) : null;
    return `
      <div class="kanban-card" onclick="modalHistoria('${h.codigo}')" tabindex="0">
        <div class="flex items-center justify-between">
          ${prioBadge(h.prioridade)}
          <span class="kanban-card-code">${h.codigo}</span>
        </div>
        <div class="kanban-card-title">${h.titulo}</div>
        <div class="kanban-card-desc">Como <em>${h.papel}</em>, quero <em>${h.acao}</em>.</div>
        <div class="kanban-card-foot">
          <div class="flex gap-1 flex-wrap">
            ${proj   ? `<span class="badge badge-purple" style="font-size:.62rem;">📁${proj.codigo}</span>` : ''}
            ${sprint ? `<span class="badge badge-yellow" style="font-size:.62rem;">⚡${sprint.codigo}</span>` : ''}
          </div>
          <span class="text-xs text-muted">⏱ ${h.estimativa}d</span>
        </div>
      </div>`;
  };

  const col = (label, icon, color, arr, borderCol) => `
    <div class="kanban-col" style="border-color:${borderCol};">
      <div class="kanban-col-head">
        <div class="kanban-col-title" style="color:${color};">
          <span>${icon}</span>${label}
        </div>
        <span class="kanban-count">${arr.length}</span>
      </div>
      <div class="kanban-cards">
        ${arr.length === 0
          ? `<div class="kanban-empty"><span class="kanban-empty-icon">${icon}</span>Vazio</div>`
          : arr.map(card).join('')}
      </div>
    </div>`;

  return `
    <div>
      <div class="page-header">
        <div><h2>Quadro Kanban</h2><p>${hs.length} história(s) de usuário</p></div>
        ${isPO ? `<button class="btn btn-primary" onclick="modalHistoria()">＋ Nova História</button>` : ''}
      </div>
      <div class="kanban-board">
        ${col('A FAZER',  '○', 'var(--text-secondary)', aFazer, 'var(--border)')}
        ${col('FAZENDO',  '◐', 'var(--warning)',         fazendo,'rgba(245,158,11,.25)')}
        ${col('FEITO',    '●', 'var(--success)',          feito,  'rgba(16,185,129,.25)')}
      </div>
    </div>`;
});

async function modalHistoria(codigo) {
  const h     = codigo ? store.historias.get(codigo) : null;
  const isPO  = store.currentUser.papel === 'PROPRIETARIO DE PRODUTO';
  const projetos = [...store.projetos.values()];
  const prCod  = h ? store.historiaProj.get(h.codigo) : '';
  const spCod  = h ? store.historiaSprint.get(h.codigo) : '';
  const sprints = prCod ? sprintsDoProjeto(prCod) : [];

  const isNew  = !h;

  const title = h ? `📝 ${h.titulo}` : '＋ Nova História de Usuário';

  await modal({
    title, ok: isNew ? 'Criar' : 'Salvar',
    body: isNew ? `
      <div class="info-banner">
        <span>ℹ</span>
        <span>A história nasce com estado "A FAZER" automaticamente. (Regra 2)</span>
      </div>
      <div id="hi-form" class="flex-col gap-4">
        <div class="form-grid">
          <div class="form-group">
            <label class="form-label">Código <span class="req">*</span></label>
            <input class="form-input" name="codigo" placeholder="HU001" maxlength="5"
              oninput="this.value=this.value.toUpperCase()">
            <div class="form-error" id="hi-codigo-err"></div>
          </div>
          <div class="form-group">
            <label class="form-label">Projeto <span class="req">*</span></label>
            <select class="form-select" name="projeto">
              <option value="">Selecione</option>
              ${projetos.map(p => `<option value="${p.codigo}">${p.nome} (${p.codigo})</option>`).join('')}
            </select>
            <div class="form-error" id="hi-projeto-err"></div>
          </div>
        </div>
        <div class="form-group">
          <label class="form-label">Título <span class="req">*</span></label>
          <input class="form-input" name="titulo" placeholder="Tela de Login" maxlength="40">
          <div class="form-error" id="hi-titulo-err"></div>
        </div>
        <div class="form-grid">
          <div class="form-group">
            <label class="form-label">Papel (quem?) <span class="req">*</span></label>
            <input class="form-input" name="papel" placeholder="Cliente" maxlength="40">
            <div class="form-error" id="hi-papel-err"></div>
          </div>
          <div class="form-group">
            <label class="form-label">Ação (o quê?) <span class="req">*</span></label>
            <input class="form-input" name="acao" placeholder="Autenticar" maxlength="40">
            <div class="form-error" id="hi-acao-err"></div>
          </div>
        </div>
        <div class="form-group">
          <label class="form-label">Valor (para quê?) <span class="req">*</span></label>
          <input class="form-input" name="valor" placeholder="Seguranca" maxlength="40">
          <div class="form-error" id="hi-valor-err"></div>
        </div>
        <div class="form-grid">
          <div class="form-group">
            <label class="form-label">Estimativa (dias) <span class="req">*</span></label>
            <input class="form-input" name="estimativa" type="number" min="1" max="365" placeholder="5">
            <div class="form-error" id="hi-estimativa-err"></div>
          </div>
          <div class="form-group">
            <label class="form-label">Prioridade <span class="req">*</span></label>
            <select class="form-select" name="prioridade">
              <option value="ALTA">↑ ALTA</option>
              <option value="MEDIA" selected>→ MEDIA</option>
              <option value="BAIXA">↓ BAIXA</option>
            </select>
          </div>
        </div>
      </div>`
    : /* VIEW/EDIT mode */ `
      <div id="hi-form" class="flex-col gap-4">
        <div class="flex gap-2 flex-wrap items-center">
          <span class="code-tag">${h.codigo}</span>
          ${estadoBadge(h.estado)}
          ${prioBadge(h.prioridade)}
        </div>

        <div style="background:var(--glass);border:1px solid var(--border);border-radius:var(--r-md);padding:14px;">
          <div class="text-xs text-muted" style="margin-bottom:6px;">História de usuário</div>
          <div style="font-size:.85rem;font-style:italic;line-height:1.5;">
            "Como <strong>${h.papel}</strong>, quero <strong>${h.acao}</strong>, para <strong>${h.valor}</strong>."
          </div>
        </div>

        <div class="form-grid" style="gap:12px;">
          <div><div class="form-label">Estimativa</div><div style="font-weight:700;">⏱ ${h.estimativa} dias</div></div>
          <div><div class="form-label">Sprint</div><div style="font-weight:700;">${spCod ? `⚡ ${spCod}` : 'Não alocada'}</div></div>
        </div>

        <div class="divider"></div>

        <div class="form-group">
          <label class="form-label">Alterar Estado</label>
          <select class="form-select" id="hi-estado-sel">
            ${['A FAZER','FAZENDO','FEITO'].map(e => `<option ${e===h.estado?'selected':''}>${e}</option>`).join('')}
          </select>
        </div>

        ${sprints.length > 0 ? `
        <div class="form-group">
          <label class="form-label">Associar a Sprint</label>
          <select class="form-select" id="hi-sprint-sel">
            <option value="">Sem sprint</option>
            ${sprints.map(s => {
              const usado = capUsada(s.codigo);
              const minha = spCod === s.codigo ? h.estimativa : 0;
              const disp  = s.capacidade - usado + minha;
              return `<option value="${s.codigo}" ${s.codigo===spCod?'selected':''}>${s.codigo}: ${s.objetivo} (${disp}d livres)</option>`;
            }).join('')}
          </select>
        </div>` : ''}

        ${isPO ? `
        <div class="divider"></div>
        <div class="flex gap-2">
          <button class="btn btn-secondary btn-sm flex-1" onclick="modalEditarHistoria('${h.codigo}')">✏️ Editar Dados</button>
          <button class="btn btn-danger btn-sm" onclick="confirmarDeletar('historia','${h.codigo}','${h.titulo}');closeModal(false);">🗑️ Excluir</button>
        </div>` : ''}
      </div>`,
  }).then(ok => {
    if (!ok) return;

    if (isNew) {
      const d = getForm('hi-form');
      d.codigo  = document.querySelector('#hi-form [name="codigo"]')?.value.trim().toUpperCase();
      d.projeto = document.querySelector('#hi-form [name="projeto"]')?.value;

      let valid = tryDomain(domain.codigo,    'hi-codigo',    d.codigo)
                & tryDomain(domain.texto,     'hi-titulo',    d.titulo)
                & tryDomain(domain.texto,     'hi-papel',     d.papel)
                & tryDomain(domain.texto,     'hi-acao',      d.acao)
                & tryDomain(domain.texto,     'hi-valor',     d.valor)
                & tryDomain(domain.tempo,     'hi-estimativa',d.estimativa);
      if (!d.projeto) { fieldErr('hi-projeto', 'Selecione um projeto.'); valid = false; }
      else fieldErr('hi-projeto', '');
      if (!valid) { setTimeout(() => modalHistoria(), 50); return; }

      try {
        svc.historia.criar({
          codigo: d.codigo, titulo: d.titulo, papel: d.papel,
          acao: d.acao, valor: d.valor, estimativa: +d.estimativa,
          prioridade: d.prioridade
        }, d.projeto);
        toast('História criada! Estado: "A FAZER". ✓', 'success');
        router.refresh();
      } catch (e) { toast(e.message, 'error'); }
    } else {
      // View mode: save estado + sprint association
      const novoEstado  = document.getElementById('hi-estado-sel')?.value;
      const novoSprint  = document.getElementById('hi-sprint-sel')?.value ?? spCod ?? '';
      let changed = false;

      if (novoEstado && novoEstado !== h.estado) {
        try { svc.historia.atualizar({ ...h, estado: novoEstado }); changed = true; }
        catch (e) { toast(e.message, 'error'); return; }
      }
      if (novoSprint !== (spCod ?? '')) {
        if (!novoSprint) {
          store.historiaSprint.delete(codigo); changed = true;
          toast('História desvinculada do sprint.', 'info');
        } else {
          try { svc.historia.associarSprint(codigo, novoSprint); changed = true; }
          catch (e) { toast(e.message, 'error'); return; }
        }
      }
      if (changed) toast('Alterações salvas!', 'success');
      router.refresh();
    }
  });
}

async function modalEditarHistoria(codigo) {
  const h = store.historias.get(codigo);
  if (!h) return;

  await modal({
    title: `✏️ Editar Dados · ${codigo}`, ok: 'Salvar',
    body: `
      <div id="hi-edit-form" class="flex-col gap-4">
        <div class="form-group">
          <label class="form-label">Título <span class="req">*</span></label>
          <input class="form-input" name="titulo" value="${h.titulo}" maxlength="40">
          <div class="form-error" id="hi-edit-titulo-err"></div>
        </div>
        <div class="form-grid">
          <div class="form-group">
            <label class="form-label">Papel <span class="req">*</span></label>
            <input class="form-input" name="papel" value="${h.papel}" maxlength="40">
            <div class="form-error" id="hi-edit-papel-err"></div>
          </div>
          <div class="form-group">
            <label class="form-label">Ação <span class="req">*</span></label>
            <input class="form-input" name="acao" value="${h.acao}" maxlength="40">
            <div class="form-error" id="hi-edit-acao-err"></div>
          </div>
        </div>
        <div class="form-group">
          <label class="form-label">Valor <span class="req">*</span></label>
          <input class="form-input" name="valor" value="${h.valor}" maxlength="40">
          <div class="form-error" id="hi-edit-valor-err"></div>
        </div>
        <div class="form-grid">
          <div class="form-group">
            <label class="form-label">Estimativa (dias) <span class="req">*</span></label>
            <input class="form-input" name="estimativa" type="number" min="1" max="365" value="${h.estimativa}">
            <div class="form-error" id="hi-edit-estimativa-err"></div>
          </div>
          <div class="form-group">
            <label class="form-label">Prioridade <span class="req">*</span></label>
            <select class="form-select" name="prioridade">
              ${['ALTA','MEDIA','BAIXA'].map(p => `<option ${p===h.prioridade?'selected':''}>${p}</option>`).join('')}
            </select>
          </div>
        </div>
      </div>`,
  }).then(ok => {
    if (!ok) return;
    const d = getForm('hi-edit-form');
    let valid = tryDomain(domain.texto, 'hi-edit-titulo',     d.titulo)
              & tryDomain(domain.texto, 'hi-edit-papel',      d.papel)
              & tryDomain(domain.texto, 'hi-edit-acao',       d.acao)
              & tryDomain(domain.texto, 'hi-edit-valor',      d.valor)
              & tryDomain(domain.tempo, 'hi-edit-estimativa', d.estimativa);
    if (!valid) { setTimeout(() => modalEditarHistoria(codigo), 50); return; }
    try {
      svc.historia.atualizar({ ...h, titulo:d.titulo, papel:d.papel, acao:d.acao, valor:d.valor, estimativa:+d.estimativa, prioridade:d.prioridade });
      toast('História atualizada!', 'success');
      router.refresh();
    } catch (e) { toast(e.message, 'error'); }
  });
}

// ════════════════════════════════════════════════════════════
// §16  USUÁRIOS PAGE
// ════════════════════════════════════════════════════════════
router.on('usuarios', () => {
  setTopbar('Usuários', 'Gestão da equipe');
  const user = store.currentUser;
  const ps = [...store.pessoas.values()];

  return `
    <div>
      <div class="page-header">
        <div><h2>Equipe</h2><p>${ps.length} membro(s)</p></div>
        <button class="btn btn-primary" onclick="modalCadastro()">＋ Novo Usuário</button>
      </div>

      <div class="table-wrap"><table>
        <thead><tr>
          <th>Usuário</th><th>E-mail</th><th>Papel</th><th></th>
        </tr></thead>
        <tbody>
          ${ps.map(p => `
            <tr>
              <td class="primary">
                <div class="flex items-center gap-3">
                  <div class="user-avatar" style="width:28px;height:28px;font-size:.65rem;">${initials(p.nome)}</div>
                  <span>${p.nome}</span>
                  ${p.email === user.email ? `<span class="badge badge-blue" style="font-size:.62rem;">Você</span>` : ''}
                </div>
              </td>
              <td>${p.email}</td>
              <td><span class="badge ${papelClass(p.papel)} role-badge">${p.papel}</span></td>
              <td>
                <div class="row-actions" style="opacity:${p.email===user.email?1:0};">
                  ${p.email === user.email ? `
                    <button class="btn btn-ghost btn-icon-sm" onclick="modalEditarPerfil()" title="Editar">✏️</button>
                    <button class="btn btn-ghost btn-icon-sm" style="color:var(--danger);" onclick="confirmarExcluirConta()" title="Excluir conta">🗑️</button>
                  ` : ''}
                </div>
              </td>
            </tr>`).join('')}
        </tbody>
      </table></div>
    </div>`;
});

// ════════════════════════════════════════════════════════════
// §17  PERFIL PAGE
// ════════════════════════════════════════════════════════════
router.on('perfil', () => {
  setTopbar('Meu Perfil', 'Configurações da conta');
  const u = store.currentUser;
  return `
    <div style="max-width:480px;">
      <div class="card">
        <div class="card-header">
          <div class="flex items-center gap-4">
            <div class="profile-avatar">${initials(u.nome)}</div>
            <div>
              <h3>${u.nome}</h3>
              <div class="text-sm text-muted">${u.email}</div>
              <span class="badge ${papelClass(u.papel)} role-badge" style="margin-top:6px;display:inline-flex;">${u.papel}</span>
            </div>
          </div>
        </div>
        <div class="card-body flex-col gap-3">
          <button class="btn btn-secondary btn-full" onclick="modalEditarPerfil()">✏️ Editar Perfil</button>
          <button class="btn btn-danger btn-full" onclick="confirmarExcluirConta()">🗑️ Excluir Conta</button>
          <div class="divider"></div>
          <button class="btn btn-ghost btn-full" onclick="doLogout()">← Sair</button>
        </div>
      </div>
    </div>`;
});

async function modalEditarPerfil() {
  const u = store.currentUser;
  await modal({
    title: '✏️ Editar Perfil', ok: 'Salvar',
    body: `
      <div id="pf-form" class="flex-col gap-4">
        <div class="form-group">
          <label class="form-label">E-mail (não editável)</label>
          <input class="form-input" value="${u.email}" disabled style="opacity:.5;">
        </div>
        <div class="form-group">
          <label class="form-label">Nome <span class="req">*</span></label>
          <input class="form-input" name="nome" value="${u.nome}" maxlength="10">
          <div class="form-error" id="pf-nome-err"></div>
        </div>
        <div class="form-group">
          <label class="form-label">Senha <span class="req">*</span></label>
          <div class="input-wrap">
            <input class="form-input" type="password" id="pf-pw" name="senha" value="${u.senha}">
            <button type="button" class="input-end-btn" onclick="togglePwd('pf-pw')">👁</button>
          </div>
          <div class="form-error" id="pf-senha-err"></div>
        </div>
        <div class="form-group">
          <label class="form-label">Papel <span class="req">*</span></label>
          <select class="form-select" name="papel">
            ${['DESENVOLVEDOR','MESTRE SCRUM','PROPRIETARIO DE PRODUTO']
               .map(p => `<option ${p===u.papel?'selected':''}>${p}</option>`).join('')}
          </select>
        </div>
      </div>`,
  }).then(ok => {
    if (!ok) return;
    const d = getForm('pf-form');
    let valid = tryDomain(domain.nome,  'pf-nome',  d.nome)
              & tryDomain(domain.senha, 'pf-senha', d.senha);
    if (!valid) { setTimeout(modalEditarPerfil, 50); return; }
    try {
      svc.pessoa.atualizar(u.email, { nome:d.nome, senha:d.senha, papel:d.papel });
      store.currentUser = store.pessoas.get(u.email);
      toast('Perfil atualizado!', 'success');
      mountShell();
      router.go(store.currentPage);
    } catch (e) { toast(e.message, 'error'); }
  });
}

async function confirmarExcluirConta() {
  await modal({
    title: 'Confirmar exclusão', ok: 'Excluir Conta', danger: true,
    body: `<div class="confirm-body">
      <div class="confirm-icon">⚠️</div>
      <h3>Excluir sua conta?</h3>
      <p class="text-sm text-muted">Esta ação é irreversível. Você será desconectado imediatamente.</p>
    </div>`,
  }).then(ok => {
    if (!ok) return;
    svc.pessoa.deletar(store.currentUser.email);
    toast('Conta excluída.', 'info');
    doLogout();
  });
}

// ════════════════════════════════════════════════════════════
// §18  GENERIC DELETE CONFIRM
// ════════════════════════════════════════════════════════════
async function confirmarDeletar(tipo, codigo, nome) {
  const icons = { projeto:'📁', sprint:'⚡', historia:'📝' };
  await modal({
    title: 'Confirmar exclusão', ok: 'Excluir', danger: true,
    body: `<div class="confirm-body">
      <div class="confirm-icon">${icons[tipo] ?? '🗑️'}</div>
      <h3>Excluir "${nome}"?</h3>
      <p class="text-sm text-muted">Esta ação é permanente e não pode ser desfeita.</p>
    </div>`,
  }).then(ok => {
    if (!ok) return;
    try {
      if (tipo === 'projeto') svc.projeto.deletar(codigo);
      else if (tipo === 'sprint') svc.sprint.deletar(codigo);
      else if (tipo === 'historia') svc.historia.deletar(codigo);
      toast('Registro excluído.', 'info');
      router.refresh();
    } catch (e) { toast(e.message, 'error'); }
  });
}

// ════════════════════════════════════════════════════════════
// §19  BOOT
// ════════════════════════════════════════════════════════════
(function boot() {
  mountLogin();
})();
