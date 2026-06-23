# configs/ – Configurações de Ferramentas

Esta pasta contém os arquivos de configuração de ferramentas externas.

| Arquivo | Ferramenta | Propósito |
|---------|-----------|-----------|
| `Doxyfile` | Doxygen ≥ 1.9 | Gera documentação HTML a partir do código-fonte C++ em `backend/src/` |

## Como gerar a documentação

```bash
# Na raiz do projeto:
cd configs
doxygen Doxyfile

# Ou via Makefile (a partir de backend/):
cd backend
make docs
```

A saída será gerada em `docs/doxygen/html/index.html`.
