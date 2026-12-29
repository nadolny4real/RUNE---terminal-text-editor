/*
 * RUNE - terminal text editor
 * Fase atual: Fase 1 (Raw mode e loop de leitura) - WIP
 *
 * O que já existe (Fase 0): projeto CMake mínimo compilando (C17, gcc, Linux).
 * O que tinha aqui antes (rascunho WIP, não compilava, deixado comentado):
 *
 *   #include <stdio.h>
 *   #include <stdlib.h>
 *   #include <termios.h>
 *   #include <unistd.h>
 *   struct termios {};        // ERRO: redefiniu o tipo vazio (o tipo já vem de <termios.h>)
 *   void int main() {         // ERRO: dois tipos de retorno ao mesmo tempo
 *     return 0;
 *   }
 *
 * ---------------------------------------------------------------------------
 * PROXIMOS PASSOS (Fase 1) - guia para continuar sem internet
 * Objetivo da fase: ler teclas byte a byte no terminal (modo cru) e garantir
 * que o terminal volte ao normal ao sair.
 *
 * Modelo mental:
 * - O terminal tem um "painel de configurações" (eco, espera por Enter, Ctrl+C).
 * - struct termios = uma "caixinha" (struct) que guarda uma cópia desse painel.
 * - tcgetattr(...) = lê o painel atual para a caixinha.
 * - tcsetattr(...) = aplica a caixinha de volta no painel.
 * - atexit(...)    = registra uma função para rodar automaticamente ao sair.
 *
 * Parte 1 - Rede de segurança (FAZER PRIMEIRO, antes de desligar qualquer coisa)
 *   [ ] 1. Incluir os headers: <stdio.h>, <stdlib.h>, <termios.h>, <unistd.h>.
 *   [ ] 2. Criar uma variavel GLOBAL (ou static) do tipo "struct termios" para
 *          guardar a configuracao ORIGINAL. Precisa ser global porque a funcao
 *          de restauracao (passo 3) precisa enxerga-la, e o atexit so aceita
 *          funcao void(void) (sem parametros).
 *   [ ] 3. Criar uma funcao void restore_terminal(void) que aplica a config
 *          original de volta. Uma unica chamada: tcsetattr(STDIN_FILENO, TCSANOW, &orig).
 *          - STDIN_FILENO = entrada padrao (teclado), vem de <unistd.h> (valor 0).
 *          - TCSANOW      = "aplique agora", vem de <termios.h>.
 *          - &orig        = endereco da caixinha original (tcsetattr recebe ponteiro).
 *          Conferir assinaturas: man 3 tcgetattr  /  man 3 termios  /  man 3 atexit
 *   [ ] 4. No main: (a) tcgetattr(STDIN_FILENO, &orig) para guardar o original;
 *          (b) atexit(restore_terminal) para registrar a restauracao;
 *          (c) printf de teste + return 0.
 *   [ ] TESTE: cmake --build build && ./build/rune
 *          O terminal deve continuar normal depois (digitar/apagar/Enter ok).
 *          Nada muda ainda - isso so prova que salvar/restaurar funciona.
 *
 * Parte 2 - Modo cru + loop de leitura
 *   [ ] 5. Depois de guardar o original, COPIAR a struct para uma "raw"
 *          (ex.: struct termios raw = orig;) e desligar flags na copia:
 *          - raw.c_lflag &= ~(ECHO);    // nao ecoar o que digito
 *          - raw.c_lflag &= ~(ICANON);  // nao esperar Enter (ler byte a byte)
 *          (c_lflag = "local flags"; ~ inverte bits; &= desliga esses bits)
 *   [ ] 6. Aplicar com tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw).
 *   [ ] 7. Loop: ler 1 byte com read(STDIN_FILENO, &c, 1) e imprimir o valor
 *          (ex.: printf("%d\r\n", c)) para ver o codigo de cada tecla.
 *          Dica: em modo cru, quebra de linha visual precisa de "\r\n".
 *          Por enquanto saia do loop quando c == 'q'.
 *   [ ] TESTE: teclas aparecem como numeros; 'q' sai; terminal volta ao normal.
 *          (Se o terminal ficar "quebrado", rode: stty sane  ou  reset)
 *
 * Parte 3 - Desligar Ctrl+C (ISIG)
 *   [ ] 8. Desligar tambem ISIG na raw: raw.c_lflag &= ~(ISIG);
 *          Motivo: no RUNE Ctrl+C vai virar "copiar" (e Ctrl+Z suspenderia).
 *          ATENCAO: com ISIG desligado, Ctrl+C NAO mata o programa.
 *          Plano B se travar: de outro terminal rode "kill <pid>" (pidof rune).
 *   [ ] TESTE: Ctrl+C nao mata; 'q' ainda sai; terminal restaura ao sair.
 *
 * Parte 4 - Conferir bytes crus (criterio "pronto quando" da Fase 1)
 *   [ ] 9. Apertar setas, Esc, Alt+tecla e observar os bytes.
 *          Esperado: seta UP = sequencia 27 91 65 (ESC [ A) - 3 bytes!
 *          Esc sozinho = 27. Mesmo primeiro byte -> e o problema da Fase 2.
 *   [ ] PRONTO QUANDO: varias teclas mostram bytes crus e o terminal volta
 *          ao normal ao sair. So entao avancar para a Fase 2 (Kitty protocol).
 *
 * Onde consultar (offline, man pages locais):
 *   man 3 termios   man 3 tcgetattr   man 3 tcsetattr   man 3 atexit
 *   man 2 read      man 3 isatty
 *   Referencia classica: https://viewsourcecode.org/snaptoken/kilo/02.enteringRawMode.html
 *   (kilo editor, em C) - bom para comparar depois de tentar sozinho.
 * ---------------------------------------------------------------------------
 */

#include <stdio.h>

int main(void) {
  /* Placeholder da Fase 0: sera substituido pelo trabalho da Fase 1 acima. */
  printf("rune: fase 1 (raw mode) ainda nao implementada.\n");
  return 0;
}
