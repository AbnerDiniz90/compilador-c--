/* =========================================================================
   KERNEL DO SISTEMA OPERACIONAL
   (Gerenciador de Processos + Sistema de Arquivos FAT Distribuida + T9)
   Compilar com: python Conversor.py compile/so.c --kernel
   ========================================================================= */

#define K_PC            42
#define K_BASE          43
#define K_LIMITE        44
#define K_UK            45
#define K_CAUSE         46
#define K_PREEMPT       47

/* Causas de entrada no Kernel ($kCause) */
#define CAUSE_BOOT      0
#define CAUSE_TRAP      1
#define CAUSE_TIMER     2
#define CAUSE_LIMITE    3

/* Telas pre-definidas da LCD_RAM */
#define TELA_MENU       1
#define TELA_EXEC_SEQ   2
#define TELA_ERRO_MEM   3
#define TELA_ASK_ID     4
#define TELA_ASK_QTD    5
#define TELA_ASK_SLOT   6
#define TELA_CARREGANDO 7
#define TELA_EXEC_PRE   8
#define TELA_FS_MENU    9
#define TELA_FS_LIST    10
#define TELA_FS_ID      11
#define TELA_FS_T9      12
#define TELA_FS_TAM     13
#define TELA_FS_DADO    14
#define TELA_FS_DEST    15
#define TELA_FS_OK      16
#define TELA_FS_ERRO    17
#define TELA_SYS_INPUT  23

/* Estados de processo no PCB */
#define PROC_LIVRE      0
#define PROC_PRONTO     1
#define PROC_RODANDO    2
#define PROC_FIM        3

#define MAX_PROCS       10
#define SLOT_SIZE       256     /* <- tamanho fixo de cada partição reservada na ROM e na RAM para um processo de usuário */
#define USER_BASE_ADDR  3072    /* <- Endereço inicial da área de memória do usuário na RAM/ROM */

/* Mapa da RAM do Kernel (0..511) */
#define PCB_REGS_BASE   600     /* <- Endereço inicial da área de PCB de registradores na RAM do Kernel */
#define PCB_STRIDE      42      /* <- Tamanho do PCB de cada slot (registradores $1 a $41) usa-se +1 pois é o offset do $1 (posição=0) que nao faz parte do PCB */
#define CTX_TEMP_BASE   360     /* <- Endereço inicial do buffer temporário de contexto salvo no PC=0 (usado para troca de contexto) */

/* Constantes do Sistema de Arquivos (Tabela Distribuida no HD) */
#define FS_FIRST_TRACK  12
#define FS_LAST_TRACK   31

/* 0 = Livre/Desalocado, 1 = Ativo */
#define HDR_STATUS      0   
/* Identificador numerico do arquivo */
#define HDR_ID          1   
/* 3 letras ASCII empacotadas em 32 bits */
#define HDR_NOME        2   
/* Tamanho em palavras (1..252) */
#define HDR_TAM         3  
/* Primeiro setor de dados/codigo */
#define HDR_DATA_START  4   

#define FS_MAX_TAM      252

#define REG_RET         21
#define REG_SYSCALL     50
#define REG_ARG         51

#define SYS_EXIT        0
#define SYS_INPUT       1
#define SYS_OUTPUT      2

/* OBRIGATORIO ser a 1a global (endereco 0) */
int ram[1];

/* Tabela PCB (metadados dos 10 slots) */
int proc_estado[MAX_PROCS];
int proc_pc[MAX_PROCS];
int proc_base[MAX_PROCS];
int proc_limite[MAX_PROCS];
int proc_prog_id[MAX_PROCS];
int proc_nome[MAX_PROCS];
int proc_r50[MAX_PROCS];
int proc_r51[MAX_PROCS];

int proc_atual;
int modo_preemptivo;

/* =========================================================================
   UTILITARIOS DE LCD E TECLADO T9 (3o BOTAO = BIT 12 / 4096)
   ========================================================================= */

/* Exibe numero de 0..99 em 2 posicoes do LCD (evita erro com >= 10) */
void exibir_2dig_lcd(int num, int pos) {
    int dez;
    int uni;
    dez = num / 10;
    uni = num - (dez * 10);
    lcd_write(pos, dez);
    lcd_write(pos + 1, uni);
}

