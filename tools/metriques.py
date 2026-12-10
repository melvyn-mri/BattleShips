"""Metriques de code facon SourceMonitor (cours MEDEVRV) pour les .h/.cpp du projet.

Usage : python tools/metriques.py [dossier]
Par fonction : instructions, complexite cyclomatique, profondeur max, parametres.
Par projet  : lignes, % commentaires, % branches, comparaison aux seuils du cours.
shortcut: analyse par regex, pas un vrai parseur C++ ; utiliser SourceMonitor pour les chiffres officiels.
"""
import pathlib
import re
import sys

# valeur max acceptee : complexite < 10, profondeur < 3, params <= 4, instructions < 25
SEUILS = {"complexite": 9, "profondeur": 2, "params": 4, "instructions": 24}
BRANCHES = re.compile(r"\b(if|else|for|while|switch|case|try|catch)\b")
DECISIONS = re.compile(r"\b(if|for|while|case|catch)\b|&&|\|\||\?")
FONCTION = re.compile(r"([\w:~]+)\s*\(([^()]*)\)\s*(const)?\s*(:[^{;]*)?\{")


def sans_commentaires(src):
    """Retire commentaires et chaines, et compte les lignes de commentaire."""
    lignes_com = 0
    for m in re.finditer(r"//[^\n]*|/\*.*?\*/", src, re.S):
        lignes_com += m.group().count("\n") + 1
    src = re.sub(r"/\*.*?\*/", lambda m: "\n" * m.group().count("\n"), src, flags=re.S)
    src = re.sub(r"//[^\n]*", "", src)
    src = re.sub(r'"(\\.|[^"\\])*"|\'(\\.|[^\'\\])*\'', '""', src)
    return src, lignes_com


def fonctions(code):
    """Trouve chaque corps de fonction (accolade ouvrante -> fermante)."""
    for m in FONCTION.finditer(code):
        nom = m.group(1)
        if nom in ("if", "for", "while", "switch", "catch") or nom.startswith(("class", "enum")):
            continue
        debut, niveau, i, prof_max = m.end(), 1, m.end(), 0
        while niveau and i < len(code):
            if code[i] == "{":
                niveau += 1
            elif code[i] == "}":
                niveau -= 1
            i += 1
        corps = code[debut:i - 1]
        # profondeur = nb de blocs de controle ouverts au moment ou un if/for/... apparait
        pile, attente = [], False
        for tok in re.findall(r"\b(?:if|for|while|switch|else|try|do)\b|[{}]", corps):
            if tok == "{":
                pile.append(attente)
                attente = False
            elif tok == "}":
                if pile:
                    pile.pop()
            else:
                prof_max = max(prof_max, sum(pile) + 1)
                attente = True
        params = [p for p in m.group(2).split(",") if p.strip() and p.strip() != "void"]
        yield {
            "nom": nom,
            "instructions": corps.count(";") - 2 * len(re.findall(r"\bfor\s*\([^)]*;", corps)),
            "complexite": 1 + len(DECISIONS.findall(corps)),
            "profondeur": prof_max,
            "params": len(params),
        }


def main(dossier):
    total = com = branches = instr = 0
    resultats = []
    for f in sorted(pathlib.Path(dossier).glob("*.[hc]*")):
        if f.suffix not in (".h", ".cpp"):
            continue
        src = f.read_text(encoding="utf-8", errors="replace")
        code, n_com = sans_commentaires(src)
        total += src.count("\n") + 1
        com += n_com
        branches += len(BRANCHES.findall(code))
        instr += code.count(";")
        resultats += [dict(r, fichier=f.name) for r in fonctions(code)]

    print(f"{'Fonction':32} {'Instr':>5} {'Compl':>5} {'Prof':>4} {'Param':>5}")
    alertes = 0
    for r in resultats:
        depasse = [k for k, s in SEUILS.items() if r[k] > s]
        alertes += bool(depasse)
        print(f"{r['fichier'][:-4] + ' ' + r['nom']:32} {r['instructions']:5} {r['complexite']:5} "
              f"{r['profondeur']:4} {r['params']:5}  {'<-- ' + ', '.join(depasse) if depasse else ''}")
    print(f"\nLignes : {total}   Instructions : {instr}   Fonctions : {len(resultats)}")
    print(f"% commentaires : {100 * com / total:.0f}% (cours : 10-50%)")
    print(f"% branches     : {100 * branches / max(instr, 1):.0f}% (cours : < 30%)")
    print(f"Complexite max : {max(r['complexite'] for r in resultats)} (cours : < 10)")
    print(f"Profondeur max : {max(r['profondeur'] for r in resultats)} (cours : < 3), "
          f"moyenne : {sum(r['profondeur'] for r in resultats) / len(resultats):.1f} (cours : < 1.8)")
    print(f"Fonctions hors seuils : {alertes}")


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else ".")
