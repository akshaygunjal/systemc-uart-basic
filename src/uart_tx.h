#pragma once
#include <systemc>
using namespace sc_core;

SC_MODULE(uart_tx) {

    // Ports
    sc_in<bool>  clk;
    sc_out<bool> tx;

    // TX states
    enum tx_state_t {
        IDLE,
        START,
        DATA,
        STOP
    };

    tx_state_t state;

    // Internal registers
    bool     send_req;
    uint8_t  data_reg;
    static const int CYCLES_PER_BIT = 10;
    int baud_cnt;
    int bit_index;

    SC_CTOR(uart_tx) {

        state     = IDLE;
        send_req  = false;
        data_reg  = 0;
        baud_cnt  = 0;
        bit_index = 0;

        SC_METHOD(run);
        sensitive << clk.pos();
        dont_initialize();
    }

    // Software API
    void send(uint8_t data) {
        data_reg = data;
        send_req = true;
    }

    void run() {

        switch (state) {

        case IDLE:
            tx.write(true);
            if (send_req) {
                state = START;
                send_req = false;
                baud_cnt = 0;
            }
            break;

        case START:
            tx.write(false);
            baud_cnt++;
            if (baud_cnt == CYCLES_PER_BIT) {
                baud_cnt = 0;
                bit_index = 0;
                state = DATA;
            }
            break;

        case DATA:
            tx.write((data_reg >> bit_index) & 0x1);
            baud_cnt++;
            if (baud_cnt == CYCLES_PER_BIT) {
                baud_cnt = 0;
                bit_index++;
                if (bit_index == 8) {
                    state = STOP;
                }
            }
            break;

        case STOP:
            tx.write(true);
            baud_cnt++;
            if (baud_cnt == CYCLES_PER_BIT) {
                baud_cnt = 0;
                state = IDLE;
            }
            break;

        default:
            break;
        }
    }
};