/* Desempacota 3 letras ASCII de um int e exibe nas posicoes pos..pos+2 */
void exibir_nome_lcd(int nome_pack, int pos) {
    int c1;
    int resto;
    int c2;
    int c3;
    c1 = (nome_pack / 256) / 256;
    resto = nome_pack - ((c1 * 256) * 256);
    c2 = resto / 256;
    c3 = resto - (c2 * 256);
    lcd_write(pos, c1);
    lcd_write(pos + 1, c2);
    lcd_write(pos + 2, c3);
}

/* Le 1 letra via teclado T9: chaves (1..9), 3o botao alterna, Enter confirma */
int ler_letra_t9(int pos_lcd) {
    int val;
    int tecla;
    int tecla_ant;
    int opcao;
    int ascii;
    int confirmou;

    tecla_ant = 0;
    opcao = 0;
    ascii = 65; /* 'A' */
    confirmou = 0;

    while (confirmou == 0) {
        val = input();

        if (val >= 4096) {
            /* 3o botao pressionado: alterna entre as 3 letras da tecla */
            tecla = val - 4096;
            if (tecla < 1) { tecla = 1; }
            if (tecla > 9) { tecla = 9; }

            if (tecla != tecla_ant) {
                opcao = 0;
                tecla_ant = tecla;
            } else {
                opcao = opcao + 1;
                if (opcao >= 3) { opcao = 0; }
            }

            ascii = 65 + ((tecla - 1) * 3) + opcao;
            if (ascii > 90) { /* Tecla 9: apenas Y (89) e Z (90) */
                opcao = 0;
                ascii = 89;
            }
            lcd_write(pos_lcd, ascii);
        } else {
            /* Enter pressionado: confirma a letra atual */
            if (tecla_ant == 0) {
                tecla = val;
                if (tecla < 1) { tecla = 1; }
                if (tecla > 9) { tecla = 9; }
                ascii = 65 + ((tecla - 1) * 3);
                lcd_write(pos_lcd, ascii);
            }
            confirmou = 1;
        }
    }
    return ascii;
}

/* Le 3 letras na TELA_FS_T9 (posicoes 22, 23, 24) e empacota em 1 int */
int ler_nome_t9(void) {
    int c1;
    int c2;
    int c3;
    int nome_pack;

    lcd_screen(TELA_FS_T9);
    c1 = ler_letra_t9(22);
    c2 = ler_letra_t9(23);
    c3 = ler_letra_t9(24);
    nome_pack = (((c1 * 256) + c2) * 256) + c3;
    return nome_pack;
}

/* =========================================================================
   SISTEMA DE ARQUIVOS (TABELA DISTRIBUIDA + DIRETORIO UNICO)
   ========================================================================= */

/* Busca arquivo ativo pelo ID (retorna numero da trilha ou -1) */
int fs_buscar_id(int id_alvo) {
    int t;
    int status;
    int id_lido;

    t = FS_FIRST_TRACK;
    while (t <= FS_LAST_TRACK) {
        status = hd_to_reg(t, HDR_STATUS);
        if (status == 1) {
            id_lido = hd_to_reg(t, HDR_ID);
            if (id_lido == id_alvo) {
                return t;
            }
        }
        t = t + 1;
    }
    return 0 - 1;
}

/* Retorna a primeira trilha livre (HDR_STATUS == 0) ou -1 se disco cheio */
int fs_trilha_livre(void) {
    int t;
    t = FS_FIRST_TRACK;
    while (t <= FS_LAST_TRACK) {
        if (hd_to_reg(t, HDR_STATUS) == 0) {
            return t;
        }
        t = t + 1;
    }
    return 0 - 1;
}

/* 1. LISTAR: exibe Nome (LCD), Trilha (LCD) e ID (7-Seg) de cada arquivo */
void fs_listar(void) {
    int t;
    int id_arq;
    int nome_arq;
    int encontrou;

    encontrou = 0;
    t = FS_FIRST_TRACK;
    while (t <= FS_LAST_TRACK) {
        if (hd_to_reg(t, HDR_STATUS) == 1) {
            id_arq = hd_to_reg(t, HDR_ID);
            nome_arq = hd_to_reg(t, HDR_NOME);

            lcd_screen(TELA_FS_LIST);
            exibir_nome_lcd(nome_arq, 5);
            exibir_2dig_lcd(t, 12);
            output(id_arq); /* Pausa mostrando ID nos 7 segmentos ate Enter */
            encontrou = 1;
        }
        t = t + 1;
    }
    if (encontrou == 0) {
        lcd_screen(TELA_FS_ERRO);
        output(0);
    }
}

