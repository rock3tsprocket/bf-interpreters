#include <stdio.h>
#include <stdint.h>

#ifndef OPTIMIZED_VERSION
#define ir_code code
#endif

int main(int argc, char *argv[]) {
    /* Prepare variables */
    uint8_t  cells[30000];
    uint16_t dp = 0;
    size_t ip = 0;
    size_t filesize = 0;
    size_t i = 0;
    uint8_t tempcounter = 0;
    
    if (!argv[1]) {
        fprintf(stderr, "No file specified.\nTry passing '--help' for help.\n");
        return 1;
    }

    /* Load file */
    FILE *fileptr = fopen(argv[1], "r");
    if (!fileptr) {
        fprintf(stderr, "File does not exist\n");
        return 1;
    }

    fseek(fileptr, 0, SEEK_END);
    filesize = ftell(fileptr);
    fseek(fileptr, 0, SEEK_SET);
    char code[filesize];
    fread(code, filesize, 1, fileptr);
    fclose(fileptr);

#ifdef OPTIMIZED_VERSION
    char ir_code[filesize];
    /* Make an optimized intermediate representation */
    for (i = 0; i < filesize; i++) {
        switch (code[i]) {
            case '>':
                if (code[i+1] == '>') {
                    tempcounter = 0;
                    while (tempcounter < UINT8_MAX && code[i] == '>')
                        tempcounter++, i++;
                    ir_code[ip++] = 'p';
                    ir_code[ip++] = tempcounter;
                    i--;
                    continue;
                }
                else ir_code[ip++] = '>';
                break;
            case '<':
                if (code[i+1] == '<') {
                    tempcounter = 0;
                    while (tempcounter < UINT8_MAX && code[i] == '<')
                        tempcounter++, i++;
                    ir_code[ip++] = 'm';
                    ir_code[ip++] = tempcounter;
                    i--;
                    continue;
                }
                else ir_code[ip++] = '<';
                break;
            case '+':
                if (code[i+1] == '+') {
                    tempcounter = 0;
                    while (tempcounter < UINT8_MAX && code[i] == '+')
                        tempcounter++, i++;
                    ir_code[ip++] = 'i';
                    ir_code[ip++] = tempcounter;
                    i--;
                    continue;
                }
                else ir_code[ip++] = '+';
                break;
            case '-':
                if (code[i+1] == '-') {
                    tempcounter = 0;
                    while (tempcounter < UINT8_MAX && code[i] == '-')
                        tempcounter++, i++;
                    ir_code[ip++] = 'd';
                    ir_code[ip++] = tempcounter;
                    i--;
                    continue;
                }
                else ir_code[ip++] = '-';
                break;
            case ',':
            case '.':
            case '[':
            case ']':
            ir_code[ip++] = code[i];
        }
    }
    ir_code[ip] = 0;
    code[0] = 0;
    filesize = ip;
    ip = 0;
#endif

#if defined(PRINT_IR) && defined(OPTIMIZED_VERSION)
    for (i=0; i < filesize; i++)
        putc(ir_code[i], stdout);
    puts("");
    fflush(stdout);
    return 0;
#endif

    /* Prepare jump table */
    size_t sp = 0;
    size_t stack[filesize];
    size_t jump[filesize];
    for (i = 0; i < filesize; i++) {
        switch (ir_code[i]) {
            case '[':
                stack[++sp] = i;
                break;
            case ']':
                jump[i] = stack[sp--];
                jump[jump[i]] = i;
                break;
        }
    }
    
    /* Main loop */
    while (ip < filesize) {
#ifdef DEBUG
        // sorry i was too lazy to make a for loop
        printf("dp: %d, ip: %d, instruction: 0x%x, memory: { 0x%x, 0x%x, 0x%x,"
                "0x%x, 0x%x }\n", dp, ip, ir_code[ip], cells[0], cells[1],
                cells[2], cells[3], cells[4]);
#endif
        switch (ir_code[ip]) {
#ifdef OPTIMIZED_VERSION
            case 'p':
                dp += ir_code[++ip];
                break;
            case 'm':
                dp -= ir_code[++ip];
                break;
            case 'i':
                cells[dp] += ir_code[++ip];
                break;
            case 'd':
                cells[dp] -= ir_code[++ip];
                break;
#endif
            case '+':
                cells[dp]++;
                break;
            case '-':
                cells[dp]--;
                break;
            case '>':
                dp++;
                break;
            case '<':
                dp--;
                break;
            case '[':
                if (!cells[dp])
                    ip = jump[ip];
                break;
            case ']':
                if (cells[dp])
                    ip = jump[ip];
                break;
            case '.':
                printf("%c", cells[dp]);
                fflush(stdout);
                break;
            case ',':
                fprintf(stderr, "Input (Ctrl + D for EOF): ");
                cells[dp] = fgetc(stdin);
                if ((int8_t)cells[dp] == EOF) cells[dp] = 0;
                fprintf(stderr, "\n");
                break;
        }
        ip++;
    }
#ifdef DEBUG
        printf("dp: %d, ip: %d, instruction: 0x%x, memory: { 0x%x, 0x%x, 0x%x, 0x%x, 0x%x }\n", dp, ip, ir_code[ip], cells[0], cells[1], cells[2], cells[3], cells[4]);
#endif

    puts("");
    return 0;
}

