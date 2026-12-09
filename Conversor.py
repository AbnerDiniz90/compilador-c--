import os
import re
import subprocess
import sys 
import argparse
from dotenv import load_dotenv

OPCODES = {
    'ADD':      '000000',
    'SUB':      '000001',
    'DIV':      '000010',
    'MULT':     '000011',
    'NOT':      '000100',
    'AND':      '000101',
    'OR':       '000110',
    'JR':       '000111',
    'SLT':      '001000',
    'MFHI':     '001001',
    'MFLO':     '001010',
    'LoadReg':  '010111',
    'StoreReg': '011001',
    'JMP':      '001011',
    'JAL':      '001100',
    'ADDI':     '001101',
    'SUBI':     '001110',
    'ANDI':     '001111',
    'ORI':      '010000',
    'BEQ':      '010001',
    'BNQ':      '010010',
    'LW':       '010011',
    'SW':       '010100',
    'SLTI':     '010101',
    'LoadIMM':  '011000',
    'StoreIMM': '011010',
    'HLT':      '011011',
    'NOP':      '011100',
    'IN':       '011101',
    'OUT':      '011110',
    'EQL':      '011111',
    'TRAP':     '100000',  
    'UPROM':    '100001',
    'HDTOINST': '100011',
    'HDTOREG':  '100100',
    'REGTOHD':  '100101',
    'LCDOP':    '100110',
}

PSEUDO_INSTR = ['ALLOC_GLOB', 'FUN', 'PARAM_LOC', 'FRAME_SIZE', 'ALLOC_LOC', 'LAB', 'END', 'PARAM_REG', 'VAR_REG']

def reg_to_num(reg):
    """
    Converte a string do registrador para o seu número correspondente no ISA
    
    *params* reg: string do registrador (ex: '$t0', '$v0', '5', etc)
    """
    reg = str(reg).strip()
    if reg == '-' or reg == '': return 0
    if reg == '$zero': return 0
    if reg == '$v0': return 21
    if reg == '$fp': return 22
    if reg == '$sp': return 23
    if reg == '$24': return 24
    if reg.startswith('$t'): return int(reg[2:])
    if reg.startswith('$'): return int(reg[1:])
    try:
        return int(reg)
    except ValueError:
        return 0

def format_operand(val):
    """
    Formata o operando para o texto Assembly (remove hifens e detecta imediatos puros)
    
    *params* val: string do operando (ex: '$t0', '5', '-', etc)
    """
    val = str(val).strip()
    if val == '-' or val == '':
        return None 
    
    try:
        int(val)
        return str(val)
    except ValueError:
        pass
        
    if val == '$zero': 
        return '$zero'

    return f"${reg_to_num(val)}"

def int_to_bin(val, bits):
    """
    Converte inteiro para binário de tamanho fixo, com suporte a complemento de 2
    
    *params* val: inteiro a converter
    *params* bits: número de bits do resultado (ex: 6 para registradores, 14 para imediatos, etc)
    """
    if val == '-' or val == '': 
        val = 0
    val = int(val)
    if val < 0:
        val = (1 << bits) + val
    format_str = '{:0' + str(bits) + 'b}'
    return format_str.format(val)

def preprocess_defines(filepath):
    defines = {}
    output_lines = []

    with open(filepath, 'r', encoding='utf-8-sig') as f:
        for line in f:
            m = re.match(r'^\s*#define\s+([A-Za-z_]\w*)\s+(.+?)\s*$', line)
            if m:
                defines[m.group(1)] = m.group(2)
                output_lines.append("")  # Preserva yylineno original
            else:
                for name in sorted(defines, key=len, reverse=True):
                    line = re.sub(rf'\b{re.escape(name)}\b', defines[name], line)
                output_lines.append(line.rstrip('\n'))

    return "\n".join(output_lines) + "\n"