/* 2. CRIAR: aloca trilha, grava Header (4 setores) e dados contiguos */
void fs_criar(void) {
    int t;
    int id_arq;
    int nome_pack;
    int tam;
    int i;
    int dado;

    t = fs_trilha_livre();
    if (t < 0) {
        lcd_screen(TELA_FS_ERRO);
        output(0);
        return;
    }

    lcd_screen(TELA_FS_ID);
    id_arq = input();
    if (fs_buscar_id(id_arq) >= 0) {
        lcd_screen(TELA_FS_ERRO);
        output(0);
        return;
    }

    nome_pack = ler_nome_t9();

    lcd_screen(TELA_FS_TAM);
    tam = input();
    if (tam < 1) { tam = 1; }
    if (tam > FS_MAX_TAM) { tam = FS_MAX_TAM; }

    /* Grava os 4 setores do Header */
    reg_to_hd(t, HDR_STATUS, 1);
    reg_to_hd(t, HDR_ID, id_arq);
    reg_to_hd(t, HDR_NOME, nome_pack);
    reg_to_hd(t, HDR_TAM, tam);

    /* Grava os registros contiguos a partir do setor 4 */
    i = 0;
    while (i < tam) {
        lcd_screen(TELA_FS_DADO);
        dado = input();
        reg_to_hd(t, HDR_DATA_START + i, dado);
        i = i + 1;
    }

    lcd_screen(TELA_FS_OK);
    output(t);
}

/* 3. RENOMEAR: localiza por ID e altera HDR_NOME via teclado T9 */
void fs_renomear(void) {
    int id_arq;
    int t;
    int novo_nome;

    lcd_screen(TELA_FS_ID);
    id_arq = input();
    t = fs_buscar_id(id_arq);
    if (t < 0) {
        lcd_screen(TELA_FS_ERRO);
        output(0);
        return;
    }

    novo_nome = ler_nome_t9();
    reg_to_hd(t, HDR_NOME, novo_nome);

    lcd_screen(TELA_FS_OK);
    output(id_arq);
}

/* 4. MOVER: copia Header + dados para trilha destino livre e desaloca origem */
void fs_mover(void) {
    int id_arq;
    int t_orig;
    int t_dest;
    int nome_arq;
    int tam;
    int i;
    int palavra;
    int valido;

    lcd_screen(TELA_FS_ID);
    id_arq = input();
    t_orig = fs_buscar_id(id_arq);
    if (t_orig < 0) {
        lcd_screen(TELA_FS_ERRO);
        output(0);
        return;
    }

    lcd_screen(TELA_FS_DEST);
    t_dest = input();

    valido = 1;
    if (t_dest < FS_FIRST_TRACK) { valido = 0; }
    if (t_dest > FS_LAST_TRACK)  { valido = 0; }
    if (valido == 1) {
        if (hd_to_reg(t_dest, HDR_STATUS) != 0) {
            valido = 0;
        }
    }
    if (valido == 0) {
        lcd_screen(TELA_FS_ERRO);
        output(0);
        return;
    }

    nome_arq = hd_to_reg(t_orig, HDR_NOME);
    tam      = hd_to_reg(t_orig, HDR_TAM);

    /* Copia Header e dados contiguos */
    reg_to_hd(t_dest, HDR_STATUS, 1);
    reg_to_hd(t_dest, HDR_ID, id_arq);
    reg_to_hd(t_dest, HDR_NOME, nome_arq);
    reg_to_hd(t_dest, HDR_TAM, tam);

    i = 0;
    while (i < tam) {
        palavra = hd_to_reg(t_orig, HDR_DATA_START + i);
        reg_to_hd(t_dest, HDR_DATA_START + i, palavra);
        i = i + 1;
    }

    /* Exclusao logica da origem */
    reg_to_hd(t_orig, HDR_STATUS, 0);

    lcd_screen(TELA_FS_OK);
    output(t_dest);
}

/* 5. REMOVER: exclusao logica (HDR_STATUS = 0) */
void fs_remover(void) {
    int id_arq;
    int t;

    lcd_screen(TELA_FS_ID);
    id_arq = input();
    t = fs_buscar_id(id_arq);
    if (t < 0) {
        lcd_screen(TELA_FS_ERRO);
        output(0);
        return;
    }

    reg_to_hd(t, HDR_STATUS, 0);
    lcd_screen(TELA_FS_OK);
    output(t);
}

