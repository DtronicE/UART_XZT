#include <stdio.h>
#include <stdint.h>
#include <string.h>

/* ===================== CONFIG ===================== */

#define UART_BUFFER_SIZE 128

/* ===================== RING BUFFER ===================== */

typedef struct {
    uint8_t buffer[UART_BUFFER_SIZE];
    uint16_t head;
    uint16_t tail;
    uint16_t count;
} RingBuffer;

/* Initialize ring buffer */
void ring_buffer_init(RingBuffer *rb) {
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}

/* Push data into ring buffer */
int ring_buffer_push(RingBuffer *rb, uint8_t data) {
    if (rb->count == UART_BUFFER_SIZE) {
        return -1; // buffer full
    }

    rb->buffer[rb->head] = data;
    rb->head = (rb->head + 1) % UART_BUFFER_SIZE;
    rb->count++;
    return 0;
}

/* Pop data from ring buffer */
int ring_buffer_pop(RingBuffer *rb, uint8_t *data) {
    if (rb->count == 0) {
        return -1; // buffer empty
    }

    *data = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) % UART_BUFFER_SIZE;
    rb->count--;
    return 0;
}

/* ===================== UART DRIVER ===================== */

typedef struct {
    RingBuffer rx_buffer;
} UART_Driver;

UART_Driver uart;

/* Initialize UART */
void uart_init(void) {
    ring_buffer_init(&uart.rx_buffer);
    printf("UART initialized\n");
}

/* Transmit one byte (blocking, simulated) */
void uart_send_byte(uint8_t data) {
    // In real hardware: wait for TX ready, write to TX register
    putchar(data);
}

/* Transmit string */
void uart_send_string(const char *str) {
    while (*str) {
        uart_send_byte((uint8_t)*str++);
    }
}

/* Receive byte from RX buffer */
int uart_receive_byte(uint8_t *data) {
    return ring_buffer_pop(&uart.rx_buffer, data);
}

/* ===================== SIMULATED ISR ===================== */

/*
 * Simulates UART RX interrupt handler.
 * Called when new data "arrives".
 */
void uart_rx_isr(uint8_t received_data) {
    if (ring_buffer_push(&uart.rx_buffer, received_data) != 0) {
        printf("\n[UART RX BUFFER OVERFLOW]\n");
    }
}

/* ===================== TEST APPLICATION ===================== */

int main(void) {
    uart_init();

    uart_send_string("UART Driver with Ring Buffer Demo\n");

    /* Simulate incoming UART data */
    const char *incoming = "Hello from RX interrupt!";
    for (int i = 0; incoming[i] != '\0'; i++) {
        uart_rx_isr((uint8_t)incoming[i]);
    }

    uart_send_string("Reading RX buffer:\n");

    uint8_t ch;
    while (uart_receive_byte(&ch) == 0) {
        uart_send_byte(ch);
    }

    uart_send_string("\nDone.\n");

    return 0;
}
