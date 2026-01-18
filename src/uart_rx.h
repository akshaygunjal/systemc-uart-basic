#pragma once
#include <systemc>
using namespace sc_core;

SC_MODULE(uart_rx) {

    sc_in<bool> clk;
    sc_in<bool> rx;

    enum rx_state_t {
        RX_IDLE,
        RX_START,
        RX_DATA,
        RX_STOP
    };

    rx_state_t state;

    static const int CYCLES_PER_BIT = 10;
    int baud_cnt;

    uint8_t data_reg;
    int bit_index;

    uint8_t rx_data;
    bool data_valid;

    SC_CTOR(uart_rx) {
        state = RX_IDLE;
        baud_cnt = 0;
        data_reg = 0;
        bit_index = 0;
        rx_data = 0;
        data_valid = false;

        SC_METHOD(run);
        sensitive << clk.pos();
        dont_initialize();
    }

    void run() {

        // clear valid flag by default (1-cycle pulse)
        data_valid = false;

        switch (state) {

        case RX_IDLE:
            if (rx.read() == false) {
                state = RX_START;
                baud_cnt = 0;
            }
            break;

        case RX_START:
            baud_cnt++;
            if (baud_cnt == (CYCLES_PER_BIT / 2)) {
                if (rx.read() == false) {
                    baud_cnt = 0;
                    bit_index = 0;
                    data_reg = 0;
                    state = RX_DATA;
                } else {
                    state = RX_IDLE;
                }
            }
            break;

        case RX_DATA:
            baud_cnt++;
            if (baud_cnt == CYCLES_PER_BIT) {
                baud_cnt = 0;

                if (rx.read()) {
                    data_reg |= (1 << bit_index);
                }

                bit_index++;
                if (bit_index == 8) {
                    state = RX_STOP;
                }
            }
            break;

        case RX_STOP:
            baud_cnt++;
            if (baud_cnt == CYCLES_PER_BIT) {
                baud_cnt = 0;

                if (rx.read() == true) {
                    rx_data = data_reg;
                    data_valid = true;   // byte received
                    std::cout << "RX received byte: 0x"<< std::hex << (int)rx_data << std::endl;
                }
                state = RX_IDLE;
            }
            break;
        }
    }
};
