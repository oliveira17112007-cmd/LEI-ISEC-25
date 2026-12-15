"""Cria o livro Excel estudo_experimental.xlsx a partir dos CSV gerados
pelo tp2.exe. Usa apenas a biblioteca padrão do Python.

Folhas criadas:
  - Resumo:     uma linha por instância e configuração
  - uma folha por estudo (ex.: "AG populacao"), com tabelas
    configuração x instância prontas para fazer gráficos
  - Execucoes:  resultado de todas as execuções independentes

Uso:  python gera_excel.py
"""
import csv
import zipfile
from xml.sax.saxutils import escape

OTIMOS = {"projets_10.txt": 530, "projets_30.txt": 429,
          "projets_70.txt": 805, "projets_150.txt": 2442}

METRICAS = [("media_valida", "Media dos beneficios finais validos"),
            ("pct_otimo", "Media em % do lucro otimo"),
            ("melhor_valido", "Melhor beneficio valido"),
            ("desvio_padrao", "Desvio-padrao dos beneficios finais validos"),
            ("pct_finais_invalidas", "% de solucoes finais invalidas"),
            ("pct_geradas_invalidas", "% de solucoes geradas invalidas"),
            ("media_avaliacoes", "Media de avaliacoes por execucao")]

def le_csv(nome):
    with open(nome, newline="", encoding="utf-8") as f:
        return list(csv.reader(f))

def acrescenta_pct_otimo(resumo):
    """Acrescenta ao resumo a coluna pct_otimo = 100 * media / otimo"""
    cab = resumo[0]
    i_inst, i_media = cab.index("instancia"), cab.index("media_valida")
    cab.append("pct_otimo")
    for r in resumo[1:]:
        otimo = OTIMOS.get(r[i_inst])
        r.append(f"{100 * float(r[i_media]) / otimo:.2f}" if otimo and r[i_media] else "")

def letra_coluna(j):
    """0 -> A, 1 -> B, ..., 26 -> AA"""
    letras = ""
    j += 1
    while j > 0:
        j, resto = divmod(j - 1, 26)
        letras = chr(65 + resto) + letras
    return letras

def celula(ref, valor, negrito):
    estilo = ' s="1"' if negrito else ""
    try:
        float(valor)
        return f'<c r="{ref}"{estilo}><v>{valor}</v></c>'
    except ValueError:
        return f'<c r="{ref}" t="inlineStr"{estilo}><is><t>{escape(valor)}</t></is></c>'

def folha_xml(linhas, negritos):
    """linhas: lista de listas de texto; negritos: índices das linhas a negrito"""
    xml = ['<?xml version="1.0" encoding="UTF-8" standalone="yes"?>'
           '<worksheet xmlns="http://schemas.openxmlformats.org/spreadsheetml/2006/main">'
           '<cols><col min="1" max="1" width="30" customWidth="1"/>'
           '<col min="2" max="30" width="16" customWidth="1"/></cols><sheetData>']
    for i, linha in enumerate(linhas):
        xml.append(f'<row r="{i + 1}">')
        for j, valor in enumerate(linha):
            if valor != "":
                xml.append(celula(f"{letra_coluna(j)}{i + 1}", valor, i in negritos))
        xml.append("</row>")
    xml.append("</sheetData></worksheet>")
    return "".join(xml)

def folha_estudo(resumo, estudo):
    """Tabelas configuração x instância (uma tabela por métrica)"""
    cab = resumo[0]
    linhas_estudo = [r for r in resumo[1:] if r[cab.index("estudo")] == estudo]
    instancias = list(dict.fromkeys(r[0] for r in linhas_estudo))
    configs = list(dict.fromkeys(r[2] for r in linhas_estudo))
    valores = {(r[0], r[2]): r for r in linhas_estudo}

    linhas, negritos = [], []
    for coluna, titulo in METRICAS:
        k = cab.index(coluna)
        linhas.append([titulo])
        negritos.append(len(linhas) - 1)
        linhas.append(["Configuracao"] + instancias)
        negritos.append(len(linhas) - 1)
        for c in configs:
            linhas.append([c] + [valores.get((i, c), [""] * len(cab))[k] for i in instancias])
        linhas.append([])
    return linhas, negritos