/* Submenu do Sistema de Arquivos */
void menu_arquivos(void) {
    int op;
    int no_menu;

    no_menu = 1;
    while (no_menu == 1) {
        lcd_screen(TELA_FS_MENU);
        op = input();

        if (op == 1) { fs_listar(); }
        if (op == 2) { fs_criar(); }
        if (op == 3) { fs_renomear(); }
        if (op == 4) { fs_mover(); }
        if (op == 5) { fs_remover(); }
        if (op == 0) { no_menu = 0; }
    }
}

/* =========================================================================
   GERENCIADOR DE PROCESSOS E ESCALONADOR ROUND-ROBIN
   ========================================================================= */

void zerar_pcb_regs(int slot) {
    int base_pcb;
    int i;
    base_pcb = PCB_REGS_BASE + (slot * PCB_STRIDE);
    i = 1;
    while (i <= 41) {
        ram[base_pcb + i] = 0;
        i = i + 1;
    }
}

void salvar_ctx_do_buffer(int slot) {
    int base_pcb;
    int i;
    base_pcb = PCB_REGS_BASE + (slot * PCB_STRIDE);
    i = 1;
    while (i <= 41) {
        ram[base_pcb + i] = ram[CTX_TEMP_BASE + i];
        i = i + 1;
    }
}

/* Carrega programa buscando pelo ID na tabela distribuida do HD */
void carregar_programa(int prog_id, int slot) {
    int trilha;
    int tam;
    int nome_arq;
    int setor;
    int base_rom;

    trilha = fs_buscar_id(prog_id);
    if (trilha < 0) {
        return;
    }

    nome_arq = hd_to_reg(trilha, HDR_NOME);
    tam      = hd_to_reg(trilha, HDR_TAM);
    if (tam > SLOT_SIZE) {
        tam = SLOT_SIZE;
    }

    base_rom = proc_base[slot];
    setor = 0;
    while (setor < tam) {
        hd_to_inst(trilha, HDR_DATA_START + setor, base_rom + setor);
        setor = setor + 1;
    }

    if (tam > 0) {
        proc_pc[slot]      = 0;
        proc_prog_id[slot] = prog_id;
        proc_nome[slot]    = nome_arq;
        proc_r50[slot] = 0;
        proc_r51[slot] = 0;
        zerar_pcb_regs(slot);
        proc_estado[slot]  = PROC_PRONTO;
    }
}

void despachar(int slot) {
    int base_pcb;

    proc_atual = slot;
    proc_estado[slot] = PROC_RODANDO;

    if (modo_preemptivo == 1) {
        lcd_screen(TELA_EXEC_PRE);
    } else {
        lcd_screen(TELA_EXEC_SEQ);
    }
    exibir_nome_lcd(proc_nome[slot], 22);
    exibir_2dig_lcd(proc_prog_id[slot], 29);

    set_reg(REG_SYSCALL, proc_r50[slot]);
    set_reg(REG_ARG, proc_r51[slot]);

    set_reg(K_BASE, proc_base[slot]);
    set_reg(K_LIMITE, proc_limite[slot]);
    set_reg(K_PC, proc_pc[slot]);
    set_reg(K_PREEMPT, modo_preemptivo);

    base_pcb = PCB_REGS_BASE + (slot * PCB_STRIDE);
    load_context(base_pcb);
    set_reg(K_UK, 1);
}

void limpar_slots(void) {
    int i;
    i = 0;
    while (i < MAX_PROCS) {
        proc_estado[i]  = PROC_LIVRE;
        proc_pc[i]      = 0;
        proc_base[i]    = USER_BASE_ADDR + (i * SLOT_SIZE);
        proc_limite[i]  = SLOT_SIZE;
        proc_prog_id[i] = 0;
        proc_nome[i]    = 0;
        proc_r50[i] = 0;
        proc_r51[i] = 0;
        zerar_pcb_regs(i);
        i = i + 1;
    }
    proc_atual = MAX_PROCS - 1;
}

void init_kernel(void) {
    limpar_slots();
    modo_preemptivo = 0;
    set_reg(K_PREEMPT, 0);
}

