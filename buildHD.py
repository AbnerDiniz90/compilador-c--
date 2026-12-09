import os
import subprocess
import sys

# --- CONFIGURAÇÕES ---
TRACKS = 32
SECTORS_PER_TRACK = 256
TOTAL_WORDS = TRACKS * SECTORS_PER_TRACK   # 8192 palavras (32 KB)
SO_MAX_WORDS = 12 * SECTORS_PER_TRACK      # 3072 palavras (Trilhas 0..11)
MAX_PROG_WORDS = SECTORS_PER_TRACK - 4     # 252 palavras úteis após o Header

BIN_GERADO = os.path.join("resultsConversor", "Saida_Binario.txt")
PASTA_INTEGRACAO = r"C:\Users\USER\Documents\Processador_Lab_AOC_Final\REMOTO - Processador_Lab_AOC\Integracao"

# Programas de usuário a partir da Trilha 12 (0..11 reservadas ao SO)
PROGRAMAS_USUARIO = [
    (12, 1, "EXP", "compileSO10/exponenciacao.c"),
    (13, 2, "FAI", "compileSO10/fat_iterativo.c"),
    (14, 3, "FAT", "compileSO10/fat.c"),
    (15, 4, "FIB", "compileSO10/fibonacci.c"),
    (16, 5, "GCD", "compileSO10/gcd.c"),
    (17, 6, "MNU", "compileSO10/maiorNum.c"),
    (18, 7, "PNU", "compileSO10/palindromoNum.c"),
    (19, 8, "PRI", "compileSO10/primo.c"),
    (20, 9, "SDG", "compileSO10/somaDigitos.c"),
    (21, 10, "SRT", "compileSO10/sort.c")
]

SO_FONTE = "compile/so.c"

def empacotar_nome_3_letras(nome: str) -> int:
    nome = nome.upper().ljust(3)[:3]
    c1, c2, c3 = ord(nome[0]), ord(nome[1]), ord(nome[2])
    return (((c1 * 256) + c2) * 256) + c3

def compilar(arquivo_c: str, kernel: bool = False) -> list[str]:
    cmd = [sys.executable, "Conversor.py", arquivo_c]
    if kernel:
        cmd.append("--kernel")

    print(f"[BUILD] Compilando {arquivo_c} {'(--kernel)' if kernel else '(usuario)'}...")
    res = subprocess.run(cmd, capture_output=True, text=True)
    if res.returncode != 0:
        print(res.stdout)
        print(res.stderr)
        raise RuntimeError(f"Falha ao compilar {arquivo_c}")

    with open(BIN_GERADO, "r", encoding="utf-8") as f:
        linhas = [linha.strip() for linha in f if linha.strip()]
    return linhas

def salvar_mif(caminho: str, palavras_bin: list[str], depth: int, width: int = 32):
    with open(caminho, "w", encoding="utf-8") as f:
        f.write(f"DEPTH = {depth};\n")
        f.write(f"WIDTH = {width};\n")
        f.write("ADDRESS_RADIX = DEC;\n")
        f.write("DATA_RADIX = BIN;\n")
        f.write("CONTENT\nBEGIN\n")
        for addr, bits in enumerate(palavras_bin):
            f.write(f"  {addr} : {bits};\n")
        f.write("END;\n")

def main():
    disco = ["0" * 32 for _ in range(TOTAL_WORDS)]

    # 1. Compila o SO e grava nas Trilhas 0..11 (endereços 0..3071 do HD)
    so_linhas = compilar(SO_FONTE, kernel=True)
    if len(so_linhas) > SO_MAX_WORDS:
        raise ValueError(f"SO excedeu 12 trilhas ({SO_MAX_WORDS}): {len(so_linhas)} instruções.")

    for idx, inst in enumerate(so_linhas):
        disco[idx] = inst
    print(f"  -> SO gravado nas Trilhas 0..11: {len(so_linhas)} instruções")

    # 2. Compila cada programa de usuário e grava com Header de 4 setores (Trilhas 12..31)
    for trilha, prog_id, nome, fonte in PROGRAMAS_USUARIO:
        if trilha < 12 or trilha >= TRACKS:
            raise ValueError(f"Trilha {trilha} fora da área do FS (12..{TRACKS - 1}).")

        instrucoes = compilar(fonte, kernel=False)
        tam = len(instrucoes)
        if tam > MAX_PROG_WORDS:
            raise ValueError(f"{fonte} gerou {tam} instruções (máximo: {MAX_PROG_WORDS}).")

        base = trilha * SECTORS_PER_TRACK
        nome_pack = empacotar_nome_3_letras(nome)

        disco[base + 0] = f"{1:032b}"
        disco[base + 1] = f"{prog_id:032b}"
        disco[base + 2] = f"{nome_pack:032b}"
        disco[base + 3] = f"{tam:032b}"

        for offset, inst in enumerate(instrucoes):
            disco[base + 4 + offset] = inst

        print(f"  -> Gravado na Trilha {trilha}: ID={prog_id}, Nome='{nome}', Tam={tam} palavras")

    # 3. Gera apenas o hd_init.mif direto em Integracao
    os.makedirs(PASTA_INTEGRACAO, exist_ok=True)
    dest_hd = os.path.join(PASTA_INTEGRACAO, "hd_init.mif")
    salvar_mif(dest_hd, disco, TOTAL_WORDS)
    print(f"[BUILD] Imagem completa do HD gerada em: {dest_hd}")

if __name__ == "__main__":
    main()