def escreve_xlsx(nome, folhas):
    """folhas: lista de (nome_da_folha, linhas, negritos)"""
    tipos = "".join(f'<Override PartName="/xl/worksheets/sheet{i + 1}.xml" ContentType='
                    '"application/vnd.openxmlformats-officedocument.spreadsheetml.worksheet+xml"/>'
                    for i in range(len(folhas)))
    lista = "".join(f'<sheet name="{escape(f[0][:31])}" sheetId="{i + 1}" r:id="rId{i + 1}"/>'
                    for i, f in enumerate(folhas))
    rels = "".join(f'<Relationship Id="rId{i + 1}" Type="http://schemas.openxmlformats.org/'
                   f'officeDocument/2006/relationships/worksheet" Target="worksheets/sheet{i + 1}.xml"/>'
                   for i in range(len(folhas)))
    n = len(folhas)

    with zipfile.ZipFile(nome, "w", zipfile.ZIP_DEFLATED) as z:
        z.writestr("[Content_Types].xml",
                   '<?xml version="1.0" encoding="UTF-8" standalone="yes"?>'
                   '<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types">'
                   '<Default Extension="rels" ContentType="application/vnd.openxmlformats-package.relationships+xml"/>'
                   '<Default Extension="xml" ContentType="application/xml"/>'
                   '<Override PartName="/xl/workbook.xml" ContentType='
                   '"application/vnd.openxmlformats-officedocument.spreadsheetml.sheet.main+xml"/>'
                   '<Override PartName="/xl/styles.xml" ContentType='
                   '"application/vnd.openxmlformats-officedocument.spreadsheetml.styles+xml"/>'
                   + tipos + "</Types>")
        z.writestr("_rels/.rels",
                   '<?xml version="1.0" encoding="UTF-8" standalone="yes"?>'
                   '<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">'
                   '<Relationship Id="rId1" Type="http://schemas.openxmlformats.org/officeDocument/'
                   '2006/relationships/officeDocument" Target="xl/workbook.xml"/></Relationships>')
        z.writestr("xl/workbook.xml",
                   '<?xml version="1.0" encoding="UTF-8" standalone="yes"?>'
                   '<workbook xmlns="http://schemas.openxmlformats.org/spreadsheetml/2006/main" '
                   'xmlns:r="http://schemas.openxmlformats.org/officeDocument/2006/relationships">'
                   f"<sheets>{lista}</sheets></workbook>")
        z.writestr("xl/_rels/workbook.xml.rels",
                   '<?xml version="1.0" encoding="UTF-8" standalone="yes"?>'
                   '<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">'
                   + rels +
                   f'<Relationship Id="rId{n + 1}" Type="http://schemas.openxmlformats.org/'
                   'officeDocument/2006/relationships/styles" Target="styles.xml"/></Relationships>')
        z.writestr("xl/styles.xml",
                   '<?xml version="1.0" encoding="UTF-8" standalone="yes"?>'
                   '<styleSheet xmlns="http://schemas.openxmlformats.org/spreadsheetml/2006/main">'
                   '<fonts count="2"><font><sz val="11"/><name val="Calibri"/></font>'
                   '<font><b/><sz val="11"/><name val="Calibri"/></font></fonts>'
                   '<fills count="2"><fill><patternFill patternType="none"/></fill>'
                   '<fill><patternFill patternType="gray125"/></fill></fills>'
                   '<borders count="1"><border/></borders>'
                   '<cellStyleXfs count="1"><xf numFmtId="0" fontId="0" fillId="0" borderId="0"/></cellStyleXfs>'
                   '<cellXfs count="2"><xf numFmtId="0" fontId="0" fillId="0" borderId="0" xfId="0"/>'
                   '<xf numFmtId="0" fontId="1" fillId="0" borderId="0" xfId="0" applyFont="1"/></cellXfs>'
                   '</styleSheet>')
        for i, (_, linhas, negritos) in enumerate(folhas):
            z.writestr(f"xl/worksheets/sheet{i + 1}.xml", folha_xml(linhas, negritos))

def main():
    resumo = le_csv("resultados_resumo.csv")
    execucoes = le_csv("resultados_execucoes.csv")
    acrescenta_pct_otimo(resumo)
    estudos = list(dict.fromkeys(r[1] for r in resumo[1:]))

    folhas = [("Resumo", resumo, [0])]
    for e in estudos:
        linhas, negritos = folha_estudo(resumo, e)
        folhas.append((e, linhas, negritos))
    folhas.append(("Execucoes", execucoes, [0]))

    escreve_xlsx("estudo_experimental.xlsx", folhas)
    print(f"Criado estudo_experimental.xlsx com {len(folhas)} folhas")

if __name__ == "__main__":
    main()