void menu_principal(void) {
    int opcao;
    int qtd;
    int i;
    int prog_id;
    int aguardando;

    set_reg(K_PREEMPT, 0);
    aguardando = 1;

    while (aguardando == 1) {
        lcd_screen(TELA_MENU);
        opcao = input();

        /* Opcao 1: Execucao Sequencial (1 programa) */
        if (opcao == 1) {
            limpar_slots();
            modo_preemptivo = 0;

            lcd_screen(TELA_ASK_ID);
            prog_id = input();

            lcd_screen(TELA_CARREGANDO);
            carregar_programa(prog_id, 0);

            if (proc_estado[0] == PROC_PRONTO) {
                aguardando = 0;
            } else {
                lcd_screen(TELA_FS_ERRO);
                output(0);
            }
        }

        /* Opcao 2: Execucao Preemptiva Round-Robin (1..10 programas) */
        if (opcao == 2) {
            limpar_slots();
            modo_preemptivo = 1;

            lcd_screen(TELA_ASK_QTD);
            qtd = input();
            if (qtd > MAX_PROCS) {
                qtd = MAX_PROCS;
            }

            i = 0;
            while (i < qtd) {
                lcd_screen(TELA_ASK_SLOT);
                exibir_2dig_lcd(i + 1, 21);
                prog_id = input();

                lcd_screen(TELA_CARREGANDO);
                carregar_programa(prog_id, i);
                i = i + 1;
            }

            if (proc_estado[0] == PROC_PRONTO) {
                aguardando = 0;
            } else {
                lcd_screen(TELA_FS_ERRO);
                output(0);
            }
        }

        /* Opcao 3: Sistema de Arquivos */
        if (opcao == 3) {
            menu_arquivos();
        }
    }

    despachar(0);
}

void escalonar(void) {
    int cand;
    int tentativas;

    cand = proc_atual + 1;
    if (cand >= MAX_PROCS) {
        cand = 0;
    }

    tentativas = 0;
    while (tentativas < MAX_PROCS) {
        if (proc_estado[cand] == PROC_PRONTO) {
            despachar(cand);
            return;
        }
        cand = cand + 1;
        if (cand >= MAX_PROCS) {
            cand = 0;
        }
        tentativas = tentativas + 1;
    }

    menu_principal();
}

void tratar_trap(void) {
    int syscall;
    int arg;
    int val;
    int base_pcb;

    syscall = get_reg(REG_SYSCALL);

    /* Encerramento do processo */
    if (syscall == SYS_EXIT) {
        proc_estado[proc_atual] = PROC_FIM;
        escalonar();
        return;
    }

    /* Salva contexto na BCP e avanca o PC alem do TRAP */
    proc_pc[proc_atual]  = get_reg(K_PC) + 1;
    proc_r50[proc_atual] = syscall;
    proc_r51[proc_atual] = get_reg(REG_ARG);
    salvar_ctx_do_buffer(proc_atual);

    base_pcb = PCB_REGS_BASE + (proc_atual * PCB_STRIDE);

    /* Desliga preempcao durante o atendimento bloqueante de E/S */
    set_reg(K_PREEMPT, 0);

    if (syscall == SYS_INPUT) {
        lcd_screen(TELA_SYS_INPUT);
        exibir_nome_lcd(proc_nome[proc_atual], 22);
        exibir_2dig_lcd(proc_prog_id[proc_atual], 29);

        val = input();
        /* Escreve o resultado diretamente no slot de $21 dentro da BCP */
        ram[base_pcb + REG_RET] = val;
    } else if (syscall == SYS_OUTPUT) {
        arg = proc_r51[proc_atual];
        output(arg);
    }

    proc_estado[proc_atual] = PROC_PRONTO;
    escalonar();
}


void tratar_preempcao(void) {
    proc_pc[proc_atual] = get_reg(K_PC);
    proc_r50[proc_atual] = get_reg(REG_SYSCALL);
    proc_r51[proc_atual] = get_reg(REG_ARG);
    salvar_ctx_do_buffer(proc_atual);
    proc_estado[proc_atual] = PROC_PRONTO;
    escalonar();
}

void tratar_erro_limite(void) {
    proc_estado[proc_atual] = PROC_FIM;
    set_reg(K_PREEMPT, 0);
    lcd_screen(TELA_ERRO_MEM);
    output(proc_prog_id[proc_atual]);
    escalonar();
}

void main(void) {
    int causa;
    causa = get_reg(K_CAUSE);

    if (causa == CAUSE_BOOT) {
        init_kernel();
        menu_principal();
    } else if (causa == CAUSE_TRAP) {
        tratar_trap();
    } else if (causa == CAUSE_TIMER) {
        tratar_preempcao();
    } else if (causa == CAUSE_LIMITE) {
        tratar_erro_limite();
    }
}