def main():
    load_dotenv()

    print(40*"=")
    print("Uso: python Conversor.py \\<arquivo.c>\n")
    print("Modo debug: --debug")
    print("Modo para kernel: --kernel")
    print(40*"-")
    
    parser = argparse.ArgumentParser(description="Conversor de Código Intermediário")
    parser.add_argument("arquivo", help="Arquivo fonte .c a compilar")
    parser.add_argument("--debug", action="store_true", help="Ativa modo debug")
    parser.add_argument("--kernel", action="store_true", help="Compila com vetor de entrada do Kernel")
    
    args = parser.parse_args()

    if not os.path.exists(args.arquivo):
        print(f"[ERRO] Arquivo '{args.arquivo}' não encontrado.")
        return

    r_flex = subprocess.run(
        ["win_flex", "Flex.l"],
        capture_output=True, text=True
    )
    if r_flex.stdout: print(r_flex.stdout)
    if r_flex.stderr: print(r_flex.stderr)
    if r_flex.returncode != 0:
        print(f"[ERRO] win_flex falhou com código {r_flex.returncode}. Abortando.")
        return

    r_bison = subprocess.run(
        ["win_bison", "-d", "Parser.y"],
        capture_output=True, text=True
    )
    if r_bison.stdout: print(r_bison.stdout)
    if r_bison.stderr: print(r_bison.stderr)
    if r_bison.returncode != 0:
        print(f"[ERRO] win_bison falhou com código {r_bison.returncode}. Abortando.")
        return

    r_gcc = subprocess.run(
        ["gcc", "Parser.tab.c", "lex.yy.c", "-o", "compiladorTeste.exe"],
        capture_output=True, text=True
    )
    if r_gcc.stdout: print(r_gcc.stdout)
    if r_gcc.stderr: print(r_gcc.stderr)
    if r_gcc.returncode != 0:
        print(f"[ERRO] gcc falhou com código {r_gcc.returncode}. Abortando.")
        return

    codigo_preproc = preprocess_defines(args.arquivo)
    cmd = [r".\compiladorTeste.exe"]
    if args.debug:
        cmd.append("--debug")
    if args.kernel:
        cmd.append("--kernel")

    print(f"[INFO] Executando: {' '.join(cmd)} < {args.arquivo} (em memória)")

    resultado = subprocess.run(cmd, input=codigo_preproc, capture_output=True, text=True)

    if resultado.stdout:
        print(resultado.stdout)
    if resultado.stderr:
        print("[STDERR]", resultado.stderr)

    if resultado.returncode != 0:
        print(f"[ERROR] Compilacao falhou com código {resultado.returncode}. Binário não gerado.")
        return
    
    input_file = "CodigoIntermediario.txt"

    input_path = os.path.join("resultsConversor", input_file)
    
    if not os.path.exists(input_path):
        print(f"Erro: O arquivo '{input_path}' não foi encontrado.")
        return

    with open(input_path, 'r', encoding='utf-8') as f:
        lines = f.readlines()

    # PASSADA 1: Registrar Labels e ignorar pseudo-instruções
    labels = {}
    real_instructions = []
    pc = 0

    for line in lines:
        line = line.strip()
        if not line: continue
        
        match = re.search(r'\((.*?)\)', line)
        if not match: continue
        
        parts = [p.strip() for p in match.group(1).split(',')]
        op = parts[0]
        
        if op == 'LAB':
            labels[parts[1]] = pc
        elif op == 'FUN':
            labels[parts[2]] = pc
        elif op not in PSEUDO_INSTR:
            real_instructions.append(parts)
            pc += 1

    # PASSADA 2: Construir as Strings Finais Separadas
    assembly_lines = []
    binary_lines = []
    console_lines = []
    pc = 0

    for parts in real_instructions:
        op = parts[0]
        p1 = parts[1] if len(parts) > 1 else '-'
        p2 = parts[2] if len(parts) > 2 else '-'
        p3 = parts[3] if len(parts) > 3 else '-'

        # RESOLUÇÃO DE LABELS
        if op in ['JAL', 'JMP']:
            if p1 in labels:
                p1 = str(labels[p1])
        elif op == 'BEQ':
            if p3 in labels:
                offset = labels[p3] - pc - 1
                p3 = str(offset)

        operands = []
        for p in [p1, p2, p3]:
            fmt = format_operand(p)
            if fmt is not None: 
                operands.append(fmt)
                
        if op in ['NOP', 'HLT', 'TRAP', 'UPROM']:
            asm_str = f"{pc}: {op}"
        else:
            asm_str = f"{pc}: {op} {', '.join(operands)}"

        bin_str = ""
        opcode = OPCODES.get(op, "000000")

        if op in ['ADD', 'SUB', 'SLT', 'EQL']:
            rs = int_to_bin(reg_to_num(p1), 6)
            rt = int_to_bin(reg_to_num(p2), 6)
            rd = int_to_bin(reg_to_num(p3), 6)
            bin_str = f"{opcode}{rs}{rt}{rd}00000000"
            
        elif op in ['MULT', 'DIV']:
            rs = int_to_bin(reg_to_num(p1), 6)
            rt = int_to_bin(reg_to_num(p2), 6)
            bin_str = f"{opcode}{rs}{rt}00000000000000"
            
        elif op in ['MFLO', 'MFHI']:
            rd = int_to_bin(reg_to_num(p3), 6)
            bin_str = f"{opcode}000000000000{rd}00000000"
            
        elif op in ['ADDI', 'SUBI', 'SW', 'LW', 'BEQ', 'SLTI']:
            rs = int_to_bin(reg_to_num(p1), 6)
            rt = int_to_bin(reg_to_num(p2), 6)
            imm = int_to_bin(p3, 14)
            bin_str = f"{opcode}{rs}{rt}{imm}"
            
        elif op in ['JAL', 'JMP']:
            imm = int_to_bin(p1, 26)
            bin_str = f"{opcode}{imm}"
            
        elif op == 'JR':
            rs = int_to_bin(reg_to_num(p1), 6)
            bin_str = f"{opcode}{rs}00000000000000000000"
            
        elif op == 'LoadIMM':
            rt = int_to_bin(reg_to_num(p2), 6)
            imm = int_to_bin(p3, 14)
            bin_str = f"{opcode}000000{rt}{imm}"
            
        elif op == 'OUT':
            rs = int_to_bin(reg_to_num(p1), 6)
            bin_str = f"{opcode}{rs}00000000000000000000"
            
        elif op == 'IN':
            rt = int_to_bin(reg_to_num(p2), 6)
            bin_str = f"{opcode}000000{rt}00000000000000"
            
        elif op in ['HDTOINST', 'HDTOREG', 'REGTOHD']:
            rs = int_to_bin(reg_to_num(p1), 6)
            rt = int_to_bin(reg_to_num(p2), 6)
            rd = int_to_bin(reg_to_num(p3), 6)
            bin_str = f"{opcode}{rs}{rt}{rd}00000000"

        elif op == 'LCDOP':
            rs = int_to_bin(reg_to_num(p1), 6)
            rt = int_to_bin(reg_to_num(p2), 6)
            imm = int_to_bin(p3, 14)
            bin_str = f"{opcode}{rs}{rt}{imm}"

        elif op in ['NOP', 'HLT', 'TRAP', 'UPROM']:
            bin_str = f"{opcode}00000000000000000000000000"
        
        else:
            bin_str = "UNKNOWN INSTRUCTION"

        assembly_lines.append(asm_str)
        binary_lines.append(bin_str)
        console_lines.append(f"{bin_str} | {asm_str}")
        pc += 1

    pastaResultados = "resultsConversor"

    with open(os.path.join(pastaResultados, "Saida_Assembly.txt"), "w", encoding='utf-8') as f:
        f.write("\n".join(assembly_lines))
        
    with open(os.path.join(pastaResultados, "Saida_Binario.txt"), "w", encoding='utf-8') as f:
        f.write("\n".join(binary_lines))

    caminhos_env = os.getenv("DESTINOS_QUARTUS")

    if caminhos_env:
        destinos = caminhos_env.split(',')
    else:
        destinos = []

    conteudo_binario = "\n".join(binary_lines)

    for destino in destinos:
        destino = destino.strip()
        try:
            os.makedirs(os.path.dirname(destino), exist_ok=True)
            with open(destino, "w", encoding='utf-8') as f:
                f.write(conteudo_binario)
            print(f"[SUCESSO] Binário copiado para: {destino}")
        except Exception as e:
            print(f"[ERRO] Falha ao copiar para '{destino}': {e}")

    print("[SUCESSO] Os arquivos 'Saida_Assembly.txt' e 'Saida_Binario.txt' foram gerados separadamente!")

if __name__ == "__main__":
    main()