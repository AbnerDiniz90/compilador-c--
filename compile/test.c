/* =========================================================================
   KERNEL DO SISTEMA OPERACIONAL - ETAPA C.1 (Vetor de Entrada / Despachante)
   Compilar com: python Conversor.py compile/so.c --kernel
   ========================================================================= */

#define K_PC          42
#define K_BASE        43
#define K_LIMITE      44
#define K_UK          45
#define K_CAUSE       46
#define K_PREEMPT     47

/* Causas de entrada no Kernel ($kCause) */
#define CAUSE_BOOT    0
#define CAUSE_TRAP    1
#define CAUSE_TIMER   2
#define CAUSE_LIMITE  3

/* Telas pre-definidas da LCD_RAM */
#define TELA_MENU     1
#define TELA_EXEC     2
#define TELA_ERRO_MEM 3

/* Estados de processo no PCB */
#define PROC_LIVRE    0
#define PROC_PRONTO   1
#define PROC_RODANDO  2
#define PROC_FIM      3

#define MAX_PROCS     4

/* Estruturas base do Kernel (serao expandidas na Etapa C.2) */
int proc_estado[4];
int proc_pc[4];
int proc_base[4];
int proc_limite[4];
int proc_atual;

/* --- 0. Inicializacao no Boot da BIOS ($kCause == 0) --- */
void init_kernel(void) {
    int i;
    i = 0;
    while (i < MAX_PROCS) {
        proc_estado[i] = PROC_LIVRE;
        proc_pc[i]     = 0;
        proc_base[i]   = 512 + (i * 128);
        proc_limite[i] = 128;
        i = i + 1;
    }
    proc_atual = 0;
    set_reg(K_PREEMPT, 0);
}

void menu_principal(void) {
    int opcao;
    lcd_screen(TELA_MENU);
    opcao = input();
    output(opcao);
}

/* --- 1. Tratamento de TRAP de fim de programa ($kCause == 1) --- */
void tratar_trap(void) {
    proc_estado[proc_atual] = PROC_FIM;
    lcd_clear();
    lcd_write(0, 70);  /* F */
    lcd_write(1, 73);  /* I */
    lcd_write(2, 77);  /* M */
    lcd_write(4, 80);  /* P */
    lcd_write(5, 82);  /* R */
    lcd_write(6, 79);  /* O */
    lcd_write(7, 71);  /* G */
    output(1);
    menu_principal();
}

/* --- 2. Tratamento de Estouro do Timer_Preempcao ($kCause == 2) --- */
void tratar_preempcao(void) {
    /* Contexto de $1..$41 ja foi salvo em RAM[361..401] pelo vetor no PC=0 */
    proc_pc[proc_atual] = get_reg(K_PC);
    proc_estado[proc_atual] = PROC_PRONTO;

    /* Etapa C.2: copiar RAM[361..401] -> PCB[proc_atual], escalonar e dar load_context */
    output(2);
    menu_principal();
}

/* --- 3. Tratamento de Violacao de $kLimite ($kCause == 3) --- */
void tratar_erro_limite(void) {
    proc_estado[proc_atual] = PROC_FIM;
    lcd_screen(TELA_ERRO_MEM);
    output(3);
    menu_principal();
}

/* --- Despachante Principal (chamado a partir do Vetor no Endereco 0) --- */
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