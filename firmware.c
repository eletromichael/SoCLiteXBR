#include <stdint.h>
#include <stddef.h>
#include "image_data.h"

#define CSR_BASE 0xf0000000L 

#define CSR_FILTRO_SOBEL_DATA_IN_ADDR   (CSR_BASE + 0x800L)
#define CSR_FILTRO_SOBEL_DATA_OUT_ADDR  (CSR_BASE + 0x804L)

#define CSR_UART_RXTX_ADDR              (CSR_BASE + 0x2000L)
#define CSR_UART_TXFULL_ADDR            (CSR_BASE + 0x2004L)

#define CSR_READ(addr)        (*(volatile uint32_t *)(addr))
#define CSR_WRITE(addr, val)  (*(volatile uint32_t *)(addr) = (val))

static uint8_t imagem_resultado[262144];

void uart_write(char c) {
    while (CSR_READ(CSR_UART_TXFULL_ADDR));
    CSR_WRITE(CSR_UART_RXTX_ADDR, c);
}

void print_str(const char *s) {
    while (*s) {
        uart_write(*s++);
    }
}

void print_hex(uint8_t value) {
    static const char hex[] = "0123456789ABCDEF";
    uart_write(hex[(value >> 4) & 0x0F]);
    uart_write(hex[value & 0x0F]);
}

int main(void) {
    uint32_t total_pixels = IMG_WIDTH * IMG_HEIGHT; 
    uint32_t csr_write_data = 0x00000000;
    uint32_t csr_read_data = 0x00000000;

    print_str("\r\n=== PASSO 1: Processando Hardware (Silencioso) ===\r\n");
   
    csr_write_data = 0x01000000 | input_image[0];
    CSR_WRITE(CSR_FILTRO_SOBEL_DATA_IN_ADDR, csr_write_data);

    csr_write_data = 0x01000000 | input_image[1];
    CSR_WRITE(CSR_FILTRO_SOBEL_DATA_IN_ADDR, csr_write_data);

    csr_write_data = 0x01000000 | input_image[2];
    CSR_WRITE(CSR_FILTRO_SOBEL_DATA_IN_ADDR, csr_write_data);

    csr_write_data = 0x01000000 | input_image[3];
    CSR_WRITE(CSR_FILTRO_SOBEL_DATA_IN_ADDR, csr_write_data);

    csr_write_data = 0x01000000 | input_image[4];
    CSR_WRITE(CSR_FILTRO_SOBEL_DATA_IN_ADDR, csr_write_data);
  
    for (uint32_t i = 0; i < total_pixels; i++) {
       
        uint32_t csr_write_data = 0x01000000 | input_image[i];
        CSR_WRITE(CSR_FILTRO_SOBEL_DATA_IN_ADDR, csr_write_data);

     
        CSR_WRITE(CSR_FILTRO_SOBEL_DATA_IN_ADDR, 0);
        
        while ( ((csr_read_data = CSR_READ(CSR_FILTRO_SOBEL_DATA_OUT_ADDR)) & 0x01000000) == 0 ){}        
      
        imagem_resultado[i] = (uint8_t)(csr_read_data & 0xFF);
    }

    print_str("=== PASSO 2: Imprimindo Matriz Filtrada ===\r\n\r\n");
   
    for (uint32_t i = 0; i < total_pixels; i++) {
        print_hex(imagem_resultado[i]);
        uart_write(' ');
   
        if ((i % 32) == 31) {
            print_str("\r\n");
        }
    }
    print_str("\r\n=== PROCESSO FINALIZADO COMPLETAMENTE ===\r\n");

    while (1);
    return 0;
}
